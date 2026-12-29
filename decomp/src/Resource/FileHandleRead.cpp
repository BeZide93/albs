#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Types.hpp"

u32 sead::FileHandle::read(u8* buffer, u32 size)
{
    u32 readSize;
    s32 result;
    sead::FileDevice* device = mDevice;
    if (!device) {
        result = 0;
    } else {
        readSize = 0;
        device->tryRead(&readSize, this, buffer, size);
        result = readSize;
    }
    return result;
}
