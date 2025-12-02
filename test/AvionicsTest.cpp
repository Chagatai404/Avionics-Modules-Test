#include "AvionicsTest.h"

  void runTestSuite(AvionicsTest* test) {
    Serial.println("=== Starting test for " + String(test->getName()) + " ===");

    test->initialize();

    if(test->runTest()) {
        Serial.println("Test PASSED");     
    } else {
        Serial.println("Test FAILED: " + String(test->getError()) ); 
    }

    test->cleanup();
        
    Serial.println("=== Test completed ===\n");
  }