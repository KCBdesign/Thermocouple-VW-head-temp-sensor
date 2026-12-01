// B32_TCoupleDisplay_Cardputer.ino
#include <M5Cardputer.h>
#include <esp_now.h>
#include <esp_arduino_version.h>
#include <WiFi.h>

const int wNumTCouples = 8;

typedef struct stMessageStructure {
  double adTCoupleDegF[wNumTCouples];
} stMessageStructure;

stMessageStructure stIncomingReadings;
stMessageStructure stPeakReadings;

const char* aszLabels[8] = {
  "Cyl 1", "Cyl 2", "Cyl 3", "Cyl 4",
  "Oil In", "Oil Out", "Heater", "Air"
};

unsigned long ulLastPacketMsec = 0;
const unsigned long ulTimeoutMsec = 5000;
volatile bool bNewDataArrived = false;
bool bDataValid = false;
bool bShowPeaks = false;

void DrawDisplay() {
  M5Cardputer.Display.startWrite();
  M5Cardputer.Display.fillScreen(TFT_BLACK);

  for (int i = 0; i < 8; i++) {
    int col = i / 4;      // 0 = Left (Cyl 1-4), 1 = Right (Oil/Heater/Air)
    int row = i % 4;      // 0..3
    int x = col * 120;
    int y = row * 33 + 2;

    double val = bShowPeaks ? stPeakReadings.adTCoupleDegF[i]
                            : stIncomingReadings.adTCoupleDegF[i];

    uint16_t bg = TFT_BLACK;
    uint16_t fg = TFT_GREEN;

    if (!bDataValid || val >= 10000.0) {
      bg = TFT_DARKGREY;
      fg = TFT_YELLOW;
    } else if (col == 0 && val >= 375.0) { // High CHT warning (>375F)
      bg = TFT_RED;
      fg = TFT_WHITE;
    } else if (col == 0 && val < 150.0) {  // Warming up (<150F)
      fg = TFT_CYAN;
    }

    M5Cardputer.Display.fillRect(x + 2, y, 116, 30, bg);
    M5Cardputer.Display.setTextColor(TFT_LIGHTGREY, bg);
    M5Cardputer.Display.setTextSize(1);
    M5Cardputer.Display.setCursor(x + 6, y + 3);
    M5Cardputer.Display.print(aszLabels[i]);
    if (bShowPeaks) M5Cardputer.Display.print(" PK");

    M5Cardputer.Display.setTextColor(fg, bg);
    M5Cardputer.Display.setTextSize(2);
    M5Cardputer.Display.setCursor(x + 6, y + 13);

    if (!bDataValid) {
      M5Cardputer.Display.print("WAIT...");
    } else if ((int)val == 10000) {
      M5Cardputer.Display.print("OPEN");
    } else if ((int)val == 10001) {
      M5Cardputer.Display.print("GND FLT");
    } else if ((int)val >= 10002) {
      M5Cardputer.Display.print("FAULT");
    } else {
      M5Cardputer.Display.printf("%4.0fF", val);
    }
  }
  M5Cardputer.Display.endWrite();
}

#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *pucIncomingData, int wNumBytes) {
#else
void OnDataRecv(const uint8_t *mac, const uint8_t *pucIncomingData, int wNumBytes) {
#endif
  if (wNumBytes == sizeof(stIncomingReadings)) {
    memcpy(&stIncomingReadings, pucIncomingData, sizeof(stIncomingReadings));
    ulLastPacketMsec = millis();
    bDataValid = true;
    bNewDataArrived = true;

    for (int i = 0; i < wNumTCouples; i++) {
      if (stIncomingReadings.adTCoupleDegF[i] < 10000.0 &&
          stIncomingReadings.adTCoupleDegF[i] > stPeakReadings.adTCoupleDegF[i]) {
        stPeakReadings.adTCoupleDegF[i] = stIncomingReadings.adTCoupleDegF[i];
      }
    }
  }
}

void setup() {
  auto cfg = M5.config();
  M5Cardputer.begin(cfg);
  M5Cardputer.Display.setRotation(1);
  M5Cardputer.Display.setBrightness(200);

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  String macStr = WiFi.macAddress();
  Serial.println("Cardputer MAC: " + macStr);
  M5Cardputer.Display.fillScreen(TFT_BLACK);
  M5Cardputer.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
  M5Cardputer.Display.setTextSize(2);
  M5Cardputer.Display.setCursor(10, 25);
  M5Cardputer.Display.println("Cardputer MAC:");
  M5Cardputer.Display.setTextColor(TFT_GREEN, TFT_BLACK);
  M5Cardputer.Display.println(macStr);
  delay(5000);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
  DrawDisplay();
}

void loop() {
  M5Cardputer.update();

  if (bNewDataArrived) {
    bNewDataArrived = false;
    DrawDisplay();
  }

  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    if (M5Cardputer.Keyboard.isKeyPressed('p')) {
      bShowPeaks = !bShowPeaks;
      DrawDisplay();
    } else if (M5Cardputer.Keyboard.isKeyPressed('r')) {
      memset(&stPeakReadings, 0, sizeof(stPeakReadings));
      DrawDisplay();
    }
  }

  if (bDataValid && (millis() - ulLastPacketMsec > ulTimeoutMsec)) {
    bDataValid = false;
    DrawDisplay();
  }
}
