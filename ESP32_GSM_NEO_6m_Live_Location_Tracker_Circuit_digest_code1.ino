/*
 * ESP32 Real-Time GPS Tracker (GeoLinker Cloud)
 * ---------------------------------------------
 * Custom firmware implementation using the CircuitDigest GeoLinker library.
 * Includes modular status handling and onboard LED feedback for outdoor field tests.
 *
 * Hardware: ESP32 DevKit + NEO-6M GPS Module (UART1: RX=16, TX=17)
 * Author: Srijan Das
 */

#include <GeoLinker.h>

// ---------------- Configuration ----------------
namespace Config {
  // Wi-Fi Credentials
  constexpr char WIFI_SSID[]     = "YOUR_WIFI_SSID";
  constexpr char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";

  // GeoLinker Cloud Settings
  constexpr char API_KEY[]       = "YOUR_GEOLINKER_API_KEY";
  constexpr char DEVICE_ID[]     = "ESP-32_Tracker";

  // Hardware Pins & Baud Rate
  constexpr uint8_t  GPS_RX_PIN  = 16;
  constexpr uint8_t  GPS_TX_PIN  = 17;
  constexpr uint8_t  STATUS_LED  = 2;     // ESP32 built-in LED
  constexpr uint32_t GPS_BAUD    = 9600;

  // Tracking & Timezone (IST: UTC+5:30)
  constexpr uint16_t UPDATE_INTERVAL_SEC  = 2;
  constexpr uint8_t  OFFLINE_BUFFER_LIMIT = 20;
  constexpr int8_t   TZ_OFFSET_HOURS      = 5;
  constexpr int8_t   TZ_OFFSET_MINUTES    = 30;
}

HardwareSerial gpsSerial(1);
GeoLinker geo;

// ---------------- Helper Functions ----------------

void blinkLED(uint8_t times, uint16_t durationMs = 80) {
  for (uint8_t i = 0; i < times; i++) {
    digitalWrite(Config::STATUS_LED, HIGH);
    delay(durationMs);
    digitalWrite(Config::STATUS_LED, LOW);
    if (i < times - 1) delay(durationMs);
  }
}

void initGeoLinker() {
  geo.begin(gpsSerial);
  geo.setApiKey(Config::API_KEY);
  geo.setDeviceID(Config::DEVICE_ID);
  geo.setUpdateInterval_seconds(Config::UPDATE_INTERVAL_SEC);
  geo.setDebugLevel(DEBUG_BASIC);

  // Enable offline buffering & auto-reconnect for unstable outdoor networks
  geo.enableOfflineStorage(true);
  geo.setOfflineBufferLimit(Config::OFFLINE_BUFFER_LIMIT);
  geo.enableAutoReconnect(true);
  geo.setTimeOffset(Config::TZ_OFFSET_HOURS, Config::TZ_OFFSET_MINUTES);

  // Network setup
  geo.setNetworkMode(GEOLINKER_WIFI);
  geo.setWiFiCredentials(Config::WIFI_SSID, Config::WIFI_PASSWORD);
}

void handleTrackerStatus(uint8_t status) {
  if (status == 0) return;

  Serial.print("[Tracker] ");
  switch (status) {
    case STATUS_SENT:
      Serial.println("Location synced to cloud.");
      blinkLED(1, 60);  // Single quick blink = OK
      break;

    case STATUS_NETWORK_ERROR:
      Serial.println("Network offline - waypoint cached in buffer.");
      blinkLED(2, 100); // Double blink = Offline/Buffered
      break;

    case STATUS_GPS_ERROR:
      Serial.println("GPS module not responding. Check RX/TX wiring.");
      blinkLED(3, 150); // Triple blink = Hardware/GPS issue
      break;

    case STATUS_PARSE_ERROR:
      Serial.println("Invalid NMEA packet received (waiting for clear sky fix).");
      break;

    case STATUS_BAD_REQUEST_ERROR:
      Serial.println("API rejected payload. Verify API Key / Device ID.");
      break;

    case STATUS_INTERNAL_SERVER_ERROR:
      Serial.println("Cloud server error. Will retry automatically.");
      break;

    default:
      Serial.printf("Unhandled status code: %u\n", status);
      break;
  }
}

// ---------------- Main Lifecycle ----------------

void setup() {
  Serial.begin(115200);
  pinMode(Config::STATUS_LED, OUTPUT);
  digitalWrite(Config::STATUS_LED, LOW);
  delay(800);

  Serial.println("\n--- ESP32 GeoLinker Tracker Booting ---");
  gpsSerial.begin(Config::GPS_BAUD, SERIAL_8N1, Config::GPS_RX_PIN, Config::GPS_TX_PIN);

  initGeoLinker();

  Serial.printf("Connecting to Wi-Fi: %s...\n", Config::WIFI_SSID);
  if (geo.connectToWiFi()) {
    Serial.println("Wi-Fi connected.");
    blinkLED(2, 60);
  } else {
    Serial.println("Wi-Fi failed. Running in offline buffer mode.");
    blinkLED(4, 100);
  }

  Serial.println("Tracker ready. Listening for GPS lock...\n");
}

void loop() {
  uint8_t status = geo.loop();
  handleTrackerStatus(status);
  delay(100);
}
