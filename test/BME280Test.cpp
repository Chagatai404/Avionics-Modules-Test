#include "BME280Test.h"

BME280Test::BME280Test() 
    : AvionicsTest("BME280 Environmental Sensor") {}

void BME280Test::initialize() {
    if (!bme.begin(0x76)) { 
        Serial.println("Could not find BME280 sensor at address 0x76, trying 0x77...");
        if (!bme.begin(0x77)) { // Try 0x77 if 0x76 fails 
            errorMessage = "Could not find BME280 sensor";
            return;    
        }
    }
    Serial.println("BME280 sensor initialized successfully.");
}

bool BME280Test::runTest() {
    Serial.println("Testing BME280 sensor...");
    
    float temp = bme.readTemperature();
    float pressure = bme.readPressure() / 100.0F;
    float humidity = bme.readHumidity();
    
    Serial.print("Temp: "); Serial.print(temp); Serial.println(" °C");
    Serial.print("Pressure: "); Serial.print(pressure); Serial.println(" hPa");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
    
    if (isnan(temp) || isnan(pressure) || isnan(humidity)) {
        errorMessage = "Invalid sensor readings";
        return false;
    }
    
    testResult = true;
    return true;
}

void BME280Test::cleanup() {
    // No special cleanup needed
    Serial.println("BME280Test cleaned up.");
}