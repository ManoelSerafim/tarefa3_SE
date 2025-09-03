#include "connect.h"

MQTT_State mqtt_state = {0};

// wifi_connect: Inicializa e conecta ao Wi-Fi
void wifi_connect(void) {
    if (cyw43_arch_init()) {
        printf("Falha ao inicializar Wi-Fi\n");
        return;
    }
    cyw43_arch_enable_sta_mode();

    printf("Conectando Wi-Fi...\n");
    if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS,
        CYW43_AUTH_WPA2_AES_PSK, 30000)) {
        printf("Falha na conexão Wi-Fi.\n");
        return;
    } else {
        printf("Wi-Fi conectado!\n");
    }
}
// resolve_mqtt_broker: Resolve o IP do broker MQTT via DNS
void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status) {
    MQTT_State *state = (MQTT_State *)arg;
    if (status == MQTT_CONNECT_ACCEPTED) {
        printf("MQTT conectado!\n");
        state->connected = true;
    } else {
        printf("Falha conexão MQTT: %d\n", status);
        state->connected = false;
    }
}

// dns_found_cb: Callback para resolução DNS
void dns_found_cb(const char *hostname, const ip_addr_t *ipaddr, void *arg) {
    MQTT_State *state = (MQTT_State *)arg;
    if (ipaddr) {
        printf("DNS resolvido: %s -> %s\n", hostname, ipaddr_ntoa(ipaddr));
        state->broker_ip = *ipaddr;
        state->connected = false;  // Força reconexão
    } else {
        printf("Falha ao resolver DNS para %s\n", hostname);
        state->connected = false;
    }
}


void mqtt_connect_broker(MQTT_State *state) {
    if (state->mqtt_client == NULL) {
        state->mqtt_client = mqtt_client_new();
        if (state->mqtt_client == NULL) {
            printf("Erro ao criar cliente MQTT\n");
            return;
        }
    }
// Configurações de conexão MQTT

    struct mqtt_connect_client_info_t ci = {
        .client_id   = "picoW-client",
        .client_user = MQTT_USER,
        .client_pass = MQTT_PASS,
        .keep_alive  = 60
    };

// Conecta ao broker MQTT
    printf("Conectando ao broker MQTT em %s...\n", ipaddr_ntoa(&state->broker_ip));

    cyw43_arch_lwip_begin();
    err_t err = mqtt_client_connect(state->mqtt_client, &state->broker_ip,
                                   MQTT_PORT, mqtt_connection_cb, state, &ci);
    cyw43_arch_lwip_end();

    if (err != ERR_OK) {
        printf("Erro ao iniciar conexão MQTT: %d\n", err);
    }
}

// resolve_mqtt_broker: Resolve o IP do broker MQTT via DNS
void resolve_mqtt_broker(MQTT_State *state) {
    printf("Resolvendo DNS para %s...\n", MQTT_SERVER);
    cyw43_arch_lwip_begin();
    err_t err = dns_gethostbyname(MQTT_SERVER, &state->broker_ip, dns_found_cb, state);
    cyw43_arch_lwip_end();

    if (err == ERR_OK) {
        printf("DNS em cache: %s\n", ipaddr_ntoa(&state->broker_ip));
        mqtt_connect_broker(state);
    } else if (err != ERR_INPROGRESS) {
        printf("Erro ao iniciar resolução DNS: %d\n", err);
    }
}
