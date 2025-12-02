#include "LoraTest.h"

LoraTest::LoraTest() 
    : AvionicsTest("LORA E32 433 RF Communication"),
      radio(nullptr), module(nullptr),
      errorMessage(nullptr) {} // Initialize errorMessage to nullptr{}

void LoraTest::initialize() {
    Serial.println("Initializing LoRa E32...");
    // Initialize LoRa radio

    module = new Module(LORA_CS, LORA_DIO1, LORA_RST, LORA_BUSY);
    radio = new SX1278(module);  

    int state = radio->begin(433.0);
    if (state != RADIOLIB_ERR_NONE) {
        errorMessage = (char*)malloc(100); // Allocate 100 bytes (adjust as needed)
        if (errorMessage != nullptr) {
            snprintf(errorMessage, 100, "LoRa initialization failed: %d", state);
        }
        return;
    }
    Serial.println("LoRa E32 initialized successfully.");
}

bool LoraTest::runTest() {
    Serial.println("Testing LoRa communication...");
    
    // Simple transmission test
    int state = radio->transmit("Test");
    if (state == RADIOLIB_ERR_NONE) {
        Serial.println("LoRa transmission successful.");
        testResult = true;
        return true;
    }
    
    errorMessage = (char*)malloc(100); // Allocate 100 bytes (adjust as needed)
    if (errorMessage != nullptr) {
        snprintf(errorMessage, 100, "LoRa transmission failed: %d", state);
    }
    return false;
}

void LoraTest::cleanup() {
    Serial.println("Cleaning up LoRa E32 test...");
    radio->standby();
    if (errorMessage != nullptr) {
        free(errorMessage); // Free allocated memory
        errorMessage = nullptr; // Set to nullptr to avoid dangling pointer
    }
}