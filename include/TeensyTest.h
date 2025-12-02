#pragma once
#include "AvionicsTest.h"  // Include base class

class TeensyTest : public AvionicsTest {
private:
    const int testPin = 13; 
    
public:
    TeensyTest();          
    
    void initialize() override;
    bool runTest() override;
    void cleanup() override;
};