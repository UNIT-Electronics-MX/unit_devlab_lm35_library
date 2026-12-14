#ifndef DEVLAB_LM35_H
#define DEVLAB_LM35_H

#pragma once

#include "DevLabDDP.h"
#include "DevLabDDPConsole.h"
#include "DevLab_I2C_Orchestrator.h"

class DevLab_LM35
{
public:
    /* Factory I2C address (STARTUP_I2C_ADDRESS) and DDP Device ID of the
     * LM35 module. DevLabDDP does not define a constant for it yet. */
    static constexpr uint8_t DEFAULT_ADDRESS = 0x33U;
    static constexpr uint16_t DEVICE_ID = 0x0113U;

    explicit DevLab_LM35(TwoWire &wire = Wire, uint8_t address = DEFAULT_ADDRESS, uint32_t clock = 400000UL)
    : _bus(wire, clock), _ddp(_bus, DEVICE_ID), _address(address), _clock(clock) {}

    bool begin();
    bool begin(uint8_t sdaPin, uint8_t sclPin, uint32_t clock = 400000UL);
    bool beginRecovered(uint8_t sdaPin, uint8_t sclPin, uint32_t timeoutUs = 20000, bool restart = false);

    /* Temperature in 0.01 degC (2345 = 23.45 degC), signed. Returns false on
     * an I2C error or if the module reports an ADC failure. */
    bool readCentiCelsius(int16_t &centi);
    bool readCelsius(float &celsius);

    /* Millivolts at the ADC pin (10 mV per degC for the LM35). */
    bool readMilliVolts(uint16_t &milliVolts);

    /* Averaged 12-bit ADC count, 0..4095. */
    bool readRaw(uint16_t &raw);

    /* Switch to the module at another address, on the bus already
     * started. It does not change the module. */
    bool connect(uint8_t address);

    /* Writes the addresses of the modules on the bus into list and
     * returns how many it found (at most maxCount). */
    uint8_t findDevices(uint8_t *list, uint8_t maxCount);
    /* Connects to the module even if its address was changed: tries the current
     * address first and otherwise searches the bus. Returns false when no
     * module, or more than one, is found. */
    bool locate();

    /* I2C address, stored in the module's flash. Changing it or restoring the
     * factory one restarts the module. Both fail if another device already
     * answers at the destination address. */
    bool changeAddress(uint8_t newAddress);
    bool readAddress(uint8_t &reportedAddress);
    bool usingStoredAddress(bool &stored);
    bool resetFactoryAddress();
    bool restart();

    bool busReady() const { return _busReady; }
    bool isConnected() const { return _verified; }
    uint8_t address() const { return _address; }
    const DevLabDDP::DeviceInfo &deviceInfo() const { return _info; }
    void printInfo(Print &out = Serial) const;

    DevLabDDP::Master &protocol() { return _ddp; }
    DevLab_I2C_Orchestrator &bus() { return _bus; }

private:
    bool verifyAfterRestart();

    bool readWord(uint8_t command, uint16_t &word);

    DevLab_I2C_Orchestrator _bus;
    DevLabDDP::Master _ddp;
    uint8_t _address;
    uint32_t _clock;
    bool _busReady = false;
    bool _verified = false;
    DevLabDDP::DeviceInfo _info;
};

#endif
