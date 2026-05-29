#include "device_driver.h"

DeviceDriver::DeviceDriver(FlashMemoryDevice *hardware) : m_hardware(hardware)
{}

int DeviceDriver::read(long address)
{
    unsigned char first = m_hardware->read(address);
    for (int i = 1; i < 5; i++) {
        if (m_hardware->read(address) != first) {
            throw ReadFailException();
        }
    }
    return (int)first;
}

void DeviceDriver::write(long address, int data)
{
    // TODO: implement this method
    m_hardware->write(address, (unsigned char)data);
}
