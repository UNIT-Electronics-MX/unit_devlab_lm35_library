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
