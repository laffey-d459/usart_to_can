#include "bsp_config.h"
#include "task_com.h"
#include "task_can.h"
#include "task_data.h"
#include "task_sensor.h"

int main()
{
    board_init();

    task_com_init();
    task_can_init();
    task_sensor_init();

    bsp_gpio_set_led(1);
    while (1)
    {
        task_data();
        CLOCK_TASK(1, TASK_SENSOR_PERIOD, task_sensor);
    }
}
