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
