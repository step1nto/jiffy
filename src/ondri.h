#ifndef _ONDRI_H
#define _ONDRI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ONDRI_USE_LOCK	1

enum ondri_stat {
	ONDRI_STAT_IDLE,
	ONDRI_STAT_RUNNING,
	ONDRI_STAT_EXPIRED,
};

enum ondri_type {
	ONDRI_TYPE_ONESHOT,
	ONDRI_TYPE_PERIODIC,
};

struct ondri_timer {
	struct ondri_timer *next;

	enum ondri_type type;
	enum ondri_stat  stat;

	uint64_t interval;
	uint64_t next_trigger;

	struct {
		void (*callback)(struct ondri_timer *timer, void *user_data);
		void *user_data;
	} cb;
};

typedef uint64_t (*ondri_tick_fn)(void);
typedef void (*ondri_callback_fn)(struct ondri_timer *timer, void *user_data);

int ondri_init(void);
int ondri_set_tick(ondri_tick_fn tick_fn);
int ondri_start(struct ondri_timer *timer, enum ondri_type type, uint64_t time,
		ondri_callback_fn callback, void *user_data);
int ondri_stop(struct ondri_timer *timer);
int ondri_yield(void);
enum ondri_stat ondri_stat_get(struct ondri_timer *timer);

#ifdef __cplusplus
}
#endif

#endif
