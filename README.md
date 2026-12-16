# Thermistor Library

Created by Benoît — December 2026  
BTS CIEL — Lycée Charles de Foucauld, Nancy (France)

## Description

`Thermistor` is a lightweight C++ library for PlatformIO and Arduino that calculates temperature in **Kelvin**, **Celsius**, or **Fahrenheit** from an NTC (Negative Temperature Coefficient) thermistor wired in a voltage divider.

## Wiring Diagram

<img width="481" height="617" alt="image" src="https://github.com/user-attachments/assets/99818151-4690-47c9-9c0d-f3b58136334b" />

## Diagram Terms

* **VCC**: Supply voltage of the voltage divider and reference voltage of the converter (e.g., `5 V` on an Arduino UNO).
* **Rt**: Resistance of the NTC (Negative Temperature Coefficient) thermistor, which decreases as temperature increases.
* **R0**: Fixed resistor placed in series with the thermistor to form a voltage divider (typically chosen close to `Rref`, the thermistor resistance at 25 °C).
* **Vt**: Analog voltage measured across the fixed resistor `R0` (midpoint of the voltage divider) and sent to the microcontroller analog input.
* **Analog to Digital Converter (ADC)**: Microcontroller converter that transforms the analog voltage `Vt` into a digital value between `0` and `2^n - 1` (e.g., `0` to `1023` for a 10-bit ADC).
* **Ground symbol (GND)**: Electrical ground reference (`0 V`).

## 🌡️ Getting the temperature

```cpp
double getTemperature(double adc, char unit = 'K');
```

| `unit` | Result |
| :--- | :--- |
| `'K'` | Kelvin (default) |
| `'C'` | Celsius |
| `'F'` | Fahrenheit |

> ⚠️ `getTemperature()` returns `NAN` if the ADC value is 0 or at full scale (sensor disconnected or short-circuited).

---

## 🧮 Equations

Thermistor resistance, from the ADC value:

$$
R_t = R_0 \left(\frac{2^n - 1}{ADC} - 1\right)
$$

Temperature in Kelvin (Beta equation):

$$
T = \frac{1}{\frac{1}{T_0} + \frac{1}{\beta} \ln\left(\frac{R_t}{R_{ref}}\right)}
$$

## Example

```cpp
#include <Arduino.h>
#include "Thermistor.h"

// Analog input pin connected to the voltage divider midpoint (Vt)
const int THERMISTOR_PIN = A0;

// Create a Thermistor object:
// Rref = 2000 Ohms, R0 = 2200 Ohms, Beta = 3470 K, 10-bit ADC, Vcc = 5 V, T0 = 298.15 K
Thermistor sensor(2000.0, 2200.0, 3470.0, 10, 5.0, 298.15);

void setup()
{
    // Initialize serial communication at 9600 baud
    Serial.begin(9600);
    Serial.println("NTC Thermistor temperature reading:");
}

void loop()
{
    // Read raw digital value from the ADC (0 to 1023)
    int adcValue = analogRead(THERMISTOR_PIN);

    // Compute temperature in degrees Celsius ('K' for Kelvin, 'C' for Celsius, 'F' for Fahrenheit)
    double tempC = sensor.getTemperature(adcValue, 'C');

    // Display the measured temperature on the serial monitor
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.println(" C");

    // Wait 5 seconds before the next measurement
    delay(5000);
}
```


---
