#ifndef mpu6050_h
#define mpu6050_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "cJSON.h"
#include "wifi_mqtt/connect.h"
#include "lwip/apps/mqtt.h"
#include "led/led.h"

void publish_mpu6050(mqtt_client_t *client, const char *topic);
void publish_mpu6050_simulated(mqtt_client_t *client, const char *topic);
void mpu6050_init();

#endif
