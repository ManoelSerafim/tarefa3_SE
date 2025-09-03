#include <stdio.h>
#include <stdlib.h>
#include "wifi_mqtt/connect.h"
#include "mpu6050.h"

#define PAYLOAD_MAX_LEN 512

// Simula leitura do MPU6050
void mpu6050_simulate(int16_t *accel, int16_t *gyro, float *temp) {
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        initialized = 1;
    }

    accel[0] = rand() % 32768 - 16384;
    accel[1] = rand() % 32768 - 16384;
    accel[2] = rand() % 32768 - 16384;

    gyro[0] = rand() % 32768 - 16384;
    gyro[1] = rand() % 32768 - 16384;
    gyro[2] = rand() % 32768 - 16384;

    *temp = 20.0f + (rand() % 1500) / 100.0f;
}

void publish_mpu6050_simulated(mqtt_client_t *client, const char *topic) {
    if (!client || !mqtt_state.connected) return;

    int16_t accel[3], gyro[3];
    float temp;

    // Simula leitura do MPU6050
    mpu6050_simulate(accel, gyro, &temp);

    // Converte para g e °/s
    float ax = accel[0] / 16384.0f;
    float ay = accel[1] / 16384.0f;
    float az = accel[2] / 16384.0f;
    float gx = gyro[0] / 131.0f;
    float gy = gyro[1] / 131.0f;
    float gz = gyro[2] / 131.0f;

    // Cria JSON
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "team", "desafio18");
    cJSON_AddStringToObject(root, "device", "bitdoglab18_manoel");
    cJSON_AddStringToObject(root, "sensor", "MPU-6050");

    cJSON *data = cJSON_CreateObject();

    // Para evitar valores gigantes -> formatar em string com 2 casas
    char buffer[32];

    cJSON *accel_json = cJSON_CreateObject();
    snprintf(buffer, sizeof(buffer), "%.2f", ax); cJSON_AddRawToObject(accel_json, "x", buffer);
    snprintf(buffer, sizeof(buffer), "%.2f", ay); cJSON_AddRawToObject(accel_json, "y", buffer);
    snprintf(buffer, sizeof(buffer), "%.2f", az); cJSON_AddRawToObject(accel_json, "z", buffer);

    cJSON *gyro_json = cJSON_CreateObject();
    snprintf(buffer, sizeof(buffer), "%.2f", gx); cJSON_AddRawToObject(gyro_json, "x", buffer);
    snprintf(buffer, sizeof(buffer), "%.2f", gy); cJSON_AddRawToObject(gyro_json, "y", buffer);
    snprintf(buffer, sizeof(buffer), "%.2f", gz); cJSON_AddRawToObject(gyro_json, "z", buffer);

    cJSON_AddItemToObject(data, "accel", accel_json);
    cJSON_AddItemToObject(data, "gyro", gyro_json);

    snprintf(buffer, sizeof(buffer), "%.2f", temp);
    cJSON_AddRawToObject(data, "temperature", buffer);

    cJSON_AddItemToObject(root, "data", data);

    // Gera string compacta
    char payload_static[256];
    if (!cJSON_PrintPreallocated(root, payload_static, sizeof(payload_static), 0)) {
        printf("Erro ao montar JSON\n");
        cJSON_Delete(root);
        return;
    }

    // Mostra no terminal
    printf("MQTT publish to '%s': %s\n", topic, payload_static);
    led_notify_message_sent();

    // Publica
    err_t err = mqtt_publish(client, topic, payload_static, strlen(payload_static), 0, 0, NULL, NULL);
    if (err != ERR_OK) {
        printf("Falha ao enviar publish: %d\n", err);
    }

    cJSON_Delete(root);
}
