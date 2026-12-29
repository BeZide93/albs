#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Types.hpp"

sead::FileHandle::~FileHandle()
{
    if (mOriginalDevice != NULL) mOriginalDevice->tryClose(this);
}
