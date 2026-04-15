#include <stdio.h>
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/gptimer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdbool.h>

#define LED 18
static const char *TAG = "FREE_RUNNING_TIME_STAMP GPTIMER";
enum {LO, HI};


void app_main(void)
{
    ESP_LOGI(TAG,"Hello from FREE_RUNNING_TIME_STAMP tutorial");
    //configure struct gpio_config_t
    gpio_config_t tonya =
    {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 1ULL<<LED,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE
    };
    gpio_config(&tonya);

    //configure struct gptimer_config_t
    
    gptimer_config_t phil =
    {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000 * 1000,// 1us
        .intr_priority = 0
    };
    gptimer_handle_t isla;

    //create new timer
    gptimer_new_timer(&phil, &isla);

    //enable timer
    gptimer_enable(isla);


    // initialise the gptimer counting from 0
    uint64_t start_value = 0;
    gptimer_set_raw_count(isla, start_value);

    //start counting of gptimer
    gptimer_start(isla);
    uint64_t current_value;
    bool led_state = LO;

    while(1)
    {
        //get the current count value of the timer
        gptimer_get_raw_count(isla, &current_value);
        ESP_LOGI(TAG, "Timestamp: %llu us", (unsigned long long) current_value);// microseconds
        ESP_LOGI(TAG, "%.3f s", current_value / 1e6);// seconds
        gpio_set_level(LED, led_state);
        vTaskDelay(1000/portTICK_PERIOD_MS);
        led_state= !led_state;
    }
}
    /*I (271) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 18 us
I (271) FREE_RUNNING_TIME_STAMP GPTIMER: 0.000 s
I (1281) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 1006523 us
I (1281) FREE_RUNNING_TIME_STAMP GPTIMER: 1.007 s
I (2281) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 2006519 us
I (2281) FREE_RUNNING_TIME_STAMP GPTIMER: 2.007 s
I (3281) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 3006519 us
I (3281) FREE_RUNNING_TIME_STAMP GPTIMER: 3.007 s
I (4281) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 4006519 us
I (4281) FREE_RUNNING_TIME_STAMP GPTIMER: 4.007 s
I (5281) FREE_RUNNING_TIME_STAMP GPTIMER: Timestamp: 5006519 us*/
