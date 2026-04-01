#define BLYNK_TEMPLATE_ID "TMPL6poajJ062"
#define BLYNK_TEMPLATE_NAME "migren"
#define BLYNK_AUTH_TOKEN "Y3134XjFia-VyHnUGtRJ0V9AII_Tw4EZ"

#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WiFi
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// Pin
#define DHTPIN 4
#define DHTTYPE DHT22

#define LDR_PIN 34
#define SOIL_PIN 35

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void sendData() {
  float suhu = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(suhu) || isnan(hum)) {
    Serial.println("Gagal baca DHT!");
    return;
  }

  int ldrValue = analogRead(LDR_PIN);
  int soilValue = analogRead(SOIL_PIN);

  int cahaya = map(ldrValue, 0, 4095, 0, 100);
  int tanah = map(soilValue, 0, 4095, 100, 0);

  cahaya = constrain(cahaya, 0, 100);
  tanah = constrain(tanah, 0, 100);

  // Kirim ke Blynk
  Blynk.virtualWrite(V0, suhu);
  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, cahaya);
  Blynk.virtualWrite(V3, tanah);

  // ===== KESIMPULAN =====
  String status = "";

  if (suhu > 32) {
  status += "Suhu tinggi | ";
  } else {
    status += "Suhu normal | ";
  }
  if (hum < 30) {
  status += "Tidak lembap | ";
  } else {
    status += "Lembap | ";
  }
  if (cahaya < 20) {
  status += "Cahaya rendah | ";
  } else {
    status += "Cahaya tinggi | ";
  }
  if (tanah < 30) {
  status += "Tanah kering | ";
  } else {
    status += "Tanah lembap | ";
  }

  // Kirim ke Blynk (opsional tapi disarankan)
  Blynk.virtualWrite(V4, status);

  // Serial Monitor
  Serial.println("===== STATUS GREENHOUSE =====");
  Serial.print("Suhu: "); Serial.println(suhu);
  Serial.print("Kelembaban: "); Serial.println(hum);
  Serial.print("Cahaya: "); Serial.println(cahaya);
  Serial.print("Tanah: "); Serial.println(tanah);
  Serial.println("Kesimpulan: " + status);
  Serial.println("============================");
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, sendData);
}

void loop() {
  Blynk.run();
  timer.run();
}