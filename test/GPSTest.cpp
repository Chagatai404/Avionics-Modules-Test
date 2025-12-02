#include "GPSTest.h"

GPSTest::GPSTest(HardwareSerial& serial) 
    : AvionicsTest("Neo 7M GPS"), 
      gpsSerial(serial) {}

void GPSTest::initialize() {
    const long baudRates[] = {9600, 57600, 38400, 115200}; // baud rate detection
    for (auto rate : baudRates) {
        gpsSerial.begin(rate);
        delay(100);
        if (gpsSerial.available()) {
            Serial.print("GPS detected at ");
            Serial.print(rate);
            Serial.println(" baud");
            Serial.println("GPS module initialized successfully");
            return;
        }
    }
    errorMessage = "Could not detect GPS baud rate";
}

bool GPSTest::runTest() {
    Serial.println("Testing GPS module via Hardware Serial...");
    unsigned long start = millis();
    
    while (millis() - start < 10000) {  // 10-second timeout
        while (gpsSerial.available() > 0) {
            if (gps.encode(gpsSerial.read())) {
                if (gps.location.isValid()) {
                    Serial.print("Latitude: ");
                    Serial.println(gps.location.lat(), 6);
                    Serial.print("Longitude: ");
                    Serial.println(gps.location.lng(), 6);
                    Serial.print("Satellites: ");
                    Serial.println(gps.satellites.value());
                    testResult = true;
                    return true;
                }
            }
        }
    }
    
    errorMessage = "No GPS fix acquired within 10 seconds";
    return false;
}

void GPSTest::cleanup() {
    gpsSerial.end();
    Serial.println("GPSTest cleaned up.");
}