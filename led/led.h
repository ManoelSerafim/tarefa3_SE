#ifndef LED_H
#define LED_H

#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "wifi_mqtt/connect.h"

void led_init(void);
void led_task(void *pvParameters);

// Chame isso quando enviar uma mensagem MQTT
void led_notify_message_sent(void);

#endif // LED_H
