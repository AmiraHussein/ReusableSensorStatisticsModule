
#include "SensorStatistics.h"

// Initialize moving average
void initializeMovingAverage(MovingAverage &avg) {

    avg.index = 0;
    avg.count = 0;
    avg.sum = 0.0;

    for (int i = 0; i < 5; i++) {
        avg.buffer[i] = 0.0;
    }
}

// Calculate minimum and maximum
void updateMinMax(
    SensorMinMax &stats,
    const float readings[],
    int size
) {

    if (size <= 0) {
        return;
    }

    stats.minValue = readings[0];
    stats.maxValue = readings[0];

    for (int i = 1; i < size; i++) {

        if (readings[i] < stats.minValue) {
            stats.minValue = readings[i];
        }

        if (readings[i] > stats.maxValue) {
            stats.maxValue = readings[i];
        }
    }
}

// Calculate moving average using ring buffer
float calculateMovingAverage(
    MovingAverage &avg,
    float newReading
) {

    // Remove the oldest reading when buffer is full
    if (avg.count == 5) {
        avg.sum -= avg.buffer[avg.index];
    }
    else {
        avg.count++;
    }

    // Insert new reading
    avg.buffer[avg.index] = newReading;

    // Update sum
    avg.sum += newReading;

    // Move to next position
    avg.index = (avg.index + 1) % 5;

    // Return average
    return avg.sum / avg.count;
}

// Detect threshold events
ThresholdEvent detectThreshold(
    float reading,
    float lowerThreshold,
    float upperThreshold
) {

    if (reading < lowerThreshold) {
        return ThresholdEvent::BELOW;
    }

    if (reading > upperThreshold) {
        return ThresholdEvent::ABOVE;
    }

    return ThresholdEvent::NONE;
}
