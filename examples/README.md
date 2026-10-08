# DevLab_LM35 examples

| Example | Purpose |
|---|---|
| `lm35/readTemperature` | Print the temperature in degC once per second. |
| `lm35/readMillivolts` | Print raw ADC count, millivolts and temperature, for calibration against a reference thermometer. |
| `i2c/changeAddress` | Scan the bus and change the I2C address of an LM35 module (default `0x32`). |

All examples verify Device ID `0x0113` before sending any command.

Open Serial at 115200 baud. The address example accepts, for instance:

```text
scan
change 32 33
```

ESP32 uses `Wire`, SDA GPIO6 and SCL GPIO7. RP2040/RP2350 uses `Wire`, SDA
GPIO24 and SCL GPIO25 (Pulsar) or GPIO12/13.
