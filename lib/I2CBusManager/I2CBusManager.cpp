#include <I2CBusManager.h>

bool I2CBusManager::isI2CDeviceAlive(uint8_t address) {
    Wire.beginTransmission(address);
    uint8_t error = Wire.endTransmission();

    return error == 0;
}