
#ifndef SENSOR_STATISTICS_H
#define SENSOR_STATISTICS_H

#include <Arduino.h>

// Represents the threshold detection state
enum class ThresholdEvent {
    NONE,
    BELOW,
    ABOVE
};

// Stores minimum and maximum sensor readings
struct SensorMinMax {
    float minValue;
    float maxValue;
};

// Stores moving average information
struct MovingAverage {
    float buffer[5];
    int index;
    int count;
    float sum;
};

// Initializes the moving average buffer
void initializeMovingAverage(MovingAverage &avg);

// Updates minimum and maximum values
void updateMinMax(
    SensorMinMax &stats,
    const float readings[],
    int size
);

// Adds a new reading and calculates moving average
float calculateMovingAverage(
    MovingAverage &avg,
    float newReading
);

// Detects whether a reading crosses a threshold
ThresholdEvent detectThreshold(
    float reading,
    float lowerThreshold,
    float upperThreshold
);

#endif
