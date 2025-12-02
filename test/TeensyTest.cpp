#include "TeensyTest.h"

TeensyTest::TeensyTest() 
    : AvionicsTest("Teensy 4.1 Microcontroller") {}

void TeensyTest::initialize() {
    pinMode(testPin, OUTPUT);
    Serial.begin(115200);
    while (!Serial); // Wait for serial connection
}

bool TeensyTest::runTest() {
    Serial.println("Testing Teensy 4.1 basic functionality...");
    bool success = true;

    // Test digital I/O
    for (int i = 0; i < 5; i++) {
        digitalWrite(testPin, HIGH);
        delay(200);
        digitalWrite(testPin, LOW);
        delay(200);
    }
    
    // Test serial communication
    if (Serial) {
        Serial.println("Serial communication OK");
    } else {
        Serial.println("Serial communication failed");
        success = false;
    }

    // Test timing functions
    auto start = millis();
    delay(100);
    auto duration = millis() - start;
    
    if (duration >= 95 && duration <= 105) {
        Serial.println("Timing functions OK");
    } else {
        Serial.println("Timing functions inaccurate");
        success = false;
    }
    
    testResult = success;
    return success;
}

void TeensyTest::cleanup() {
    digitalWrite(testPin, LOW);
    Serial.println("TeensyTest cleaned up.");
}