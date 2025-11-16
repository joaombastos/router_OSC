#include <WiFi.h>
#include <AsyncUDP.h>
#include <OSCMessage.h>

// ===== CONFIGURAÇÃO DA REDE =====
const char* ssid = "ESP32_OSC";
const char* password = "12345678";

// ===== CONFIGURAÇÃO DE PORTAS =====
const int localPort = 8000;   // Porta do ESP32 (recebe OSC do TouchOSC)
const int macPort   = 9000;   // Porta do Mac (recebe OSC reenviado)

// ===== CONFIGURAÇÃO DO MAC =====
// ⚠️ Ajusta para o IP que o Mac vai usar (fixo)
IPAddress macIP(192, 168, 4, 2);

AsyncUDP udp;

void setup() {
  Serial.begin(115200);

  // Cria rede Wi-Fi local
  WiFi.softAP(ssid, password);
  IPAddress ip = WiFi.softAPIP();

  // Inicia servidor UDP
  if (udp.listen(localPort)) {

    udp.onPacket([](AsyncUDPPacket packet) {
      // Reencaminhar o pacote para o Mac
      udp.writeTo(packet.data(), packet.length(), macIP, macPort);
    });
  }
}

void loop() {
  // AsyncUDP não precisa de loop ativo
}
