#include <Arduino.h>
#include <math.h>
#include "SensorStatistics.h"

int passedTests = 0;
int failedTests = 0;

const float TOLERANCE = 0.01;

// Compare actual and expected numeric values
void checkTest(const char* testName, float actual, float expected) {
    Serial.print(testName);
    Serial.print(" | Expected: ");
    Serial.print(expected, 4);
    Serial.print(" | Actual: ");
    Serial.print(actual, 4);

    if (fabs(actual - expected) <= TOLERANCE) {
        Serial.println(" | PASS");
        passedTests++;
    } else {
        Serial.println(" | FAIL");
        failedTests++;
    }
}

// Compare actual and expected threshold events
void checkEvent(
    const char* testName,
    ThresholdEvent actual,
    ThresholdEvent expected
) {
    Serial.print(testName);
    Serial.print(" | ");

    if (actual == expected) {
        Serial.println("PASS");
        passedTests++;
    } else {
        Serial.println("FAIL");
        failedTests++;
    }
}

void testMinMax() {
    Serial.println("\n--- Min/Max Tests ---");

    SensorMinMax stats;

    // TC01: Normal positive readings
    float readings[] = {25, 10, 40, 15, 30};

    updateMinMax(stats, readings, 5);

    checkTest("TC01 - Positive Min", stats.minValue, 10);
    checkTest("TC02 - Positive Max", stats.maxValue, 40);

    // TC03 and TC04: All negative readings
    float negativeReadings[] = {-5, -20, -10, -30, -15};

    updateMinMax(stats, negativeReadings, 5);

    checkTest("TC03 - Negative Min", stats.minValue, -30);
    checkTest("TC04 - Negative Max", stats.maxValue, -5);

    // TC05 and TC06: Single-element array
    float singleReading[] = {42};

    updateMinMax(stats, singleReading, 1);

    checkTest("TC05 - Single Element Min", stats.minValue, 42);
    checkTest("TC06 - Single Element Max", stats.maxValue, 42);

    // TC07 and TC08: Zero-size input
    // Existing values should remain unchanged.
    stats.minValue = 100;
    stats.maxValue = 200;

    updateMinMax(stats, readings, 0);

    checkTest("TC07 - Zero Size Min Unchanged", stats.minValue, 100);
    checkTest("TC08 - Zero Size Max Unchanged", stats.maxValue, 200);
}

void testMovingAverage() {
    Serial.println("\n--- Moving Average Tests ---");

    MovingAverage avg;
    initializeMovingAverage(avg);

    // TC09: First reading
    checkTest("TC09 - Average 1", calculateMovingAverage(avg, 10), 10);

    // TC10: Second reading
    checkTest("TC10 - Average 2", calculateMovingAverage(avg, 20), 15);

    // TC11: Third reading
    checkTest("TC11 - Average 3", calculateMovingAverage(avg, 30), 20);

    // TC12: Fourth reading
    checkTest("TC12 - Average 4", calculateMovingAverage(avg, 40), 25);

    // TC13: Fifth reading - buffer becomes full
    checkTest("TC13 - Average 5", calculateMovingAverage(avg, 50), 30);

    // TC14: Sixth reading - oldest value is replaced
    checkTest("TC14 - Average After Wraparound",
              calculateMovingAverage(avg, 60), 40);

    // TC15: First fractional reading
    initializeMovingAverage(avg);

    checkTest("TC15 - Fractional Average 1",
              calculateMovingAverage(avg, 1.5), 1.5);

    // TC16: Second fractional reading
    checkTest("TC16 - Fractional Average 2",
              calculateMovingAverage(avg, 2.5), 2.0);

    // TC17: Third fractional reading
    checkTest("TC17 - Fractional Average 3",
              calculateMovingAverage(avg, 3.25), 2.4166667);
}

void testThreshold() {
    Serial.println("\n--- Threshold Tests ---");

    const float lowerThreshold = 20;
    const float upperThreshold = 80;

    // TC18: Below lower threshold
    checkEvent("TC18 - Below Threshold",
               detectThreshold(10, lowerThreshold, upperThreshold),
               ThresholdEvent::BELOW);

    // TC19: Within thresholds
    checkEvent("TC19 - Within Thresholds",
               detectThreshold(50, lowerThreshold, upperThreshold),
               ThresholdEvent::NONE);

    // TC20: Above upper threshold
    checkEvent("TC20 - Above Threshold",
               detectThreshold(90, lowerThreshold, upperThreshold),
               ThresholdEvent::ABOVE);

    // TC21: Exactly at lower threshold
    checkEvent("TC21 - Lower Boundary",
               detectThreshold(20, lowerThreshold, upperThreshold),
               ThresholdEvent::NONE);

    // TC22: Exactly at upper threshold
    checkEvent("TC22 - Upper Boundary",
               detectThreshold(80, lowerThreshold, upperThreshold),
               ThresholdEvent::NONE);
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("================================");
    Serial.println("Sensor Statistics Test Harness");
    Serial.println("================================");

    testMinMax();
    testMovingAverage();
    testThreshold();

    Serial.println("\n================================");
    Serial.println("TEST SUMMARY");
    Serial.print("Passed: ");
    Serial.println(passedTests);

    Serial.print("Failed: ");
    Serial.println(failedTests);

    if (failedTests == 0) {
        Serial.println("ALL TESTS PASSED");
    } else {
        Serial.println("SOME TESTS FAILED");
    }

    Serial.println("================================");
}

void loop() {
    // Tests run once in setup().
}