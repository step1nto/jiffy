
# **Onndori**

[👉中文](README_zh-cn.md)

**Onndori** is a lightweight and portable software timer library for embedded systems, supporting both one-shot and periodic timers. It is simple to integrate, platform-agnostic, and thread-safe.


This project is inspired by [MultiTimer](https://github.com/0x1abin/MultiTimer) Project, and incorporates some self-perceived optimizations and improvements based on its core design. The Onndori component retains its lightweight and efficient structure while enhancing usability, portability, and certain platform-specific implementations.

---

## **Features**

- **Timer Modes**:
  - One-shot: Fires once after a specified interval.
  - Periodic: Fires repeatedly at a specified interval.
- **Platform Support**:
  - Compatible with Linux, FreeRTOS, or bare-metal environments.
  - Customizable tick function for system-specific timekeeping.
- **Thread Safety**:
  - Uses platform-specific locking mechanisms.
- **Efficient Scheduling**:
  - Maintains timers in ascending order of their next trigger time.
- **Callback Mechanism**:
  - Executes user-defined functions when timers expire.

---

## **Example**

Below is an excerpt from `example.c` demonstrating important parts of the timer usage:

```c
#include "ondri.h"
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

/* Platform-specific tick function */
uint64_t GetPlatformTicks(void)
{
	struct timeval tv;

	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1000 + tv.tv_usec / 1000; /* Milliseconds */
}

/* Timer callback function */
void TimerCallback(struct ondri_timer *timer, void *user_data)
{
	static int tim7_cnt;

	printf("Timer %s fired at %lu s\n", (const char *)user_data, GetPlatformTicks());

	switch (*(const char *)user_data) {
	case '7':
		tim7_cnt++;
		if (tim7_cnt >= 10) {
			ondri_stop(timer);
			printf("Tim7 Stopped %d\n", tim7_cnt);
		}
		break;
	case '8':
		printf("Tim8 Stopped\n");
		break;
	default:
		break;
	}
}

int main(void)
{
	struct ondri_timer t6;
	struct ondri_timer t7;
	struct ondri_timer t8;

	/* Initialize the timer library */
	ondri_init();

	/* Set the tick provider */
	ondri_set_tick(GetPlatformTicks);

	/* Start timers */
	ondri_start(&t6, ONDRI_TYPE_PERIODIC,  200, TimerCallback, "6"); /* Periodic */
	ondri_start(&t7, ONDRI_TYPE_PERIODIC,  100, TimerCallback, "7"); /* Periodic */
	ondri_start(&t8, ONDRI_TYPE_ONESHOT,  1200, TimerCallback, "8"); /* One-shot */

	/* Main loop */
	while (1)
		usleep(ondri_yield() * 1000);

	return 0;
}

```

For the complete code, refer to `example.c` in the repository.

---

## **License**

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.