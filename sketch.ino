#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHTesp.h>

// ESP32 pin configuration
#define DHT_PIN 15
#define PIR_PIN 27
#define LDR_PIN 34
#define RELAY_PIN 26
#define LED_PIN 25
#define BUZZER_PIN 18

// Wokwi WiFi
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ThingSpeak credentials
const char* WRITE_API_KEY = "8P3UAI4HF68BSPTL";

DHTesp dht;

unsigned long lastUpload = 0;
const unsigned long uploadInterval = 20000;

void setup() {
  Serial.begin(115200);

  // Initialize DHT22
  dht.setup(DHT_PIN, DHTesp::DHT22);

  // Initialize pins
  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Smart Home Automation Started");

  // Connect WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  // Read sensors
  float temperature = dht.getTemperature();
  float humidity = dht.getHumidity();

  int motion = digitalRead(PIR_PIN);
  int light = analogRead(LDR_PIN);

  // Automatic light control
  if (light < 2000) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  // Automatic fan / relay control
  if (!isnan(temperature) && temperature > 30) {
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    digitalWrite(RELAY_PIN, LOW);
  }

  // Motion alert
  digitalWrite(BUZZER_PIN, motion ? HIGH : LOW);

  int relayStatus = digitalRead(RELAY_PIN);

  // Display readings
  Serial.println("--------------------------");

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Light Intensity: ");
  Serial.println(light);

  Serial.print("Motion: ");
  Serial.println(motion);

  Serial.print("Relay Status: ");
  Serial.println(relayStatus);

  // Upload to ThingSpeak every 20 seconds
  if (millis() - lastUpload >= uploadInterval) {

    lastUpload = millis();

    if (WiFi.status() == WL_CONNECTED &&
        !isnan(temperature) && !isnan(humidity)) {

      WiFiClientSecure client;
      client.setInsecure();

      HTTPClient http;

      String url =
        "https://api.thingspeak.com/update?api_key=";

      url += WRITE_API_KEY;
      url += "&field1=" + String(temperature, 2);
      url += "&field2=" + String(humidity, 2);
      url += "&field3=" + String(light);
      url += "&field4=" + String(motion);
      url += "&field5=" + String(relayStatus);

      Serial.println("Uploading to ThingSpeak...");

      if (http.begin(client, url)) {

        int response = http.GET();

        Serial.print("ThingSpeak response: ");
        Serial.println(response);

        if (response == 200) {
          Serial.print("Entry ID: ");
          Serial.println(http.getString());
        } else if (response < 0) {
          Serial.println(http.errorToString(response));
        }

        http.end();

      } else {
        Serial.println("HTTPS connection failed");
      }

    } else {
      Serial.println("WiFi disconnected or invalid sensor data");
    }
  }

  delay(2000);
}