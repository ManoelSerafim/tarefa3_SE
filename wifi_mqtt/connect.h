#ifndef MQTT_CONNECTION_H
#define MQTT_CONNECTION_H

#include <stdbool.h>
#include "lwip/apps/mqtt.h"
#include "lwip/ip_addr.h"
#include "pico/cyw43_arch.h"
#include "lwip/dns.h"
#include "lwip/apps/mqtt.h"
#include "lwip/apps/sntp.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// Configurações Wi-Fi
#define WIFI_SSID "Casa tec"
#define WIFI_PASS "78955123"

// Configurações MQTT
#ifndef MQTT_PORT
#define MQTT_PORT 1883
#endif

#define MQTT_SERVER "mqtt.iot.natal.br"
#define MQTT_USER   "desafio18"
#define MQTT_PASS   "desafio18.laica"

typedef struct {
    mqtt_client_t *mqtt_client;
    ip_addr_t broker_ip;
    bool connected;
} MQTT_State;

extern MQTT_State mqtt_state;

// Inicializa e conecta Wi-Fi
void wifi_connect(void);

// Resolve o IP do broker MQTT via DNS
void resolve_mqtt_broker(MQTT_State *state);

// Conecta no broker MQTT
void mqtt_connect_broker(MQTT_State *state);

// Callback para eventos de conexão MQTT
void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status);

// Callback para resolução DNS
void dns_found_cb(const char *hostname, const ip_addr_t *ipaddr, void *arg);


#endif // MQTT_CONNECTION_H
