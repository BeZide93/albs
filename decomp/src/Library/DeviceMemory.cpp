#include "Library/DeviceMemory.hpp"


void* nn::os::getDeviceMemoryAddress()
{
    return (void*)sDeviceMemoryAddress;
}
