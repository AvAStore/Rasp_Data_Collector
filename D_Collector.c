#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/clocks.h"
#include "hardware/structs/pll.h"
#include "hardware/structs/clocks.h"
#include "FreeRTOS.h"
#include "task.h"
#include "hardware/i2c.h"
#include "bmp280.h"

//Define Macros here
#define RED_LED_PIN 16
#define YELLOW_LED_PIN 17

#define I2C_PORT i2c0
#define I2C_SDA 8
#define I2C_SCL 9
#define DEV_ADDR 0x76

//Define function prototyoes here
void vRedLEDTask( void * pvParameters );
void DataCollectTask( void * pvParameters );

// Main function implementation
int main() {

stdio_init_all();

gpio_init(RED_LED_PIN);
gpio_init(YELLOW_LED_PIN);
gpio_set_dir(RED_LED_PIN, GPIO_OUT);
gpio_set_dir(YELLOW_LED_PIN, GPIO_OUT);


BaseType_t xReturned;

TaskHandle_t xRedLEDHandle = NULL;
TaskHandle_t xDataCollectHandle = NULL;

/* Create the task, storing the handle. */
    xReturned = xTaskCreate(
                    vRedLEDTask,       /* Function that implements the task. */
                    "RED LED Task",   /* Text name for the task. */
                    512,             /* Stack size in words, not bytes. */
                    NULL,            /* Parameter passed into the task. */
                    tskIDLE_PRIORITY + 1,/* Priority at which the task is created. */
                    &xRedLEDHandle );   

    xReturned = xTaskCreate(
                    DataCollectTask,       /* Function that implements the task. */
                    "Data Collect Task",   /* Text name for the task. */
                    512,             /* Stack size in words, not bytes. */
                    NULL,            /* Parameter passed into the task. */
                    tskIDLE_PRIORITY + 1,/* Priority at which the task is created. */
                    &xDataCollectHandle ); 

                    
    vTaskStartScheduler();
    
    while(1)
    {
        /* Not Using */
    }

}
/*********************************************************
*Task Implementation 
**********************************************************
*/

// Red LED task implementation /functionality 
void vRedLEDTask( void * pvParameters )
{
    (void) pvParameters;

    for( ;; )
    {
        gpio_put(RED_LED_PIN, 1);
        vTaskDelay(200);
        gpio_put(RED_LED_PIN, 0);
        vTaskDelay(200);
    }
}

// Data Collecting task implementation/functionality 
void DataCollectTask( void * pvParameters )
{

    (void) pvParameters;
    vTaskDelay(5000);

    
    int32_t adc_T, adc_P;

    i2c_init(I2C_PORT, 100 * 1000);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    bmp280_init(I2C_PORT, DEV_ADDR);

    for( ;; )
    {
        bmp280_read_raw(I2C_PORT, DEV_ADDR, &adc_T, &adc_P);

        int32_t temp = bmp280_compensate_T(adc_T);
        uint32_t press = bmp280_compensate_P(adc_P);

        float temperature = temp / 100.0f;
        float pressure_hPa = (press / 256.0f) / 100.0f;

        printf("Still New Temp: %.2f °C | Pressure: %.2f hPa\n",
                temperature, pressure_hPa);

        gpio_put(YELLOW_LED_PIN, 1);
        vTaskDelay(1000);
        gpio_put(YELLOW_LED_PIN, 0);
        vTaskDelay(1000);
    }
}
