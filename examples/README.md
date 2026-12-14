# DevLab_LM35 examples

| Example | Purpose |
|---|---|
| `lm35/readTemperature` | Print the temperature in degC once per second. |
| `lm35/readMillivolts` | Print raw ADC count, millivolts and temperature, for calibration against a reference thermometer. |

All examples verify Device ID `0x0113` before sending any command.

Open Serial at 115200 baud. The address example accepts, for instance:

```text
scan
change 32 33
```

ESP32 uses `Wire`, SDA GPIO6 and SCL GPIO7. RP2040/RP2350 uses `Wire`, SDA
GPIO24 and SCL GPIO25 (Pulsar) or GPIO12/13.

## Address examples

| Example | Purpose |
|---|---|
| `i2c/findModule` | Find the modules on the bus and reconnect if the address changes. |
| `i2c/changeAddress` | Serial commands `scan`, `use <hex>`, `change <hex>`, `reset`, `read`, `info`. |

## Standard examples

Every DevLab library has these five (see `ARDUINO_LIBRARY_STANDARD.md`):

| Example | Purpose |
|---|---|
| `lm35/basic` | The shortest useful read or action, with a connection check. |
| `i2c/findModule` | Find the module at any address and reconnect if it is unplugged. |
| `i2c/changeAddress` | Serial commands `scan`, `use <hex>`, `change <hex>`, `reset`, `read`, `info`. |
| `digital/resetPin` | Reset the module from a board pin wired to its RST pin (active LOW). Type `r` in Serial. |
| `advanced/multiLM35` | Several modules at once; every new module gets the next free address from `0x40`. |

Every example sets `RST_PIN` as `INPUT` in `setup()`, so the RST wire can stay
connected: Pulsar RP2350A D3 (GPIO16), other RP2040/RP2350 GPIO16, ESP32 GPIO4,
STM32 PB0, AVR D3.
