#include "Gfx/DirectTextureCtr.hpp"

#include "Gfx/TextureCtr.hpp"
#include "Types.hpp"

sead::DirectTextureCtr* sead::DirectTextureCtr::getDirectTexture()
{
    sead::TextureCtr::getDirectTexture();
    return this;
}

sead::DirectTextureCtr::DirectTextureCtr()
{
    mWidth = 1;
    mAddress = 0;
    mHeight = 1;
    mFormat = 0;
    mMaxLod = 0;
}

s32 sead::DirectTextureCtr::getFormat()
{
    return mFormat;
}

s32 sead::DirectTextureCtr::getMaxLod()
{
    return mMaxLod;
}

u32 sead::DirectTextureCtr::getAddress()
{
    return mAddress;
}

s32 sead::DirectTextureCtr::getWidth()
{
    return mWidth;
}

s32 sead::DirectTextureCtr::getHeight()
{
    return mHeight;
}
