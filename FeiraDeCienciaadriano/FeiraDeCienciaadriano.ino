#include <ESP8266WiFi.h>
#include "DHT.h"

#define DHTPIN 2        // Pino do DHT (GPIO2 = D4 no NodeMCU)
#define DHTTYPE DHT11   // Troque para DHT22 se for esse
DHT dht(DHTPIN, DHTTYPE);

// Wi-Fi
const char* ssid = "SUA_REDE_WIFI";
const char* password = "SENHA_WIFI";

// ThingSpeak
const char* server = "api.thingspeak.com";
String apiKey = "SUA_WRITE_API_KEY";

WiFiClient client;

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  // Conecta no Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado!");
}

void loop() {
  float temp = dht.readTemperature();
  float umid = dht.readHumidity();

  if (isnan(temp) || isnan(umid)) {
    Serial.println("Falha na leitura do sensor!");
    return;
  }

  // Envia para o ThingSpeak
  if (client.connect(server, 80)) {
    String url = "/update?api_key=" + apiKey +
                 "&field1=" + String(temp) +
                 "&field2=" + String(umid);

    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");
    Serial.println("Dados enviados -> " + url);
  }

  delay(20000); // ThingSpeak aceita 1 leitura a cada 15 seg
}
