#include <Wire.h>
#include <INA226.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

INA226 ina(0x40);

// Bus voltage scale factor, found by comparing readings with a multimeter
const float VOLTAGE_CORRECTION = 0.95;

// Running energy total since power-up
float energy_mWh = 0.0;
unsigned long lastSampleMs = 0;

void setup()
{
  Serial.begin(115200);
  delay(2000);

  // I2C pins
  Wire.setSDA(0);   // GP0
  Wire.setSCL(1);   // GP1
  Wire.begin();

  // Start OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
  {
    Serial.println("OLED NOT FOUND");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();

  // Start INA226
  if (!ina.begin())
  {
    Serial.println("INA226 NOT FOUND");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("INA226 NOT FOUND");
    display.display();

    while (1);
  }

  // 0.5 A maximum, 0.1 ohm shunt
  ina.setMaxCurrentShunt(0.5, 0.1);

  delay(1000);

  lastSampleMs = millis();
}

void loop()
{
  // Read INA226
  float voltage = ina.getBusVoltage() * VOLTAGE_CORRECTION;
  float shuntVoltage = ina.getShuntVoltage_mV();
  float current = ina.getCurrent_mA();

  // Calculate power using corrected voltage (V x mA = mW)
  float power = voltage * current;

  // Add this sample to the energy total (mW x ms -> mWh)
  unsigned long now = millis();
  energy_mWh += power * (now - lastSampleMs) / 3600000.0;
  lastSampleMs = now;

  // -------------------------
  // Serial Monitor
  // -------------------------

  Serial.print("Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  Serial.print("Shunt Voltage: ");
  Serial.print(shuntVoltage, 3);
  Serial.println(" mV");

  Serial.print("Current: ");
  Serial.print(current, 3);
  Serial.println(" mA");

  Serial.print("Power: ");
  Serial.print(power, 3);
  Serial.println(" mW");

  Serial.print("Energy: ");
  Serial.print(energy_mWh, 4);
  Serial.println(" mWh");

  Serial.println("----------------");

  // -------------------------
  // OLED
  // -------------------------

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  // Voltage
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(voltage, 2);
  display.println(" V");

  // Current
  display.setCursor(0, 21);
  display.print(current, 1);
  display.println(" mA");

  // Power
  display.setCursor(0, 42);
  display.print(power, 1);
  display.println(" mW");

  display.display();

  delay(1000);
}
