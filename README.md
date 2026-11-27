# Reusable Sensor Statistics Module

## 1. Project Overview

This project implements a reusable C++ module for processing sensor readings.

The module provides three main features:

- **Min/Max Calculation:** Finds the minimum and maximum values in an array of sensor readings.
- **Moving Average:** Calculates the average of the latest five readings using a Ring Buffer.
- **Threshold Detection:** Classifies a reading as BELOW, ABOVE, or NONE according to configurable thresholds.

The project separates function declarations and data structures from their implementations using header and source files.

## 2. Project Structure

| File | Description |
|---|---|
| `SensorStatistics.h` | Contains the data structures, enum class, and function declarations. |
| `SensorStatistics.cpp` | Contains the implementation of the statistics functions. |
| `sketch.ino` | Contains the test harness and executes the test cases. |
| `.gitignore` | Excludes unnecessary files and sensitive information. |
| `AI_USAGE.md` | Documents how AI tools were used during development. |

## 3. API Summary

| Function | Description |
|---|---|
| `initializeMovingAverage()` | Initializes the MovingAverage structure, including its buffer, index, count, and sum. |
| `updateMinMax()` | Calculates the minimum and maximum values from an array of readings. |
| `calculateMovingAverage()` | Adds a new reading to the five-element Ring Buffer and returns the current average. |
| `detectThreshold()` | Returns BELOW, ABOVE, or NONE according to the configured thresholds. |

### 3.1 ThresholdEvent

The module uses an enum class with three possible states:

- `ThresholdEvent::BELOW`: The reading is lower than the lower threshold.
- `ThresholdEvent::ABOVE`: The reading is higher than the upper threshold.
- `ThresholdEvent::NONE`: The reading is within the threshold boundaries, including the boundaries themselves.

## 4. How to Run the Project

The project can be tested using an ESP32 board or the Wokwi simulator.

### 4.1 Using Wokwi

1. Open an ESP32 project in Wokwi.
2. Add `SensorStatistics.h` and `SensorStatistics.cpp`.
3. Paste the test harness into `sketch.ino`.
4. Start the simulation.
5. Open the Serial Monitor.
6. Set the baud rate to 115200.
7. Review the test results.

No physical sensors are required because the test harness uses predefined input values.

### 4.2 Using Arduino IDE

1. Open the project in Arduino IDE.
2. Ensure all source files are in the correct project folder.
3. Select the ESP32 board and the appropriate COM port.
4. Compile and upload the project.
5. Open the Serial Monitor at 115200 baud.
6. Review the test results.

## 5. Test Cases and Hand-Calculated Expected Values

The test harness contains 22 individual checks. Each expected value is calculated manually before running the test harness.

| Test ID | Test Name | Inputs | Hand-Calculated Expected Value |
|---|---|---|---|
| TC01 | Positive Min | `{25,10,40,15,30}`, size = 5 | `10` |
| TC02 | Positive Max | `{25,10,40,15,30}`, size = 5 | `40` |
| TC03 | Negative Min | `{-5,-20,-10,-30,-15}`, size = 5 | `-30` |
| TC04 | Negative Max | `{-5,-20,-10,-30,-15}`, size = 5 | `-5` |
| TC05 | Single Element Min | `{42}`, size = 1 | `42` |
| TC06 | Single Element Max | `{42}`, size = 1 | `42` |
| TC07 | Zero Size Min | Existing min = 100, size = 0 | Remains `100` |
| TC08 | Zero Size Max | Existing max = 200, size = 0 | Remains `200` |
| TC09 | First Moving Average | `10` | `10` |
| TC10 | Second Moving Average | `10, 20` | `15` |
| TC11 | Third Moving Average | `10, 20, 30` | `20` |
| TC12 | Fourth Moving Average | `10, 20, 30, 40` | `25` |
| TC13 | Full Buffer Average | `10, 20, 30, 40, 50` | `30` |
| TC14 | Buffer Wraparound | `10, 20, 30, 40, 50, 60` | `40` |
| TC15 | Fractional Average 1 | `1.5` | `1.5` |
| TC16 | Fractional Average 2 | `1.5, 2.5` | `2.0` |
| TC17 | Fractional Average 3 | `1.5, 2.5, 3.25` | `2.4167` |
| TC18 | Below Threshold | Reading = 10, Lower = 20, Upper = 80 | `ThresholdEvent::BELOW` |
| TC19 | Within Thresholds | Reading = 50, Lower = 20, Upper = 80 | `ThresholdEvent::NONE` |
| TC20 | Above Threshold | Reading = 90, Lower = 20, Upper = 80 | `ThresholdEvent::ABOVE` |
| TC21 | Lower Boundary | Reading = 20, Lower = 20, Upper = 80 | `ThresholdEvent::NONE` |
| TC22 | Upper Boundary | Reading = 80, Lower = 20, Upper = 80 | `ThresholdEvent::NONE` |

