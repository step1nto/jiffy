#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>

#include "jiffy.h"

static uint64_t get_platform_ticks(void)
{
	struct timeval tv;

	gettimeofday(&tv, NULL);
	return (uint64_t)tv.tv_sec;
}

static void timer_callback(struct jiffy_timer *timer, void *user_data)
{
	static int tim7_cnt;

	printf("Timer %s fired at %lu s\n", (const char *)user_data, get_platform_ticks());

	switch (*(const char *)user_data) {
	case '7':
		tim7_cnt++;
		if (tim7_cnt >= 10) {
			jiffy_stop(timer);
			printf("Tim7 Stopped %d\n", tim7_cnt);
			return;
		}
		break;
	case '8':
		printf("Tim8 Shoot\n");
		break;
	default:
		break;
	}
}

int main(void)
{
	struct jiffy_timer t0;
	struct jiffy_timer t1;
	struct jiffy_timer t2;
	struct jiffy_timer t3;
	struct jiffy_timer t4;
	struct jiffy_timer t5;
	struct jiffy_timer t6;
	struct jiffy_timer t7;
	struct jiffy_timer t8;
	struct jiffy_timer t9;

	jiffy_init();
	jiffy_set_tick(get_platform_ticks);

	jiffy_start(&t0, JIFFY_TYPE_PERIODIC,  9, timer_callback, "0");
	jiffy_start(&t1, JIFFY_TYPE_PERIODIC,  3, timer_callback, "1");
	jiffy_start(&t2, JIFFY_TYPE_PERIODIC,  5, timer_callback, "2");
	jiffy_start(&t3, JIFFY_TYPE_ONESHOT,   7, timer_callback, "3");
	jiffy_start(&t4, JIFFY_TYPE_PERIODIC,  5, timer_callback, "4");
	jiffy_start(&t5, JIFFY_TYPE_PERIODIC,  6, timer_callback, "5");
	jiffy_start(&t6, JIFFY_TYPE_PERIODIC,  2, timer_callback, "6");
	jiffy_start(&t7, JIFFY_TYPE_PERIODIC,  1, timer_callback, "7");
	jiffy_start(&t8, JIFFY_TYPE_ONESHOT,  12, timer_callback, "8");
	jiffy_start(&t9, JIFFY_TYPE_PERIODIC, 10, timer_callback, "9");

	while (1)
		sleep(jiffy_yield());

	return 0;
}
