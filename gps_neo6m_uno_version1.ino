#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>   // Library Manager: "TinyGPSPlus" by Mikal Hart

const int GPS_RX_PIN = 4;  // Arduino receives here  <- GPS TX
const int GPS_TX_PIN = 3;  // Arduino sends here (left unconnected)

SoftwareSerial gpsSerial(GPS_RX_PIN, GPS_TX_PIN);
TinyGPSPlus gps;

unsigned long lastPrint = 0;

void setup() {
  Serial.begin(9600);      // to PC / phone
  gpsSerial.begin(9600);   // NEO-6M default speed
  Serial.println(F("GPS starting... go under open sky"));
}

void loop() {
  // Feed every GPS character to the decoder
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Print every 2 seconds without using delay()
  if (millis() - lastPrint >= 2000) {
    lastPrint = millis();
    printStatus();
  }
}

void printStatus() {
  if (millis() > 5000 && gps.charsProcessed() < 10) {
    Serial.println(F("No data from GPS. Check GPS TX -> D4, VCC, GND."));
    return;
  }

  // age() tells how old the last position is (ms)
  if (!gps.location.isValid() || gps.location.age() > 3000) {
    Serial.print(F("Waiting for fix... satellites: "));
    Serial.println(gps.satellites.value());
    return;
  }

  Serial.println(F("----------------------"));
  Serial.print(F("Latitude : "));
  Serial.println(gps.location.lat(), 6);
  Serial.print(F("Longitude: "));
  Serial.println(gps.location.lng(), 6);
  Serial.print(F("Altitude : "));
  Serial.print(gps.altitude.meters());
  Serial.println(F(" m"));
  Serial.print(F("Satellites: "));
  Serial.println(gps.satellites.value());

  if (gps.time.isValid()) {
    // GPS gives UTC; India is UTC + 5:30
    int mins = (gps.time.hour() * 60 + gps.time.minute() + 330) % 1440;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d",
             mins / 60, mins % 60, gps.time.second());
    Serial.print(F("IST time : "));
    Serial.println(buf);
  }

  Serial.print(F("Map: https://maps.google.com/?q="));
  Serial.print(gps.location.lat(), 6);
  Serial.print(',');
  Serial.println(gps.location.lng(), 6);
}
