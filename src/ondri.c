#include <stdlib.h>
#include "ondri.h"

#if (ONDRI_USE_LOCK == 1)
	#if defined(__linux__)
		#include <pthread.h>
		typedef pthread_mutex_t	    ondri_lock_t;
		#define ondri_lock()	    pthread_mutex_lock(&s_lock)
		#define ondri_unlock()	    pthread_mutex_unlock(&s_lock)
		#define ondri_lock_init()   pthread_mutex_init(&s_lock, NULL)
	#elif defined(USE_FREERTOS)
		/* TODO */
	#else
		typedef volatile uint32_t   ondri_lock_t;
		#define ondri_lock()	    do { s_lock = 1; } while (0)
		#define ondri_unlock()	    do { s_lock = 0; } while (0)
		#define ondri_lock_init()   do { s_lock = 1; } while (0)
	#endif

	static ondri_lock_t s_lock;
#else
	#define ondri_lock()
	#define ondri_unlock()
	#define ondri_lock_init()
#endif

static struct ondri_timer *s_list;
static ondri_tick_fn        s_tick_fn;

static uint64_t get_ticks(void)
{
	return s_tick_fn ? s_tick_fn() : 0;
}

static void remove_timer(struct ondri_timer *timer)
{
	struct ondri_timer **iter = &s_list;

	while (*iter) {
		if (*iter == timer) {
			*iter = timer->next;
			timer->stat = ONDRI_STAT_IDLE;
			break;
		}
		iter = &(*iter)->next;
	}
}

static void insert_timer(struct ondri_timer *timer)
{
	struct ondri_timer **iter = &s_list;

	/* insert in ascending order of next trigger time */
	while (*iter && (*iter)->next_trigger < timer->next_trigger)
		iter = &(*iter)->next;
	timer->next = *iter;
	*iter = timer;
}

int ondri_init(void)
{
	ondri_lock_init();
	return 0;
}

int ondri_set_tick(ondri_tick_fn tick_fn)
{
	if (tick_fn) {
		s_tick_fn = tick_fn;
		return 0;
	}
	return -1;
}

int ondri_start(struct ondri_timer *timer, enum ondri_type type, uint64_t time,
		ondri_callback_fn callback, void *user_data)
{
	if (!timer || !time || !callback || !s_tick_fn)
		return -1;

	ondri_lock();
	remove_timer(timer);
	timer->type = type;
	timer->interval = time;
	timer->next_trigger = get_ticks() + time;
	timer->stat = ONDRI_STAT_RUNNING;
	timer->cb.callback = callback;
	timer->cb.user_data = user_data;
	insert_timer(timer);
	ondri_unlock();
	return 0;
}

int ondri_stop(struct ondri_timer *timer)
{
	if (timer == NULL) return -1;

	ondri_lock();
	remove_timer(timer);
	ondri_unlock();
	return 0;
}

int ondri_yield(void)
{
	uint64_t now;
	int timeout;
	struct ondri_timer *timer;

	if (!s_tick_fn)
		return -1;

	now = get_ticks();

	ondri_lock();
	/* find timers that need to be triggered */
	while (s_list && now >= s_list->next_trigger) {
		timer = s_list;
		s_list = timer->next;	/* remove this timer from list first */

		/* in periodic mode */
		if (timer->type == ONDRI_TYPE_PERIODIC) {
			timer->next_trigger = now + timer->interval;
			insert_timer(timer);
		} else {
			timer->stat = ONDRI_STAT_EXPIRED;
		}

		if (timer->cb.callback) {
			ondri_callback_fn callback = timer->cb.callback;
			void *user_data = timer->cb.user_data;

			ondri_unlock();
			callback(timer, user_data);
			ondri_lock();
		}
	}

	timeout = s_list ? (int)(s_list->next_trigger - now) : 0;
	ondri_unlock();

	return timeout;
}

enum ondri_stat ondri_stat_get(struct ondri_timer *timer)
{
	return timer ? timer->stat : ONDRI_STAT_IDLE;
}
