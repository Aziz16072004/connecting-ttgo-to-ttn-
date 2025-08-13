
#include <lmic.h>
#include <hal/hal.h>
#include <SPI.h>
#include <axp20x.h>  // If you want to control AXP power chip (optional)

// Your keys (make sure these are correct)
static const u1_t PROGMEM APPEUI[8] = {0x31, 0x12, 0x23, 0x31, 0x12, 0x23, 0x31, 0x12 };
static const u1_t PROGMEM DEVEUI[8] = { 0xA2, 0x21, 0x07, 0xD0, 0x7E, 0xD5, 0xB3, 0x70 };
static const u1_t PROGMEM APPKEY[16] = { 0xA2, 0x2B, 0x37, 0x7A, 0x06, 0x4D, 0xBB, 0x4D, 0xFA, 0xEF, 0xDE, 0xDF, 0x93, 0x76, 0x15, 0x8B };

const lmic_pinmap lmic_pins = {
  .nss = 18,
  .rxtx = LMIC_UNUSED_PIN,
  .rst = 23,
  .dio = {26, 36, 35},
};

void os_getArtEui(u1_t* buf) { memcpy_P(buf, APPEUI, 8); }
void os_getDevEui(u1_t* buf) { memcpy_P(buf, DEVEUI, 8); }
void os_getDevKey(u1_t* buf) { memcpy_P(buf, APPKEY, 16); }

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Starting TTGO T-Beam with TTN");

  // OPTIONAL: Init AXP power chip here if you want
  // axp.begin(); // Make sure LoRa power is ON

  os_init();
  LMIC_reset();

  LMIC_startJoining();
}

void loop() {
  os_runloop_once();
}
