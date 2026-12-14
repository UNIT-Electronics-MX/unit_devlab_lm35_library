# DevLab_LM35

Arduino library for the I2C LM35 temperature sensor module using the DevLab
Device Protocol (DDP) over I2C.

This library wraps the shared
[`DevLabDDP`](https://github.com/UNIT-Electronics-MX/unit_devlab_ddp_library)
master and the
[`DevLab_Interface`](https://github.com/UNIT-Electronics-MX/unit_devlab_interface_library)
`DevLab_I2C_Orchestrator` bus class into a single `DevLab_LM35` object.
Firmware: `unit_firmware_i2c_lm35_module`.

Compatible with ESP32, RP2040/RP2350, STM32 and AVR.

# Features

- Device identification (Device ID `0x0113`) before any command
- `readCelsius()` / `readCentiCelsius()` return the temperature (0.01 degC units)
- `readMilliVolts()` and `readRaw()` expose the ADC for calibration
- I2C address scan and reassignment (`0x08` to `0x77`), default address `0x32`
- Bus recovery (`beginRecovered`) for a slave left mid-transaction

# Quick Start Example

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <DevLab_LM35.h>

DevLab_LM35 lm35(Wire, DevLab_LM35::DEFAULT_ADDRESS, 400000);

void setup() {
  Serial.begin(115200);
  // ESP32: 6/7. RP2040/RP2350: 24/25 (Pulsar) or 12/13.
  if (!lm35.beginRecovered(6, 7)) {
    Serial.println("LM35 module not found");
  }
}

void loop() {
  float celsius;
  if (lm35.readCelsius(celsius)) {
    Serial.print(celsius, 2);
    Serial.println(" C");
  }
  delay(1000);
}
```

# API

| Method | Description |
|---|---|
| `DevLab_LM35(wire, address, clock)` | Create the object (default `Wire`, `0x32`, 400 kHz). |
| `begin()` / `begin(sda, scl, clock)` | Start the bus and verify the device. |
| `beginRecovered(sda, scl, timeoutUs, restart)` | Same, clearing a stuck bus first. |
| `readCentiCelsius(centi)` | Temperature as `int16`, 0.01 degC (`2345` = 23.45 degC). |
| `readCelsius(celsius)` | Temperature as `float` degC. |
| `readMilliVolts(mV)` | Millivolts at the module ADC pin (10 mV per degC). |
| `readRaw(raw)` | Averaged 12-bit ADC count, 0..4095. |
| `isConnected()` / `busReady()` | Result of the last `begin`. |
| `deviceInfo()` / `printInfo(out)` | Identity reported by the module. |
| `protocol()` / `bus()` | Access the underlying DDP master and I2C bus. |

All calls return `false` on an I2C error, if the module reports an ADC failure
or if `begin` has not verified the device.

# Accuracy notes

- The module ADC is referenced to VDD, fixed at firmware build time (3300 mV by
  default). A real VDD different from the configured one scales the result.
- With a single supply the LM35 reads +2 degC to +150 degC; there is no
  sub-zero range.

# Address management

These methods are the same in every DevLab library.

| Method | Description | Writes to the module |
| --- | --- | --- |
| `address()` | Address this object talks to. | No |
| `connect(address)` | Talk to the LM35 module at that address. | No |
| `findDevices(list, maxCount)` | Addresses of the modules of this type; returns how many. | No |
| `locate()` | Try the current address, otherwise search. Fails if there are zero or several. | No |
| `readAddress(address)` | Address reported by the module. | No |
| `usingStoredAddress(stored)` | Whether the address comes from flash. | No |
| `changeAddress(newAddress)` | Store a new address (`0x08` to `0x77`). | Yes |
| `resetFactoryAddress()` | Restore the factory address. | Yes |
| `restart()` | Restart the module. | No |

See the `i2c/findModule` and `i2c/changeAddress` examples.

# License

MIT, see [LICENSE](LICENSE).
