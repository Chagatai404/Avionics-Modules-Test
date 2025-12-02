#pragma once
#include "AvionicsTest.h"
#include <MPU9250_asukiaaa.h> 
#include <Adafruit_BMP085.h>   
#include <Wire.h>

class IMUTest : public AvionicsTest {
private:
    MPU9250_asukiaaa mpu;
    Adafruit_BMP085 bmp;
    
public:
    IMUTest();

    float accelOffsetX, accelOffsetY, accelOffsetZ;
    float gyroOffsetX, gyroOffsetY, gyroOffsetZ;
    float magOffsetX, magOffsetY, magOffsetZ;

    void calibrateIMU();
    void initialize() override;
    bool runTest() override;
    void cleanup() override;
};