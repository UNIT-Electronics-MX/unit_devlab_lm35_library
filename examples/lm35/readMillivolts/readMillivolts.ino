/**
 * @file readMillivolts.ino
 * @brief Lee cuenta ADC, milivoltios y temperatura del módulo LM35 por I2C (DDP).
 *
 * Útil para calibrar: compara la temperatura contra un termómetro de referencia.
 * Imprime por Serial "raw=<cuenta> mV=<mV> T=<centésimas> C" cada segundo.
 * Compatible con ESP32, RP2040/RP2350, STM32 y AVR.
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#include <Arduino.h>
#include <Wire.h>
#include <DevLab_LM35.h>

#if defined(ARDUINO_ARCH_RP2040)
  #if defined(PIN_WIRE1_SDA) && defined(PIN_WIRE1_SCL) && \
      PIN_WIRE1_SDA == 24U && PIN_WIRE1_SCL == 25U
    constexpr uint8_t I2C_SDA = 24U, I2C_SCL = 25U;
  #else
    constexpr uint8_t I2C_SDA = 12U, I2C_SCL = 13U;
  #endif
  constexpr uint32_t I2C_CLOCK_HZ = 100000U;
#elif defined(ARDUINO_ARCH_ESP32)
  constexpr uint8_t I2C_SDA = 6U, I2C_SCL = 7U;
  constexpr uint32_t I2C_CLOCK_HZ = 400000U;
#elif defined(ARDUINO_ARCH_STM32)
  // STM32duino: default I2C pins of the selected board.
  constexpr uint8_t I2C_SDA = SDA, I2C_SCL = SCL;
  constexpr uint32_t I2C_CLOCK_HZ = 400000U;
#elif defined(ARDUINO_ARCH_AVR)
  // AVR has fixed I2C pins (Uno/Nano: A4/A5, Mega: 20/21, Leonardo: 2/3);
  // SDA/SCL come from the board variant and begin() ignores the pin numbers.
  constexpr uint8_t I2C_SDA = SDA, I2C_SCL = SCL;
  constexpr uint32_t I2C_CLOCK_HZ = 100000U;  // 400 kHz falla con el level shifter en UNO
#else
  #error "Use ESP32, RP2040/RP2350, STM32 or AVR"
#endif

DevLab_LM35 lm35(Wire, DevLab_LM35::DEFAULT_ADDRESS, I2C_CLOCK_HZ);

void setup() {
  Serial.begin(115200);
  delay(500);
  if (!lm35.beginRecovered(I2C_SDA, I2C_SCL)) {
    Serial.println("LM35 module not found; check wiring, power and firmware");
    return;
  }
  lm35.printInfo(Serial);
}

void loop() {
  if (!lm35.isConnected()) return;

  uint16_t raw = 0, milliVolts = 0;
  int16_t centi = 0;
  if (!lm35.readRaw(raw) || !lm35.readMilliVolts(milliVolts) ||
      !lm35.readCentiCelsius(centi)) {
    Serial.println("ERROR: LM35 read failed");
    delay(500U);
    return;
  }
  Serial.print("raw=");
  Serial.print(raw);
  Serial.print(" mV=");
  Serial.print(milliVolts);
  Serial.print(" T=");
  Serial.print(centi / 100.0f, 2);
  Serial.println(" C");
  delay(1000U);
}
