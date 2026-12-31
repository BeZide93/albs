#include "Library/FontTextureObject.hpp"

#include "Effect/Emitter.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::font::TextureObject::set(s32 name, void* image, s32 format, u16 width, u16 height, u16 sheetCount, u32 sheetSize, bool isInterpolated)
{
    s32 imageAddress;
    mName = name;
    if (!image) {
        imageAddress = 0;
    } else {
        imageAddress = (u32)nngxGetPhysicalAddr(image) >> 3;
    }
    mFormat = format;
    mImageAddress = imageAddress;
    mSheetSize = sheetSize >> 3;
    mWidth = width;
    mHeight = height;
    mSheetCount = sheetCount;
    unkF = isInterpolated;
}