### 5.1 Moving Average Manual Calculation

The Moving Average uses a Ring Buffer with a capacity of five readings.

Input sequence:

`10, 20, 30, 40, 50, 60`

After inserting the first five readings:

`{10, 20, 30, 40, 50}`

When the sixth reading (60) is inserted, the oldest reading (10) is replaced.

Final buffer:

`{60, 20, 30, 40, 50}`

Manual calculation:

`(60 + 20 + 30 + 40 + 50) / 5 = 40`

Expected Moving Average:

`40`

### 5.2 Fractional Values Manual Calculation

Input readings:

`1.5, 2.5, 3.25`

Manual calculation:

`(1.5 + 2.5 + 3.25) / 3 = 2.4167`

Expected Moving Average:

`2.4167`

### 5.3 Threshold Detection Manual Calculation

Lower threshold = 20

Upper threshold = 80

The function applies the following conditions:

- If reading is less than 20, return `BELOW`.
- If reading is greater than 80, return `ABOVE`.
- Otherwise, return `NONE`.

Values exactly equal to either threshold return `NONE` because the comparisons use `<` and `>`.

## 6. Test Results

The test harness executes 22 individual checks.

Expected results:

| Metric | Expected Result |
|---|---:|
| Total Checks | 22 |
| Passed | 22 |
| Failed | 0 |

Expected final message:

`ALL TESTS PASSED`

The project is considered successful when all actual results match their manually calculated expected values.

## 7. Test Harness Failure Verification

To verify that the test harness can detect incorrect results, an intentional error is introduced into one expected value.

### 7.1 Introduce an Incorrect Expected Value

In TC01, temporarily change the expected minimum value from 10 to 15:

```cpp
checkTest("TC01 - Positive Min", stats.minValue, 15);
```

### 7.2 Run the Test Harness

The actual minimum value is 10, while the incorrect expected value is 15.

Expected failure output:

```text
TC01 - Positive Min | Expected: 15.0000 | Actual: 10.0000 | FAIL
```

### 7.3 Restore the Correct Expected Value

Change the expected value back to 10:

```cpp
checkTest("TC01 - Positive Min", stats.minValue, 10);
```

Run the test harness again.

All 22 checks should pass.

This experiment demonstrates that the test harness can identify incorrect expected results instead of simply reporting successful execution.

## 8. Important Implementation Notes

### 8.1 Ring Buffer

The Moving Average uses a fixed-size array of five elements.

The modulo operator keeps the index within the valid range:

```cpp
index = (index + 1) % 5;
```

When the buffer is full, the oldest value is removed from the sum before the new reading is added.

### 8.2 References

References allow functions to modify the original structures without creating unnecessary copies.

Example:

```cpp
MovingAverage &avg
```

### 8.3 Const

The `const` keyword prevents a function from modifying input readings when modification is not required.

### 8.4 Include Guards

Include guards prevent the same header file from being included multiple times during compilation.

Example:

```cpp
#ifndef SENSOR_STATISTICS_H
#define SENSOR_STATISTICS_H

// Declarations

#endif
```

## 9. Known Limitations

- The Moving Average capacity is fixed at five readings.
- `initializeMovingAverage()` must be called before adding readings.
- `updateMinMax()` returns without changing the existing statistics when the input size is zero or negative.
- The current `updateMinMax()` implementation does not validate a null pointer when the size is positive.
- Threshold comparisons are exclusive: values exactly equal to either threshold return `NONE`.
- The test harness uses predefined values and does not require physical sensors.

## 10. AI Usage

AI assistance was used to support project documentation.


## 11. Repository

GitHub Repository: https://github.com/AmiraHussein/ReusableSensorStatisticsModule