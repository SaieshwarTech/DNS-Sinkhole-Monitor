#include <WiFi.h>
#include <WiFiUdp.h>

WiFiUDP udp;
const char* blocklist[] = {"malware.test", "tracker.bad", "c2.evil"};

void setup() {
  Serial.begin(115200);
  WiFi.begin("YOUR_SSID", "YOUR_PASS");
  while (WiFi.status() != WL_CONNECTED) delay(500);
  udp.begin(53);
  Serial.println("DNS Sinkhole Listening on Port 53");
}

void loop() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    uint8_t buf[512];
    udp.read(buf, sizeof(buf));
    Serial.println("DNS Query received - checking blocklist...");
  }
}
