
#include <LiquidCrystal.h>

// LCD configuration
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Hardware pins
const int TEMP_SENSOR = A0;
const int FAN_PIN = 9;

// Temperature settings
const float FAN_START_TEMP = 30.0;
const float FAN_MAX_TEMP = 50.0;

float temperature = 0.0;
int fanSpeed = 0;

float readTemperature()
{
    long total = 0;

    for (int i = 0; i < 10; i++)
    {
        total += analogRead(TEMP_SENSOR);
        delay(10);
    }

    float adcValue = total / 10.0;

    float voltage = adcValue * (5.0 / 1023.0);

    // LM35 output: 10mV per degree Celsius
    float tempC = voltage * 100.0;

    return tempC;
}

int calculateFanSpeed(float temp)
{
    if (temp < FAN_START_TEMP)
    {
        return 0;
    }

    if (temp >= FAN_MAX_TEMP)
    {
        return 255;
    }

    return map(
        (int)(temp * 10),
        (int)(FAN_START_TEMP * 10),
        (int)(FAN_MAX_TEMP * 10),
        80,
        255
    );
}

void updateDisplay(float temp, int speed)
{
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temp, 1);
    lcd.print(" C   ");

    lcd.setCursor(0, 1);

    if (speed == 0)
    {
        lcd.print("Fan: OFF       ");
    }
    else
    {
        lcd.print("Fan: ");
        lcd.print(map(speed, 0, 255, 0, 100));
        lcd.print("%       ");
    }
}

void setup()
{
    Serial.begin(9600);

    pinMode(FAN_PIN, OUTPUT);

    analogWrite(FAN_PIN, 0);

    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("Temperature");
    lcd.setCursor(0, 1);
    lcd.print("Fan Controller");

    delay(2000);
    lcd.clear();
}

void loop()
{
    temperature = readTemperature();

    fanSpeed = calculateFanSpeed(temperature);

    analogWrite(FAN_PIN, fanSpeed);

    updateDisplay(temperature, fanSpeed);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C | Fan PWM: ");
    Serial.println(fanSpeed);

    delay(500);
}

