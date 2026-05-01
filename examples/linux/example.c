#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>

#include "ondri.h"

static uint64_t get_platform_ticks(void)
{
	struct timeval tv;

	gettimeofday(&tv, NULL);
	return (uint64_t)tv.tv_sec;
}

static void timer_callback(struct ondri_timer *timer, void *user_data)
{
	static int tim7_cnt;

	printf("Timer %s fired at %lu s\n", (const char *)user_data, get_platform_ticks());

	switch (*(const char *)user_data) {
	case '7':
		tim7_cnt++;
		if (tim7_cnt >= 10) {
			ondri_stop(timer);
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
	struct ondri_timer t0;
	struct ondri_timer t1;
	struct ondri_timer t2;
	struct ondri_timer t3;
	struct ondri_timer t4;
	struct ondri_timer t5;
	struct ondri_timer t6;
	struct ondri_timer t7;
	struct ondri_timer t8;
	struct ondri_timer t9;

	ondri_init();
	ondri_set_tick(get_platform_ticks);

	ondri_start(&t0, ONDRI_TYPE_PERIODIC,  9, timer_callback, "0");
	ondri_start(&t1, ONDRI_TYPE_PERIODIC,  3, timer_callback, "1");
	ondri_start(&t2, ONDRI_TYPE_PERIODIC,  5, timer_callback, "2");
	ondri_start(&t3, ONDRI_TYPE_ONESHOT,   7, timer_callback, "3");
	ondri_start(&t4, ONDRI_TYPE_PERIODIC,  5, timer_callback, "4");
	ondri_start(&t5, ONDRI_TYPE_PERIODIC,  6, timer_callback, "5");
	ondri_start(&t6, ONDRI_TYPE_PERIODIC,  2, timer_callback, "6");
	ondri_start(&t7, ONDRI_TYPE_PERIODIC,  1, timer_callback, "7");
	ondri_start(&t8, ONDRI_TYPE_ONESHOT,  12, timer_callback, "8");
	ondri_start(&t9, ONDRI_TYPE_PERIODIC, 10, timer_callback, "9");

	while (1)
		sleep(ondri_yield());

	return 0;
}
