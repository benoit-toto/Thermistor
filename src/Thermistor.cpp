#include "Thermistor.h"
#include <math.h> // Provides pow(), log() (natural logarithm), and NAN

// Constructor using member initializer list
Thermistor::Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber,
                       double Vcc, double T0)
    : Rref(Rref), R0(R0), Beta(Beta), T0(T0), Vcc(Vcc), samplingBitsNumber(samplingBitsNumber)
{
}

// Computes and returns the measured temperature in the requested unit
double Thermistor::getTemperature(double adc, char unit)
{
    // Guard against invalid ADC values that would cause division by zero or invalid log()
    if (adc <= 0.0 || adc >= (pow(2.0, samplingBitsNumber) - 1.0))
    {
        return NAN;
    }

    // Simplified Beta-parameter equation giving temperature in Kelvin
    double tempKelvin = 1.0 / ((1.0 / T0) + (1.0 / Beta) * log((R0 * (((pow(2.0, samplingBitsNumber) - 1.0) / adc) - 1.0)) / Rref));

    // Convert temperature to the requested unit
    switch (unit)
    {
        case 'C':
        case 'c':
            return tempKelvin - ZERO_CELSIUS;

        case 'F':
        case 'f':
            return (tempKelvin - ZERO_CELSIUS) * 9.0 / 5.0 + 32.0;

        case 'K':
        case 'k':
        default:
            return tempKelvin;
    }
}