#include "bsp_config.h"
#include "task_com.h"
#include "task_can.h"
#include "task_data.h"

int main()
{
    board_init();

    task_com_init();
    task_can_init();

    while (1)
    {
        task_data();
    }
}
