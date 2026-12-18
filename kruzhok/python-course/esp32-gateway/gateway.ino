/* Шлюз UART -> MQTT для вучэбнага стэнда нізкага напружання.
   ESP32 класічны: Serial2 RX=GPIO16, TX=GPIO17 (правер сваю плату,
   на ESP32-S3/C3 піны іншыя). G474 TX -> ESP32 RX, землі агульныя, узроўні 3.3 В.
   Каманды назад у МК шлюз НЕ перадае: толькі тэлеметрыя і статус. */
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"
WiFiClient net; PubSubClient mqtt(net);
unsigned long lastTry = 0;
void ensureConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    return; /* не блакуемся ў цыкле, loop() працягне работу */
  }
  if (!mqtt.connected() && millis() - lastTry > 3000) {
    lastTry = millis();
    /* LWT: брокер сам апублікуе offline, калі шлюз знікне */
    mqtt.connect("esp32-stand-1", MQTT_USER, MQTT_PASSWORD,
                 MQTT_TOPIC_STATUS, 1, true, "offline");
    if (mqtt.connected()) mqtt.publish(MQTT_TOPIC_STATUS, "online", true);
  }
}
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(512); /* PubSubClient па змаўчанні 256 байт на пакет */
}
void loop() {
  ensureConnected(); mqtt.loop();
  if (Serial2.available()) {
    String line = Serial2.readStringUntil('\n'); line.trim();
    if (line.length() && mqtt.connected())
      mqtt.publish(MQTT_TOPIC_CURRENT, line.c_str(), false); /* тэлеметрыя QoS0 */
  }
}
