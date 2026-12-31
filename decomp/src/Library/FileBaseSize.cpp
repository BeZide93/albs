#include "Library/FileBaseSize.hpp"

#include "Library/FileIo.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Types.hpp"

s32 nn::fs::FileBase::tryGetSize(s32* outSize)
{
    s32 size[3];
    s32 result = nn::fs::getFileSize((s32*)size, (void*)(mFile & ~1));
    if ((result & (s32)0x80000000) < 0) {
        mSize[0] = 0;
        mSize[1] = 0;
    } else {
        s32 sizeLow = size[0];
        s32 sizeHigh = size[1];
        mSize[0] = sizeLow;
        mSize[1] = sizeHigh;
        *outSize = sizeLow;
        outSize[1] = sizeHigh;
    }
    return result;
}
