
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

// =============================================
// BLUETOOTH SIGNAL SCANNER
// Created by DIY Elektronics
// ESP32 + 2.8 inch ILI9341 TFT
// =============================================

TFT_eSPI tft = TFT_eSPI();

BLEScan* pBLEScan;

#define SCREEN_W 320
#define SCREEN_H 240

#define SCAN_TIME 4
#define SCAN_INTERVAL 5000
#define MAX_DISPLAY_DEVICES 5

unsigned long lastScan = 0;

struct BluetoothDevice {
    String name;
    String address;
    int rssi;
};

BluetoothDevice devices[50];

int deviceCount = 0;
int strongestDevice = -1;
int strongestRSSI = -100;

// Colors
#define BG_COLOR TFT_BLACK
#define HEADER_COLOR TFT_CYAN
#define TEXT_COLOR TFT_WHITE
#define GREEN_COLOR TFT_GREEN
#define YELLOW_COLOR TFT_YELLOW
#define RED_COLOR TFT_RED

// =============================================
// SIGNAL COLOR
// =============================================

uint16_t signalColor(int rssi) {
    if (rssi >= -55) return GREEN_COLOR;
    if (rssi >= -70) return YELLOW_COLOR;
    return RED_COLOR;
}

// =============================================
// BLE SCAN CALLBACK
// =============================================

class ScannerCallbacks : public BLEAdvertisedDeviceCallbacks {

    void onResult(BLEAdvertisedDevice advertisedDevice) {

        String address = String(advertisedDevice.getAddress().toString().c_str());

        String name = "";

        if (advertisedDevice.haveName()) {
            name = String(advertisedDevice.getName().c_str());
        }

        if (name.length() == 0) {
            name = "Unknown Device";
        }

        int rssi = advertisedDevice.getRSSI();

        // Check whether this device is already listed
        for (int i = 0; i < deviceCount; i++) {

            if (devices[i].address == address) {

                devices[i].rssi = rssi;

                if (name != "Unknown Device") {
                    devices[i].name = name;
                }

                return;
            }
        }

        // Add new device
        if (deviceCount < 50) {

            devices[deviceCount].name = name;
            devices[deviceCount].address = address;
            devices[deviceCount].rssi = rssi;

            deviceCount++;
        }
    }
};

// =============================================
// DRAW HEADER
// =============================================

void drawHeader() {

    tft.fillScreen(BG_COLOR);

    tft.fillRect(0, 0, SCREEN_W, 35, 0x001F);

    tft.setTextColor(TFT_WHITE, 0x001F);
    tft.drawCentreString("BLUETOOTH SIGNAL SCANNER", 160, 10, 2);

    tft.drawFastHLine(0, 36, SCREEN_W, TFT_CYAN);

    tft.setTextColor(TFT_CYAN, BG_COLOR);
    tft.drawString("DIY ELEKTRONICS", 8, 43, 2);
}

// =============================================
// DRAW SIGNAL BARS
// =============================================

void drawSignalBar(int x, int y, int rssi) {

    int bars = 1;

    if (rssi >= -50) bars = 5;
    else if (rssi >= -60) bars = 4;
    else if (rssi >= -70) bars = 3;
    else if (rssi >= -80) bars = 2;

    uint16_t color = signalColor(rssi);

    for (int i = 0; i < 5; i++) {

        int height = 4 + (i * 4);

        if (i < bars) {
            tft.fillRect(
                x + (i * 7),
                y + 20 - height,
                5,
                height,
                color
            );
        } else {
            tft.drawRect(
                x + (i * 7),
                y + 20 - height,
                5,
                height,
                TFT_DARKGREY
            );
        }
    }
}

// =============================================
// DRAW DEVICE LIST
// =============================================

