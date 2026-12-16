#ifndef THERMISTOR_H
#define THERMISTOR_H

// Offset between Kelvin and degrees Celsius (0 °C = 273.15 K)
const double ZERO_CELSIUS = 273.15;

// Class representing an NTC thermistor connected in a voltage divider
class Thermistor
{
private:
    double Rref;                 // Thermistor nominal resistance at T0 (Ohms)
    double R0;                   // Fixed series resistor in the voltage divider (Ohms)
    double Beta;                 // Thermistor Beta coefficient (Kelvin)
    double T0;                   // Reference temperature (Kelvin, typically 298.15 K = 25 °C)
    double Vcc;                  // Supply voltage of the voltage divider (Volts)
    unsigned samplingBitsNumber; // ADC resolution in bits (e.g., 10 for Arduino UNO)

public:
    // Constructor: initializes thermistor and ADC parameters
    Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber = 10,
               double Vcc = 5, double T0 = 298.15);

    // Computes temperature from a raw ADC reading
    // unit: 'K' for Kelvin (default), 'C' for Celsius, 'F' for Fahrenheit
    double getTemperature(double adc, char unit = 'K');
};

#endif // THERMISTOR_H