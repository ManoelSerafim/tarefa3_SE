#include <stdio.h>
#include "pico/stdlib.h"
#include "wifi_mqtt/connect.h"
#include "mpu6050/mpu6050.h"
#include "led/led.h"
#include "mpu6050/mpu6050.h"

#include "FreeRTOS.h"
#include "task.h"

// lwip_task: Task FreeRTOS que executa o loop do lwIP
void lwip_task(void *pvParameters) {
    while (1) {
        cyw43_arch_poll();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void mqtt_task(void *pvParameters) {
    // Espera WiFi conectar
    while(!cyw43_wifi_link_status(&cyw43_state, CYW43_ITF_STA)) {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
    // Inicia conexão MQTT
    resolve_mqtt_broker(&mqtt_state);
    
    // Loop para manter a conexão
   while (1) {
    if (!mqtt_state.connected) {
        resolve_mqtt_broker(&mqtt_state);
        vTaskDelay(pdMS_TO_TICKS(10000));  
    } else {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
}

void task_publish(void *pvParameters) {
    mqtt_client_t *client = (mqtt_client_t *)pvParameters;

    // Aguarda até o client ser válido
    while (client == NULL || !mqtt_state.connected) {
        vTaskDelay(pdMS_TO_TICKS(100));
        client = mqtt_state.mqtt_client; // atualiza ponteiro caso tenha mudado
    }

    const char *topic = "ha/desafio18/manoel.serafim/mpu6050";

    for (;;) {
        publish_mpu6050_simulated(client, topic);
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

int main()
{
    stdio_init_all();
    led_init();
    //mpu6050_init();

    // Inicializa Wi-Fi
    wifi_connect();
    // Cria a task do lwIP
    xTaskCreate(lwip_task, "lwip_task", 256, NULL, 2, NULL);
    // Cria a task MQTT
    xTaskCreate(mqtt_task, "mqtt_task", 512, NULL, 2, NULL);
    // Cria a task do LED
    xTaskCreate(led_task, "led_task", 128, NULL, 1, NULL);
    // Cria a task de publicação do MPU6050
    xTaskCreate(task_publish, "task_publish", 512, (void *)mqtt_state.mqtt_client, 1, NULL);

    vTaskStartScheduler();
    while (true);
    
}
