#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Types.hpp"

bool sead::FileDevice::tryClose(sead::FileHandle* handle)
{
    bool isPermitted = mIsPermitted;
    if (isPermitted) {
        if (!handle) {
            isPermitted = false;
        } else {
            isPermitted = doIsMatchDevice(handle);
            if (isPermitted) {
                isPermitted = doClose(handle);
                if (isPermitted) {
                    handle->mDevice = NULL;
                    handle->mOriginalDevice = NULL;
                }
            }
        }
    }
    return isPermitted;
}
