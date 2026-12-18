#ifndef __TASK_SENSOR_H_
#define __TASK_SENSOR_H_

#include <stdint.h>
#include <string.h>

#define TASK_SENSOR_PERIOD (1) // 传感器任务周期

void task_sensor_init(void);
void task_sensor(void);

#endif
