#define B32_TTGO_T_DISPLAY

const char szSketchName[] = "B32_TCoupleRemote.ino";
const char szFileDate[]   = "12/01/26";

#include <TFT_eSPI.h>
#include <SPI.h>
#include <B32_TCoupleLib.h>

eBoardPinColor eReceiverBoardPinColor {eBoardPinColor::eCardputer};

#if defined(B32_TTGO_T_DISPLAY)
  const uint8_t ucRotation = 3;
#endif

void setup() {
  Serial.begin(115200);

  SetupPins();
  SetupScreen(ucRotation);
  SetupESP_NOW();
  delay(500);

  Serial << endl << "setup(): Sketch: " << szSketchName << ", " << szFileDate << endl;
  WiFi.macAddress(aucMyMACAddress);
  ShowMyMAC(false);
}

void loop() {
  ReadAmbiant();
  ReadTCouples(stOutgoingReadings);
  PrintTemperatures(stOutgoingReadings);
  SendDataToDisplayBoard(stOutgoingReadings);
  UpdateTTGOScreen(stOutgoingReadings);
}
