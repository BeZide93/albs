#include "Resource/FileDevice.hpp"
#include "System/SafeString.hpp"

bool sead::FileDevice::tryIsExistFile(bool* outIsExisting, const sead::SafeString& path)
{
    if (!mIsPermitted || !outIsExisting) return false;
    return doIsExistFile(outIsExisting, path);
}
