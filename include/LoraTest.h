#pragma once
#include "AvionicsTest.h"
#include <RadioLib.h>
#include <stdio.h> 
#include <stdlib.h> 

class LoraTest : public AvionicsTest {
private:
    SX1278* radio;
    Module* module;
    static const int LORA_CS = 10;
    static const int LORA_RST = 9;
    static const int LORA_DIO1 = 8;
    static const int LORA_BUSY = 7;

    char* errorMessage;
    
public:
    LoraTest();
    void initialize() override;
    bool runTest() override;
    void cleanup() override;
};