#include "IMUTest.h"

IMUTest::IMUTest() 
    : AvionicsTest("MPU9250 + BMP180 IMU & Barometer") {}

void IMUTest::calibrateIMU() {
    const int sampleCount = 500; //adjust higher for more accuracy
    float axSum = 0, aySum = 0, azSum = 0;
    float gxSum = 0, gySum = 0, gzSum = 0;
    float mxSum = 0, mySum = 0, mzSum = 0;

    for (int i = 0; i < sampleCount; ++i) {
        mpu.accelUpdate();
        mpu.gyroUpdate();
        mpu.magUpdate();

        axSum += mpu.accelX();
        aySum += mpu.accelY();
        azSum += mpu.accelZ();

        gxSum += mpu.gyroX();
        gySum += mpu.gyroY();
        gzSum += mpu.gyroZ();

        mxSum += mpu.magX();
        mySum += mpu.magY();
        mzSum += mpu.magZ();

        delay(5);  // Give sensor time between reads
    }

    // Compute averages
    accelOffsetX = axSum / sampleCount;
    accelOffsetY = aySum / sampleCount;
    accelOffsetZ = (azSum / sampleCount) - 1.0;  // gravity on Z

    gyroOffsetX = gxSum / sampleCount;
    gyroOffsetY = gySum / sampleCount;
    gyroOffsetZ = gzSum / sampleCount;

    magOffsetX = mxSum / sampleCount;
    magOffsetY = mySum / sampleCount;
    magOffsetZ = mzSum / sampleCount;

}

void IMUTest::initialize() {

    Wire.begin(); //try 0x68 or 0x69 in .begin() if fails

    // Initialize MPU9250
    mpu.setWire(&Wire);
    mpu.beginAccel();
    mpu.beginGyro();
    mpu.beginMag();

    delay(100);
    //Initialize MPU9250
    if (mpu.accelUpdate() == 0 && mpu.gyroUpdate() == 0 && mpu.magUpdate() == 0) {
        Serial.println("Calibrating IMU, please keep the sensor level and steady...");
        calibrateIMU();  
    } else {
        errorMessage = "MPU9250 may not be responding";
        return;
    }

    // Initialize BMP180
    if (!bmp.begin(0x77)) {
        errorMessage = "Failed to initialize BMP180";
        return;
    }
    Serial.println("MPU9250 and BMP180 initialized successfully.");
}

bool IMUTest::runTest() {
    Serial.println("Testing MPU9250 + BMP180...");

    // Read MPU9250
    mpu.accelUpdate();
    mpu.gyroUpdate();
    mpu.magUpdate();

    float ax = mpu.accelX() - accelOffsetX;
    float ay = mpu.accelY() - accelOffsetY;
    float az = mpu.accelZ() - accelOffsetZ;
    
    float gx = mpu.gyroX() - gyroOffsetX;
    float gy = mpu.gyroY() - gyroOffsetY;
    float gz = mpu.gyroZ() - gyroOffsetZ;
    
    float mx = mpu.magX() - magOffsetX;
    float my = mpu.magY() - magOffsetY;
    float mz = mpu.magZ() - magOffsetZ;

    Serial.println("Accelerometer (g):");
    Serial.print("X: "); Serial.print(ax);
    Serial.print(" Y: "); Serial.print(ay);
    Serial.print(" Z: "); Serial.println(az);

    Serial.println("Gyroscope (deg/s):");
    Serial.print("X: "); Serial.print(gx);
    Serial.print(" Y: "); Serial.print(gy);
    Serial.print(" Z: "); Serial.println(gz);

    Serial.println("Magnetometer (μT):");
    Serial.print("X: "); Serial.print(mx);
    Serial.print(" Y: "); Serial.print(my);
    Serial.print(" Z: "); Serial.println(mz);

    // BMP180
    float pressure = bmp.readPressure() / 100.0F;
    float temp = bmp.readTemperature();

    Serial.println("Barometer:");
    Serial.print("Pressure: "); Serial.print(pressure); Serial.println(" hPa");
    Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");

    // Validation
    bool imuValid = (fabs(az) > 0.7 && fabs(az) < 1.1);  //in g, not m/s²
    bool bmpValid = (pressure > 800 && pressure < 1100);

    if (imuValid && bmpValid) {
        testResult = true;
        return true;
    }

    errorMessage = "IMU or barometer readings out of range";
    return false;
}

void IMUTest::cleanup() {
    // No special cleanup needed
    Serial.println("IMUTest cleaned up.");
}