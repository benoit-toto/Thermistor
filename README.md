# Thermistor Library

Created by Benoît — December 2026  
BTS CIEL — Lycée Charles de Foucauld, Nancy (France)

## Description

`Thermistor` is a lightweight C++ library for PlatformIO and Arduino that calculates temperature in **Kelvin**, **Celsius**, or **Fahrenheit** from an NTC (Negative Temperature Coefficient) thermistor wired in a voltage divider.

## Wiring Diagram

```text
      VCC (5V)
         │
       [ Rt ]   NTC Thermistor
         │
         ├──────────► Analog Input (A0 / ADC)
         │
       [ R0 ]   Fixed Resistor
         │
        GND