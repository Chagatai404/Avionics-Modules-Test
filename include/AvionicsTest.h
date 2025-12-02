#pragma once
#include <Arduino.h>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

// Base test class
class AvionicsTest {
    protected:
        const char* moduleName;
        bool testResult;
        const char* errorMessage;
        
    public:
        AvionicsTest(const char* name) : moduleName(name), testResult(false) {}
        
        virtual void initialize() = 0;
        virtual bool runTest() = 0;
        virtual void cleanup() = 0;
        
        bool getResult() const { return testResult; }
        const char* getName() const { return moduleName; }
        const char* getError() const { return errorMessage; }
        
        virtual ~AvionicsTest() = default;
    };

void runTestSuite(AvionicsTest* test);