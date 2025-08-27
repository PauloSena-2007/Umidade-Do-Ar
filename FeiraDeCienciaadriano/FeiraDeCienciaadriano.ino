#include "DHT.h"

#define DHTPIN D4        // Pino conectado ao DATA do DHT
#define DHTTYPE DHT11    // Troque para DHT22 se for esse o modelo

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Teste do sensor DHT...");
}

void loop() {
  delay(2000);  // espera 2s entre leituras

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Falha ao ler do sensor DHT!");
    return;
  }

  Serial.print("Umidade: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Temperatura: ");
  Serial.print(t);
  Serial.println(" °C");
}
