#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

// WiFi y MQTT
const char *SSID = "Wokwi-GUEST";
const char *PASSWORD = "";
const char *BROKER = "broker.hivemq.com";
const int PORT = 1883;

// Topics MQTT
const char *T_BASE = "gemelo/brazo/base";
const char *T_HOMBRO = "gemelo/brazo/hombro";
const char *T_CODO = "gemelo/brazo/codo";

// Pines
constexpr int POT_BASE = 34;
constexpr int POT_HOMBRO = 35;
constexpr int POT_CODO = 32;
constexpr int SERVO_BASE = 18;
constexpr int SERVO_HOMBRO = 19;
constexpr int SERVO_CODO = 21;
constexpr int LED_STATUS = 2;

WiFiClient espClient;
PubSubClient mqtt(espClient);
Servo servoBase;
Servo servoHombro;
Servo servoCodo;

bool modoShadowing = true;
bool msgVinoDeMQTT = false;

void conectarWiFi() {
  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi OK");
}

void onMensaje(char *topic, byte *payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += static_cast<char>(payload[i]);
  }
  Serial.printf("Recibido [%s]: %s\n", topic, msg.c_str());

  msgVinoDeMQTT = true;
  if (String(topic) == "gemelo/control/base") {
    servoBase.write(msg.toInt());
  }
  if (String(topic) == "gemelo/control/hombro") {
    servoHombro.write(msg.toInt());
  }
  if (String(topic) == "gemelo/control/codo") {
    servoCodo.write(msg.toInt());
  }
  msgVinoDeMQTT = false;
}

void conectarMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Conectando MQTT...");
    if (mqtt.connect("ESP32_Gemelo")) {
      mqtt.subscribe("gemelo/control/#");
      digitalWrite(LED_STATUS, HIGH);
      mqtt.publish("gemelo/status", "ONLINE");
      Serial.println(" OK");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_STATUS, OUTPUT);

  servoBase.attach(SERVO_BASE);
  servoHombro.attach(SERVO_HOMBRO);
  servoCodo.attach(SERVO_CODO);

  conectarWiFi();
  mqtt.setServer(BROKER, PORT);
  mqtt.setCallback(onMensaje);
  conectarMQTT();
}

void loop() {
  if (!mqtt.connected()) {
    conectarMQTT();
  }
  mqtt.loop();

  if (modoShadowing && !msgVinoDeMQTT) {
    const int angBase = map(analogRead(POT_BASE), 0, 4095, 0, 180);
    const int angHombro = map(analogRead(POT_HOMBRO), 0, 4095, 0, 180);
    const int angCodo = map(analogRead(POT_CODO), 0, 4095, 0, 180);

    servoBase.write(angBase);
    servoHombro.write(angHombro);
    servoCodo.write(angCodo);

    mqtt.publish(T_BASE, String(angBase).c_str());
    mqtt.publish(T_HOMBRO, String(angHombro).c_str());
    mqtt.publish(T_CODO, String(angCodo).c_str());
  }

  delay(100);
}
