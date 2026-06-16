#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include "config.h"
#include "stepper.h"
#include "webserver.h"

StepperController stepper;
AsyncWebServer    server(80);

// ─── Conexão WiFi ─────────────────────────────────────────────────────────────
void connectWiFi() {
    Serial.printf("\n[WiFi] Conectando a '%s'", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        if (++attempts > 40) {
            Serial.println("\n[WiFi] FALHA — reiniciando em 5 s…");
            delay(5000);
            ESP.restart();
        }
    }

    Serial.printf("\n[WiFi] Conectado!\n");
    Serial.printf("[WiFi] IP: http://%s\n\n", WiFi.localIP().toString().c_str());
}

// ─── Setup ────────────────────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    delay(200);

    stepper.begin();
    connectWiFi();
    setupWebServer(server, stepper);

    Serial.println("[Sistema] Pronto. Acesse a interface pelo IP acima.");
}

// ─── Loop ─────────────────────────────────────────────────────────────────────
void loop() {
    // Executa os passos do movimento contínuo sem bloquear o loop
    stepper.serviceContinuous();

    // Yield periódico para o scheduler da ESP32 / watchdog
    delay(1);
}
