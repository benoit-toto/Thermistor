#include <Arduino.h>
#include "Thermistor.h"

// Analog input pin connected to the voltage divider midpoint
const int THERMISTOR_PIN = A0;

// NTC 2 kOhm thermistor (Beta = 3470 K) with a 2.2 kOhm fixed resistor on a 10-bit ADC (5 V)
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

    // Compute temperature in degrees Celsius
    double tempC = sensor.getTemperature(adcValue, 'C');

    // Display result on the serial monitor
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.println(" C");

    // Wait 5 seconds before the next reading
    delay(5000);
}