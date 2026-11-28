# Automatic Temperature Monitoring and Fan Speed Control

## Overview
An embedded system project that monitors temperature
using an LM35 sensor and automatically controls
DC fan speed according to the measured temperature.

## Hardware Components
- Arduino Uno (ATmega328P)
- LM35 Temperature Sensor
- DC Fan
- N-Channel MOSFET
- 16x2 LCD
- Resistors and Flyback Diode
- External Power Supply

## Software Requirements
- Arduino IDE
- Embedded C / Arduino C++
- LiquidCrystal Library

## Working Principle
1. LM35 senses the surrounding temperature.
2. Analog voltage is provided to the ADC input.
3. ATmega328P converts the ADC reading into
   temperature in Celsius.
4. The controller calculates the required fan speed.
5. PWM output controls the fan through a MOSFET driver.
6. Temperature and fan status are displayed on LCD.

## Main Concepts
- ADC Interfacing
- GPIO Configuration
- PWM Generation
- Sensor Interfacing
- LCD Interfacing
- Embedded C Programming

## Applications
- Electronic equipment cooling
- Embedded temperature controllers
- Industrial cooling systems
- Automatic ventilation systems

## Future Enhancements
- UART-based temperature monitoring
- Temperature data logging
- Over-temperature alarm
- STM32-based implementation

