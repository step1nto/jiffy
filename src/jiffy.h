#ifndef _JIFFY_H
#define _JIFFY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define JIFFY_USE_LOCK	1

enum jiffy_stat {
	JIFFY_STAT_IDLE,
	JIFFY_STAT_RUNNING,
	JIFFY_STAT_EXPIRED,
};

enum jiffy_type {
	JIFFY_TYPE_ONESHOT,
	JIFFY_TYPE_PERIODIC,
};

struct jiffy_timer {
	struct jiffy_timer *next;

	enum jiffy_type type;
	enum jiffy_stat  stat;

	uint64_t interval;
	uint64_t next_trigger;

	struct {
		void (*callback)(struct jiffy_timer *timer, void *user_data);
		void *user_data;
	} cb;
};

typedef uint64_t (*jiffy_tick_fn)(void);
typedef void (*jiffy_callback_fn)(struct jiffy_timer *timer, void *user_data);

int jiffy_init(void);
int jiffy_set_tick(jiffy_tick_fn tick_fn);
int jiffy_start(struct jiffy_timer *timer, enum jiffy_type type, uint64_t time,
		jiffy_callback_fn callback, void *user_data);
int jiffy_stop(struct jiffy_timer *timer);
int jiffy_yield(void);
enum jiffy_stat jiffy_stat_get(struct jiffy_timer *timer);

#ifdef __cplusplus
}
#endif

#endif