void drawDevices() {

    tft.fillRect(0, 65, SCREEN_W, 160, BG_COLOR);

    tft.setTextColor(TFT_CYAN, BG_COLOR);

    tft.drawString("DEVICE NAME", 8, 67, 1);
    tft.drawString("RSSI", 205, 67, 1);
    tft.drawString("SIGNAL", 265, 67, 1);

    tft.drawFastHLine(5, 81, 310, TFT_DARKGREY);

    if (deviceCount == 0) {

        tft.setTextColor(TFT_YELLOW, BG_COLOR);
        tft.drawCentreString("No BLE devices found", 160, 130, 2);

        return;
    }

    int displayCount = min(deviceCount, MAX_DISPLAY_DEVICES);

    for (int i = 0; i < displayCount; i++) {

        int y = 88 + (i * 26);

        String name = devices[i].name;

        if (name.length() > 22) {
            name = name.substring(0, 21) + "~";
        }

        int rssi = devices[i].rssi;

        uint16_t color = signalColor(rssi);

        if (i == strongestDevice) {
            tft.fillRoundRect(3, y - 2, 314, 23, 3, 0x2104);
            tft.drawRoundRect(3, y - 2, 314, 23, 3, TFT_GREEN);
        }

        tft.setTextColor(color, BG_COLOR);
        tft.drawString(name, 8, y + 3, 1);

        tft.drawNumber(rssi, 205, y + 3, 1);

        drawSignalBar(265, y, rssi);
    }
}

// =============================================
// DRAW STATUS
// =============================================

void drawStatus() {

    tft.fillRect(0, 57, SCREEN_W, 8, BG_COLOR);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawString("Devices:", 8, 57, 1);

    tft.setTextColor(TFT_GREEN, BG_COLOR);
    tft.drawNumber(deviceCount, 65, 57, 1);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawString("Strongest:", 165, 57, 1);

    if (strongestDevice >= 0) {

        tft.setTextColor(signalColor(strongestRSSI), BG_COLOR);
        tft.drawNumber(strongestRSSI, 230, 57, 1);

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawString("--", 230, 57, 1);
    }
}

// =============================================
// DRAW FOOTER
// =============================================

void drawFooter() {

    tft.drawFastHLine(0, 228, SCREEN_W, TFT_DARKGREY);

    tft.setTextColor(TFT_CYAN, BG_COLOR);
    tft.drawString("BLE AUTO SCAN", 8, 231, 1);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawRightString("ESP32 BLE", 312, 231, 1);
}

// =============================================
// SCAN BLUETOOTH
// =============================================

void scanBluetooth() {

    tft.fillScreen(BG_COLOR);

    drawHeader();

    tft.setTextColor(TFT_YELLOW, BG_COLOR);
    tft.drawCentreString("SCANNING BLUETOOTH...", 160, 115, 2);

    Serial.println("Starting BLE scan...");

    deviceCount = 0;
    strongestDevice = -1;
    strongestRSSI = -100;

    BLEScanResults results = pBLEScan->start(SCAN_TIME, false);

    {
    int found = results.getCount();

        for (int i = 0; i < found; i++) {

            BLEAdvertisedDevice device = results.getDevice(i);

            String address = String(device.getAddress().toString().c_str());

            bool exists = false;

            for (int j = 0; j < deviceCount; j++) {
                if (devices[j].address == address) {
                    exists = true;
                    break;
                }
            }

            if (!exists && deviceCount < 50) {

                String name = "Unknown Device";

                if (device.haveName()) {
                    name = String(device.getName().c_str());
                }

                devices[deviceCount].name = name;
                devices[deviceCount].address = address;
                devices[deviceCount].rssi = device.getRSSI();

                deviceCount++;
            }
        }
    }

    pBLEScan->clearResults();

    for (int i = 0; i < deviceCount; i++) {

        if (devices[i].rssi > strongestRSSI) {

            strongestRSSI = devices[i].rssi;
            strongestDevice = i;
        }
    }

    drawStatus();
    drawDevices();
    drawFooter();

    Serial.print("BLE devices found: ");
    Serial.println(deviceCount);

    lastScan = millis();
}

// =============================================
// SETUP
// =============================================

void setup() {

    Serial.begin(115200);

    // TFT backlight
    ledcSetup(0, 5000, 8);
    ledcAttachPin(21, 0);
    ledcWrite(0, 255);

    // Initialize display
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(BG_COLOR);

    drawHeader();

    tft.setTextColor(TFT_YELLOW, BG_COLOR);
    tft.drawCentreString("INITIALIZING BLUETOOTH...", 160, 120, 2);

    // Initialize BLE
    BLEDevice::init("DIY-ELEKTRONICS-SCANNER");

    pBLEScan = BLEDevice::getScan();

    pBLEScan->setAdvertisedDeviceCallbacks(
        new ScannerCallbacks(),
        false
    );

    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);

    delay(1000);

    scanBluetooth();
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {

    if (millis() - lastScan >= SCAN_INTERVAL) {
        scanBluetooth();
    }

    delay(50);
}
