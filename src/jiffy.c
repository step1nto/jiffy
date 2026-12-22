#include <stdlib.h>
#include "jiffy.h"

#if (JIFFY_USE_LOCK == 1)
	#if defined(__linux__)
		#include <pthread.h>
		typedef pthread_mutex_t	    jiffy_lock_t;
		#define jiffy_lock()	    pthread_mutex_lock(&s_lock)
		#define jiffy_unlock()	    pthread_mutex_unlock(&s_lock)
		#define jiffy_lock_init()   pthread_mutex_init(&s_lock, NULL)
	#elif defined(USE_FREERTOS)
		/* TODO */
	#else
		typedef volatile uint32_t   jiffy_lock_t;
		#define jiffy_lock()	    do { s_lock = 1; } while (0)
		#define jiffy_unlock()	    do { s_lock = 0; } while (0)
		#define jiffy_lock_init()   do { s_lock = 1; } while (0)
	#endif

	static jiffy_lock_t s_lock;
#else
	#define jiffy_lock()
	#define jiffy_unlock()
	#define jiffy_lock_init()
#endif

static struct jiffy_timer *s_list;
static jiffy_tick_fn        s_tick_fn;

static uint64_t get_ticks(void)
{
	return s_tick_fn ? s_tick_fn() : 0;
}

static void remove_timer(struct jiffy_timer *timer)
{
	struct jiffy_timer **iter = &s_list;

	while (*iter) {
		if (*iter == timer) {
			*iter = timer->next;
			timer->stat = JIFFY_STAT_IDLE;
			break;
		}
		iter = &(*iter)->next;
	}
}

static void insert_timer(struct jiffy_timer *timer)
{
	struct jiffy_timer **iter = &s_list;

	/* insert in ascending order of next trigger time */
	while (*iter && (*iter)->next_trigger < timer->next_trigger)
		iter = &(*iter)->next;
	timer->next = *iter;
	*iter = timer;
}

int jiffy_init(void)
{
	jiffy_lock_init();
	return 0;
}

int jiffy_set_tick(jiffy_tick_fn tick_fn)
{
	if (tick_fn) {
		s_tick_fn = tick_fn;
		return 0;
	}
	return -1;
}

int jiffy_start(struct jiffy_timer *timer, enum jiffy_type type, uint64_t time,
		jiffy_callback_fn callback, void *user_data)
{
	if (!timer || !time || !callback || !s_tick_fn)
		return -1;

	jiffy_lock();
	remove_timer(timer);
	timer->type = type;
	timer->interval = time;
	timer->next_trigger = get_ticks() + time;
	timer->stat = JIFFY_STAT_RUNNING;
	timer->cb.callback = callback;
	timer->cb.user_data = user_data;
	insert_timer(timer);
	jiffy_unlock();
	return 0;
}

int jiffy_stop(struct jiffy_timer *timer)
{
	if (timer == NULL) return -1;

	jiffy_lock();
	remove_timer(timer);
	jiffy_unlock();
	return 0;
}

int jiffy_yield(void)
{
	uint64_t now;
	int timeout;
	struct jiffy_timer *timer;

	if (!s_tick_fn)
		return -1;

	now = get_ticks();

	jiffy_lock();
	/* find timers that need to be triggered */
	while (s_list && now >= s_list->next_trigger) {
		timer = s_list;
		s_list = timer->next;	/* remove this timer from list first */

		/* in periodic mode */
		if (timer->type == JIFFY_TYPE_PERIODIC) {
			timer->next_trigger = now + timer->interval;
			insert_timer(timer);
		} else {
			timer->stat = JIFFY_STAT_EXPIRED;
		}

		if (timer->cb.callback) {
			jiffy_callback_fn callback = timer->cb.callback;
			void *user_data = timer->cb.user_data;

			jiffy_unlock();
			callback(timer, user_data);
			jiffy_lock();
		}
	}

	timeout = s_list ? (int)(s_list->next_trigger - now) : 0;
	jiffy_unlock();

	return timeout;
}

enum jiffy_stat jiffy_stat_get(struct jiffy_timer *timer)
{
	return timer ? timer->stat : JIFFY_STAT_IDLE;
}
