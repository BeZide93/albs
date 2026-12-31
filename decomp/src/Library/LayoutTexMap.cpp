#include "Library/LayoutTexMap.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006A8850[];
extern s32 data_006A8858;
extern s32 data_006A885C;
extern s32 data_006A8860;

void nw::lyt::TexMap::setWrapMode(s32 wrapS, s32 wrapT)
{
    mFlags = (wrapS & 3 | mFlags & ~3) & ~0xC | 0xC & wrapT << 2;
    updateValues();
}

void nw::lyt::TexMap::updateValues()
{
    s32 wrapModes[4];
    s32 filters[2];
    s32 paramValue;
    s32 mipFilter;
    s32 hardwareFormat;
    switch (mFlags << 16 >> 0x18) {
    case 0:
        hardwareFormat = 7;
        break;
    case 1:
        hardwareFormat = 8;
        break;
    case 2:
        hardwareFormat = 9;
        break;
    case 3:
        hardwareFormat = 5;
        break;
    case 4:
        hardwareFormat = 6;
        break;
    case 5:
        hardwareFormat = 3;
        break;
    case 6:
        hardwareFormat = 1;
        break;
    case 7:
        hardwareFormat = 2;
        break;
    case 8:
        hardwareFormat = 4;
        break;
    case 9:
        hardwareFormat = 0;
        break;
    case 10:
        hardwareFormat = 0xC;
        break;
    case 11:
        hardwareFormat = 0xD;
        break;
    case 18:
        hardwareFormat = 0xA;
        break;
    case 19:
        hardwareFormat = 0xB;
        break;
    case 12: case 13: case 14: case 15: case 16: case 17: default:
        goto L38;
    }
    mHardwareFormat = hardwareFormat;
L38:;
    copy<2>(filters, (void*)data_006A8850);
    s32 v2 = data_006A8858;
    s32 v3 = data_006A8860;
    wrapModes[1] = data_006A885C;
    wrapModes[0] = v2;
    wrapModes[2] = v3;
    u32 flags = mFlags;
    s32 size = field<s32>(this, 0x10);
    if ((s32)(flags & 0x30000) == 0) {
        mSizeValue = ror(size, 16);
        s32 minFilter = field<s32>(filters, ((flags & 0x70) >> 2));
        s32 v6 = minFilter;
        s32 v7 = 2;
        s32 param = flags << 0x18 >> 0x1F << 1 | (minFilter != 3 && minFilter != 4 && minFilter != 5 ? 0 : 1) << 2 | (mHardwareFormat == 0xC ? 2 : 0) << 4;
        s32 wrapS = wrapModes[(flags & 3)];
        s32 wrapT = wrapModes[(flags << 0x1C >> 0x1E)];
        if (v6 != v7) {
            v6 = minFilter;
            v7 = 5;
        }
        paramValue = param | wrapT << 8 | wrapS << 0xC;
        if (v6 != v7) goto L63;
    } else {
        mSizeValue = size;
        s32 minFilter2 = field<s32>(filters, ((flags & 0x70) >> 2));
        s32 v11 = minFilter2;
        s32 v12 = 2;
        s32 param2 = flags << 0x18 >> 0x1F << 1 | (minFilter2 != 3 && minFilter2 != 4 && minFilter2 != 5 ? 0 : 1) << 2 | (mHardwareFormat == 0xC ? 2 : 0) << 4;
        s32 wrapS2 = wrapModes[(flags & 3)];
        if (v11 != v12) {
            v11 = minFilter2;
            v12 = 5;
        }
        paramValue = param2 | wrapS2 << 8 | wrapModes[(flags << 0x1C >> 0x1E)] << 0xC;
        if (v11 != v12) goto L63;
    }
    mipFilter = 1;
    goto L83;
L63:;
    mipFilter = 0;
L83:;
    mParamValue = paramValue | mipFilter << 0x18;
}

void nw::lyt::TexMap::set(nw::lyt::TextureInfo* texture)
{
    if (!texture) return;
    mTexture = texture->mTexture;
    mWidth = texture->mWidth;
    mHeight = texture->mHeight;
    field<u8>(this, 0x9) = texture->mFormat;
    mFlags = 0x30000 & texture->unk9 << 16 | mFlags & ~0x30000;
    mAddress = texture->mAddress;
    mBufferWidth = texture->mBufferWidth;
    mBufferHeight = texture->mBufferHeight;
    updateValues();
}

void nw::lyt::TexMap::setFilter(s32 minFilter, s32 magFilter)
{
    mFlags = (0x70 & minFilter << 4 | mFlags & ~0x70) & ~128 | 128 & magFilter << 7;
    updateValues();
}

nw::lyt::TexMap::TexMap()
{
    field<u8>(this, 0x9) = 0x19;
    u32 flags = mFlags;
    mTexture = 0;
    mWidth = 0;
    mHeight = 0;
    mAddress = 0;
    mBufferWidth = 0;
    mBufferHeight = 0;
    mFlags = flags & (-0x30080) | 0x90;
    updateValues();
}
