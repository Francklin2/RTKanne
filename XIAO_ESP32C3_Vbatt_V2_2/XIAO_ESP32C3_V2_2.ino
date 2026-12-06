#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define DEBUG_SERIAL 0   // 1 pour réactiver les messages série

// Nordic UART Service
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// UART GNSS
#define RX_PIN D7
#define TX_PIN D6

// Buffer RTCM
#define RTCM_BUFFER_SIZE 1536
uint8_t rtcmBuffer[RTCM_BUFFER_SIZE];
int rtcmBufferHead = 0;
int rtcmBufferTail = 0;
unsigned long lastRtcmWrite = 0;

const unsigned long RTCM_WRITE_INTERVAL = 1;
const int RTCM_BYTES_PER_WRITE = 80;

// BLE et reconnexion
BLECharacteristic *pCharacteristicTX;
BLE2902 *pTxCCCD = nullptr;
BLEServer *pServer;
bool deviceConnected = false;
bool wasConnected = false;
unsigned long disconnectionTime = 0;
const unsigned long RECONNECT_DELAY = 500;

String nmeaBuffer;

// ---------- Batterie ----------
BLECharacteristic *pBatteryLevel = nullptr;
BLE2902 *pBatteryCCCD = nullptr;

const uint8_t BATTERY_ADC_PIN = A2;            // GPIO4

// Pont 100k / 100k : (R1 + R2) / R2
const float BATTERY_DIVIDER_RATIO = 2.0f;

// Ajuster après comparaison avec le multimètre
const float BATTERY_CALIBRATION = 1.000f;

// Échelle d'affichage initiale, à caractériser
const float BATTERY_EMPTY_V = 3.30f;
const float BATTERY_FULL_V  = 4.20f;

const uint8_t BATTERY_SAMPLE_COUNT = 16;
const unsigned long BATTERY_SAMPLE_INTERVAL = 20;
const unsigned long BATTERY_NOTIFY_INTERVAL = 10000;

float batteryVoltage = 0.0f;
uint8_t batteryPercent = 0;

uint32_t batteryAdcSum = 0;
uint8_t batterySampleCount = 0;
unsigned long lastBatterySample = 0;
unsigned long lastBatteryNotify = 0;

uint8_t batteryVoltageToPercent(float voltage) {
  if (voltage <= BATTERY_EMPTY_V) return 0;
  if (voltage >= BATTERY_FULL_V) return 100;

  float percent = 100.0f * (voltage - BATTERY_EMPTY_V)
                  / (BATTERY_FULL_V - BATTERY_EMPTY_V);
  return (uint8_t)(percent + 0.5f);
}

float adcMillivoltsToBatteryVolts(float adcMillivolts) {
  return adcMillivolts * BATTERY_DIVIDER_RATIO
         * BATTERY_CALIBRATION / 1000.0f;
}

void updateBatteryLevel(uint8_t percent) {
  if (pBatteryLevel == nullptr) return;
  if (percent > 100) percent = 100;

  batteryPercent = percent;
  pBatteryLevel->setValue(&batteryPercent, 1);

  if (deviceConnected &&
      pBatteryCCCD != nullptr &&
      pBatteryCCCD->getNotifications()) {
    pBatteryLevel->notify();
  }
}

// Mesure non bloquante : 1 échantillon toutes les 20 ms, moyenne sur 16
void serviceBatteryMeasurement() {
  unsigned long now = millis();
  if ((now - lastBatterySample) < BATTERY_SAMPLE_INTERVAL) return;
  lastBatterySample = now;

  batteryAdcSum += analogReadMilliVolts(BATTERY_ADC_PIN);
  batterySampleCount++;

  if (batterySampleCount >= BATTERY_SAMPLE_COUNT) {
    float adcMv = (float)batteryAdcSum / BATTERY_SAMPLE_COUNT;
    batteryVoltage = adcMillivoltsToBatteryVolts(adcMv);
    batteryPercent = batteryVoltageToPercent(batteryVoltage);

    if (pBatteryLevel != nullptr) {
      pBatteryLevel->setValue(&batteryPercent, 1);
    }

    batteryAdcSum = 0;
    batterySampleCount = 0;
  }
}

// ---------- Buffer RTCM ----------
void addToRtcmBuffer(const uint8_t* data, size_t len) {
  for (size_t i = 0; i < len; i++) {
    int nextHead = (rtcmBufferHead + 1) % RTCM_BUFFER_SIZE;
    if (nextHead != rtcmBufferTail) {
      rtcmBuffer[rtcmBufferHead] = data[i];
      rtcmBufferHead = nextHead;
    } else {
      rtcmBufferTail = (rtcmBufferTail + 1) % RTCM_BUFFER_SIZE;
      rtcmBuffer[rtcmBufferHead] = data[i];
      rtcmBufferHead = nextHead;
    }
  }
}

