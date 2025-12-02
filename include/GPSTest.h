#pragma once
#include "AvionicsTest.h"
#include <TinyGPS++.h>
#include <HardwareSerial.h>

class GPSTest : public AvionicsTest {
    private:
        TinyGPSPlus gps;
        HardwareSerial& gpsSerial; 
    public:
        explicit GPSTest(HardwareSerial& serial = Serial1);
    
        void initialize() override;
        bool runTest() override;
        void cleanup() override;
              
};

//Connect GPS TX to RX1 (pin 0) and GPS RX to TX1 (pin 1) (Serial1)