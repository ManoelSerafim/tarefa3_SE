#include "led.h"

const uint led_pin_green = 11;
static volatile int led_blink_request = 0;

void led_init(void) {
    gpio_init(led_pin_green);
    gpio_set_dir(led_pin_green, GPIO_OUT);
}


void led_notify_message_sent(void) {
    led_blink_request = 1; // marca para piscar
}

void led_task(void *pvParameters) {
    for (;;) {
        if (led_blink_request) {
            gpio_put(led_pin_green, 1);
            vTaskDelay(pdMS_TO_TICKS(100));
            gpio_put(led_pin_green, 0);
            vTaskDelay(pdMS_TO_TICKS(100));
            led_blink_request = 0; // reseta flag
        } else {
            vTaskDelay(pdMS_TO_TICKS(10)); // evita ocupar CPU
        }
    }
}
