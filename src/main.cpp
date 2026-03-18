#include <Arduino.h>
#include <Network.h>
#include <WiFi.h>
#include <ESP_HostedOTA.h>
#include <cstring>

extern "C" {
#include "esp32-hal-hosted.h"
}

#ifndef WIFI_SSID
#define WIFI_SSID "SEU_WIFI"
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "SUA_SENHA"
#endif

namespace {
constexpr uint32_t kConnectTimeoutMs = 25000;
constexpr const char* kPlaceholderSsid = "SEU_WIFI";
constexpr const char* kPlaceholderPassword = "SUA_SENHA";

bool credentialsConfigured() {
  if (strlen(WIFI_SSID) == 0 || strlen(WIFI_PASSWORD) == 0) {
    return false;
  }
  if (strcmp(WIFI_SSID, kPlaceholderSsid) == 0 || strcmp(WIFI_PASSWORD, kPlaceholderPassword) == 0) {
    return false;
  }
  return true;
}

void printHostedVersions() {
  uint32_t hostMajor = 0;
  uint32_t hostMinor = 0;
  uint32_t hostPatch = 0;
  uint32_t slaveMajor = 0;
  uint32_t slaveMinor = 0;
  uint32_t slavePatch = 0;

  hostedGetHostVersion(&hostMajor, &hostMinor, &hostPatch);
  hostedGetSlaveVersion(&slaveMajor, &slaveMinor, &slavePatch);

  Serial.printf("[HOSTED] Host(P4): %lu.%lu.%lu\n", hostMajor, hostMinor, hostPatch);
  Serial.printf("[HOSTED] Slave(C6): %lu.%lu.%lu\n", slaveMajor, slaveMinor, slavePatch);
}

bool connectWiFi() {
  Serial.printf("[WIFI] Conectando em '%s'...\n", WIFI_SSID);
  WiFi.STA.connect(WIFI_SSID, WIFI_PASSWORD);

  const uint32_t start = millis();
  while (WiFi.STA.status() != WL_CONNECTED) {
    delay(250);
    Serial.print('.');
    if (millis() - start > kConnectTimeoutMs) {
      Serial.println();
      Serial.println("[WIFI] Timeout de conexao.");
      return false;
    }
  }

  Serial.println();
  Serial.println("[WIFI] Conectado.");
  Serial.print("[WIFI] IP: ");
  Serial.println(WiFi.STA.localIP());
  return true;
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("============================================");
  Serial.println("  ESP-Hosted C6 Updater (P4 Host)");
  Serial.println("============================================");

  if (!Network.begin()) {
    Serial.println("[NET] Falha em Network.begin().");
    return;
  }
  Serial.println("[NET] Network.begin() OK.");

  if (!WiFi.STA.begin()) {
    Serial.println("[WIFI] Falha em WiFi.STA.begin().");
    return;
  }
  Serial.println("[WIFI] WiFi.STA.begin() OK.");

  if (!credentialsConfigured()) {
    Serial.println("[WIFI] Configure WIFI_SSID e WIFI_PASSWORD no platformio.ini antes de rodar.");
    return;
  }

  if (!connectWiFi()) {
    Serial.println("[HOSTED] Sem Wi-Fi, update nao pode continuar.");
    return;
  }

  if (!hostedIsInitialized()) {
    Serial.println("[HOSTED] Nao inicializado. Verifique stack P4<->C6.");
  } else {
    Serial.println("[HOSTED] Inicializado.");
  }

  printHostedVersions();

  Serial.println("[HOSTED] Verificando se ha update para o C6...");
  const bool hasUpdate = hostedHasUpdate();

  printHostedVersions();

  if (!hasUpdate) {
    Serial.println("[HOSTED] Sem update disponivel ou nao foi possivel validar versao do C6.");
    Serial.println("[HOSTED] Se continuar erro rpc_core, considere regravar C6 manualmente.");
    return;
  }

  Serial.println("[HOSTED] Update disponivel. Iniciando update OTA do C6...");
  const bool updateOk = updateEspHostedSlave();
  if (!updateOk) {
    Serial.println("[HOSTED] Falha no update do C6.");
    return;
  }

  Serial.println("[HOSTED] Update concluido com sucesso. Reiniciando P4...");
  delay(1500);
  ESP.restart();
}

void loop() {
  delay(1000);
}
