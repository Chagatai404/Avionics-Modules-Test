#pragma once
#include "AvionicsTest.h"
#include <Adafruit_BME280.h>

class BME280Test : public AvionicsTest {
private:
    Adafruit_BME280 bme;
    
public:
    BME280Test();
    void initialize() override;
    bool runTest() override;
    void cleanup() override;
};