#include <ESP8266WiFi.h>
#include "DHT.h"

// ----------- WiFi Credentials -----------
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ----------- ThingSpeak -----------
const char* server = "api.thingspeak.com";
String apiKey = "YOUR_THINGSPEAK_API_KEY";

// ----------- Pin Definitions ----------
#define DHTPIN D4
#define DHTTYPE DHT11
#define SOIL_PIN A0
#define RELAY_PIN D1   // optional

DHT dht(DHTPIN, DHTTYPE);
WiFiClient client;

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay OFF

  dht.begin();

  // -------- WiFi Connection --------
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void loop() {
  // -------- Read Sensors --------
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int soilValue = analogRead(SOIL_PIN);

  // Convert soil value to %
  int soilMoisture = map(soilValue, 1023, 0, 0, 100);

  Serial.println("------ Plant Data ------");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Soil Moisture: ");
  Serial.print(soilMoisture);
  Serial.println(" %");

  // -------- Auto Watering --------
  if (soilMoisture < 40) {
    digitalWrite(RELAY_PIN, LOW);   // Pump ON
    Serial.println("Watering ON");
  } else {
    digitalWrite(RELAY_PIN, HIGH);  // Pump OFF
    Serial.println("Watering OFF");
  }

  // -------- Send Data to ThingSpeak --------
  if (client.connect(server, 80)) {
    String url = "/update?api_key=" + apiKey +
                 "&field1=" + String(temperature) +
                 "&field2=" + String(humidity) +
                 "&field3=" + String(soilMoisture);

    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");

    Serial.println("Data Sent to ThingSpeak");
  }

  client.stop();
  delay(15000);  // ThingSpeak minimum delay
}
