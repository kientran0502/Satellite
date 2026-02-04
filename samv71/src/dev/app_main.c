#include <stdint.h>
#include "app_main.h"
#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "M2_BSP/bsp_peripheral/bsp_laser/bsp_laser.h"
#include "FreeRTOS.h"
#include "task.h"
#include "M3_Devices/components/spi/spi_io.h"
#include "peripheral/pio/plib_pio.h"

#define LED_MASK   (1u << 23)

uint8_t str[] = "12345\n";
uint8_t num = 1;
osThreadAttr_t laser_attr = {
        .name = "USB_Task",
        .stack_size = 4096,
        .priority = configMAX_PRIORITIES - 3
};

SPI_Io_t test =
{
    .ui32SpiPort = 1,
};

void vLaserTask(void *pvParameters)
{
    bsp_laser_init();
    for (;;)
    {
        
        bsp_laser_ext_sw_on(3);
        bsp_laser_ext_set_dac(50);
        
//        spi_io_write_sync(&test, str, 6);
//        SPI0_Write(str, 6);
//        num++;
        osThreadFeed();
        osDelay(pdMS_TO_TICKS(1000));
//        osDelay(pdMS_TO_TICKS(1000)); // delay 1s
    }
}

void app_main(void)
{
//    bsp_laser_init();
    
//    xTaskCreate(vLaserTask, "vLaserTask", 1024, NULL, tskIDLE_PRIORITY+1, NULL);

//    vTaskStartScheduler();

    while(1)
    {
//        bsp_laser_int_sw_on(num);
//        for(int i = 0; i <= 8000000; i++)
//        {
//            __NOP();
//        }
//        num++;
    }
}

