#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <iterator>

#define BUTTONS_DELAY_MS 50
#define INTERNAL_BUTTON_PIN 0
#define EXTERNAL_BUTTON_PIN 16
#define RGB_LED 48
#define DIODE 15

Adafruit_NeoPixel rgbLed(1, RGB_LED, NEO_GRB + NEO_KHZ800);

const uint32_t COLORS[] = {rgbLed.Color(0, 255, 0), rgbLed.Color(255, 0, 0),
                           rgbLed.Color(0, 0, 255)};
size_t colorIndex = 0;

void nextColor()
{
  colorIndex = (colorIndex + 1) % std::size(COLORS);
}

uint32_t getColor()
{
  return COLORS[colorIndex];
}

const uint32_t SPEEDS[] = {100, 250, 500, 1000, 2000};
size_t speedIndex = 2;

void nextSpeed()
{
  speedIndex = (speedIndex + 1) % std::size(SPEEDS);
}

uint32_t getSpeed()
{
  return SPEEDS[speedIndex];
}

bool isDiodeOn = false;

uint32_t lastButtonsTime = 0;

uint32_t lastDiodeTime = 0;

int lastInternalButtonState = HIGH;

int lastExternalButtonState = HIGH;

void handleRgbLed()
{
  rgbLed.setPixelColor(0, getColor());
  rgbLed.show();
}

void toggleDiode()
{
  isDiodeOn = !isDiodeOn;
  digitalWrite(DIODE, isDiodeOn ? LOW : HIGH);
}

bool wasButtonPressed(uint8_t pin, int &lastState)
{
  int buttonState = digitalRead(pin);

  if (lastState == buttonState)
  {
    return false;
  }

  lastState = buttonState;

  return lastState == LOW;
}

void handleInternalButton()
{
  if (!wasButtonPressed(INTERNAL_BUTTON_PIN, lastInternalButtonState))
  {
    return;
  }

  Serial.println("Internal button was pressed");

  nextColor();
  handleRgbLed();
}

void handleExternalButton()
{
  if (!wasButtonPressed(EXTERNAL_BUTTON_PIN, lastExternalButtonState))
  {
    return;
  }

  Serial.println("External button was pressed");
  nextSpeed();
}

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(INTERNAL_BUTTON_PIN, INPUT_PULLUP);
  pinMode(EXTERNAL_BUTTON_PIN, INPUT_PULLUP);
  pinMode(DIODE, OUTPUT_OPEN_DRAIN);

  rgbLed.begin();
  rgbLed.setBrightness(30);
  handleRgbLed();
}

void loop()
{
  uint32_t now = millis();

  if (now - lastButtonsTime >= BUTTONS_DELAY_MS)
  {
    lastButtonsTime = now;

    handleInternalButton();
    handleExternalButton();
  }

  if (now - lastDiodeTime >= getSpeed())
  {
    lastDiodeTime = now;

    toggleDiode();
  }
}
