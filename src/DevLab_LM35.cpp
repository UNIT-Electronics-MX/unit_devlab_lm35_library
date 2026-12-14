#include "DevLab_LM35.h"

namespace {
/* DDP sensor-data extension of the LM35 firmware (see firmware/src/lm35.h).
 * CMD_READ_ADC0 (0x60, uint16 LE) comes from DevLabDDPProtocol.h. */
constexpr uint8_t CMD_LM35_READ_TEMP = 0x80U; /* int16 LE, 0.01 degC; 0x8000 = failed */
constexpr uint8_t CMD_LM35_READ_MV = 0x81U;   /* uint16 LE, mV; 0xFFFF = failed */
constexpr uint16_t TEMP_INVALID = 0x8000U;
constexpr uint16_t WORD_INVALID = 0xFFFFU;
/* Each read runs 1 dummy + 16 averaged conversions (about 0.4 ms). */
constexpr uint16_t RESPONSE_DELAY_MS = 5U;
}

bool DevLab_LM35::begin() {
    _verified = false;
    _bus.setClock(_clock);
    _busReady = _bus.begin();
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

bool DevLab_LM35::begin(uint8_t sdaPin, uint8_t sclPin, uint32_t clock) {
    _verified = false;
    _clock = clock;
    _bus.setClock(_clock);
    _busReady = _bus.begin(sdaPin, sclPin);
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

bool DevLab_LM35::beginRecovered(uint8_t sdaPin, uint8_t sclPin, uint32_t timeoutUs, bool restart) {
    _verified = false;
    _bus.setClock(_clock);
    _busReady = _bus.beginRecovered(sdaPin, sclPin, timeoutUs, restart);
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

void DevLab_LM35::printInfo(Print &out) const {
    DevLabDDP::printDeviceInfo(out, _address, _info, _ddp.expectedDeviceId());
}

bool DevLab_LM35::readWord(uint8_t command, uint16_t &word) {
    uint8_t bytes[2];
    if (!_verified || !_ddp.readCommand(_address, command, bytes, 2U, RESPONSE_DELAY_MS)) return false;
    word = (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
    return true;
}

bool DevLab_LM35::readCentiCelsius(int16_t &centi) {
    uint16_t word;
    if (!readWord(CMD_LM35_READ_TEMP, word) || word == TEMP_INVALID) return false;
    centi = (int16_t)word;
    return true;
}

bool DevLab_LM35::readCelsius(float &celsius) {
    int16_t centi;
    if (!readCentiCelsius(centi)) return false;
    celsius = (float)centi / 100.0f;
    return true;
}

bool DevLab_LM35::readMilliVolts(uint16_t &milliVolts) {
    uint16_t word;
    if (!readWord(CMD_LM35_READ_MV, word) || word == WORD_INVALID) return false;
    milliVolts = word;
    return true;
}

bool DevLab_LM35::readRaw(uint16_t &raw) {
    uint16_t word;
    if (!readWord(CMD_READ_ADC0, word) || word == WORD_INVALID) return false;
    raw = word & 0x0FFFU;
    return true;
}

bool DevLab_LM35::connect(uint8_t address) {
    _verified = false;
    DevLabDDP::DeviceInfo info;
    if (!_busReady || !_ddp.matchesExpectedDevice(address, &info)) return false;
    _address = address;
    _info = info;
    return (_verified = true);
}

uint8_t DevLab_LM35::findDevices(uint8_t *list, uint8_t maxCount) {
    uint8_t count = 0U;
    if (!_busReady) return count;
    for (uint8_t address = 0x08U; address <= 0x77U && count < maxCount; ++address) {
        if (_bus.ping(address) && _ddp.matchesExpectedDevice(address)) list[count++] = address;
    }
    return count;
}

bool DevLab_LM35::locate() {
    if (connect(_address)) return true;

    /* Adopt a module found on the bus only when there is no ambiguity. */
    uint8_t found[2];
    return findDevices(found, 2U) == 1U && connect(found[0]);
}

/* The module reboots after an address change, a factory reset or a restart. */
static constexpr uint16_t RESTART_MS = 300U;

bool DevLab_LM35::verifyAfterRestart() {
    delay(RESTART_MS);
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

bool DevLab_LM35::changeAddress(uint8_t newAddress) {
    if (!_verified) return false;
    if (newAddress == _address) return true;
    if (!_ddp.setI2cAddress(_address, newAddress)) return false;
    _address = newAddress;
    return true;
}

bool DevLab_LM35::readAddress(uint8_t &reportedAddress) {
    return _verified && _ddp.getI2cAddress(_address, reportedAddress);
}

bool DevLab_LM35::usingStoredAddress(bool &stored) {
    uint8_t value = 0U;
    if (!_verified || !_ddp.readCommand(_address, CMD_GET_I2C_STATUS, &value, 1U)) return false;
    stored = value != 0U;
    return true;
}

bool DevLab_LM35::resetFactoryAddress() {
    if (!_verified) return false;
    if (_address != DEFAULT_ADDRESS && _ddp.ping(DEFAULT_ADDRESS)) return false;

    /* The delay covers the flash write. */
    uint8_t response = 0U;
    if (!_ddp.readCommand(_address, CMD_RESET_FACTORY, &response, 1U, 50U) ||
        (response & 0x0FU) != RESP_FACTORY_RESET) return false;

    /* The module keeps answering at the old address until it restarts. */
    if (!_ddp.reset(_address)) return false;
    _address = DEFAULT_ADDRESS;
    return verifyAfterRestart();
}

bool DevLab_LM35::restart() {
    return _verified && _ddp.reset(_address) && verifyAfterRestart();
}
