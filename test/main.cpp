#include "AvionicsTest.h"
#include "TeensyTest.h"
#include "GPSTest.h"
#include "BME280Test.h"
#include "IMUTest.h"
#include "LoraTest.h"

void setup() {
    while (!Serial);
    
    TeensyTest teensyTest;
    GPSTest gpsTest(Serial1);
    BME280Test bmeTest;
    IMUTest imuTest;
    LoraTest loraTest;
    
    runTestSuite(&teensyTest);
    runTestSuite(&gpsTest);
    runTestSuite(&bmeTest);
    runTestSuite(&imuTest);
    runTestSuite(&loraTest);
    
    Serial.println("All tests completed!");
}

void loop() {}