int readFromRtcmBuffer(uint8_t* data, int maxLen) {
  int count = 0;
  while (rtcmBufferTail != rtcmBufferHead && count < maxLen) {
    data[count++] = rtcmBuffer[rtcmBufferTail];
    rtcmBufferTail = (rtcmBufferTail + 1) % RTCM_BUFFER_SIZE;
  }
  return count;
}

int getBufferLevel() {
  return (rtcmBufferHead - rtcmBufferTail + RTCM_BUFFER_SIZE)
         % RTCM_BUFFER_SIZE;
}

// ---------- Callbacks BLE ----------
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
    wasConnected = true;
    nmeaBuffer = "";
    rtcmBufferHead = 0;
    rtcmBufferTail = 0;
  }

  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    disconnectionTime = millis();
    nmeaBuffer = "";
    rtcmBufferHead = 0;
    rtcmBufferTail = 0;
  }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String rxValue = pCharacteristic->getValue();
    if (rxValue.length() > 0) {
      addToRtcmBuffer((const uint8_t*)rxValue.c_str(), rxValue.length());
    }
  }
};

void setup() {
#if DEBUG_SERIAL
  Serial.begin(115200);
#endif
  Serial1.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);

  // ADC batterie
  pinMode(BATTERY_ADC_PIN, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(BATTERY_ADC_PIN, ADC_11db);

  // Première mesure avant le démarrage du BLE
  uint32_t initialSum = 0;
  for (uint8_t i = 0; i < BATTERY_SAMPLE_COUNT; i++) {
    initialSum += analogReadMilliVolts(BATTERY_ADC_PIN);
    delay(2);
  }
  batteryVoltage = adcMillivoltsToBatteryVolts(
      (float)initialSum / BATTERY_SAMPLE_COUNT);
  batteryPercent = batteryVoltageToPercent(batteryVoltage);

  BLEDevice::init("Blue_RTK_01");
  BLEDevice::setMTU(512);

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Service UART BLE
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristicTX = pService->createCharacteristic(
      CHARACTERISTIC_UUID_TX,
      BLECharacteristic::PROPERTY_NOTIFY);
  pTxCCCD = new BLE2902();
  pCharacteristicTX->addDescriptor(pTxCCCD);

  BLECharacteristic *pCharacteristicRX = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX,
      BLECharacteristic::PROPERTY_WRITE);
  pCharacteristicRX->setCallbacks(new MyCallbacks());

  pService->start();

  // Battery Service 0x180F / Battery Level 0x2A19
  BLEService *pBatteryService =
      pServer->createService(BLEUUID((uint16_t)0x180F));

  pBatteryLevel = pBatteryService->createCharacteristic(
      BLEUUID((uint16_t)0x2A19),
      BLECharacteristic::PROPERTY_READ |
      BLECharacteristic::PROPERTY_NOTIFY);

  pBatteryCCCD = new BLE2902();
  pBatteryLevel->addDescriptor(pBatteryCCCD);
  pBatteryLevel->setValue(&batteryPercent, 1);
  pBatteryService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
}

void loop() {
  // Reconnexion BLE
  if (!deviceConnected && wasConnected) {
    if ((millis() - disconnectionTime) >= RECONNECT_DELAY) {
      wasConnected = false;
      BLEDevice::startAdvertising();
    }
  }

  // RTCM vers GNSS
  if ((millis() - lastRtcmWrite) >= RTCM_WRITE_INTERVAL) {
    int bufferLevel = getBufferLevel();
    if (bufferLevel > 0) {
      uint8_t rtcmData[120];
      int bytesToRead = min(bufferLevel, RTCM_BYTES_PER_WRITE);
      int bytesRead = readFromRtcmBuffer(rtcmData, bytesToRead);
      if (bytesRead > 0) {
        Serial1.write(rtcmData, bytesRead);
        Serial1.flush();
      }
    }
    lastRtcmWrite = millis();
  }

  // NMEA du GNSS vers BLE, uniquement si le client est abonné à TX
  while (Serial1.available()) {
    char c = Serial1.read();
    if (c == '\n') {
      if (deviceConnected &&
          pTxCCCD != nullptr &&
          pTxCCCD->getNotifications() &&
          nmeaBuffer.length() > 0) {
        String trameAEnvoyer = nmeaBuffer + "\r\n";
        pCharacteristicTX->setValue(trameAEnvoyer.c_str());
        pCharacteristicTX->notify();
      }
      nmeaBuffer = "";
    }
    else if (c != '\r') {
      nmeaBuffer += c;
    }
  }

  // Mesure batterie en continu
  serviceBatteryMeasurement();

  // Notification BLE toutes les 10 s
  if (deviceConnected &&
      (millis() - lastBatteryNotify >= BATTERY_NOTIFY_INTERVAL)) {
    lastBatteryNotify = millis();
    updateBatteryLevel(batteryPercent);

#if DEBUG_SERIAL
    Serial.print("Batterie : ");
    Serial.print(batteryVoltage, 3);
    Serial.print(" V ; niveau estime : ");
    Serial.print(batteryPercent);
    Serial.println(" %");
#endif
  }

  delay(1);
}
