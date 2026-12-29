#include "Gfx/TextureUnitCommands.hpp"

#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/TextureFilter.hpp"
#include "Gfx/TextureType.hpp"
#include "Library/Gfx/Scissor.hpp"
#include "Library/Gfx/SmallTextureUnit.hpp"
#include "Library/Gfx/Viewport.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32* nn::gr::Scissor::makeCommand(u32* command)
{
    s32 topValue;
    s32 endValue;
    s32 bottom = mY + mHeight - 1;
    s32 right = mX + mWidth - 1;
    *command = mIsEnabled ? 3 : 0;
    command[1] = (s32)(s32)0x802F0065;
    s32 left = mX;
    if (left < 0) {
        left = 0;
    } else {
        s32 bufferWidth = mBufferWidth;
        if (bufferWidth <= left) left = bufferWidth - 1;
    }
    s32 top = mY;
    if (top < 0) {
        topValue = 0;
    } else {
        s32 bufferHeight = mBufferHeight;
        if (bufferHeight <= top) top = bufferHeight - 1;
        topValue = top << 16;
    }
    command[2] = topValue | left;
    if (right < 0) {
        endValue = 0;
    } else {
        if (bottom < 0) bottom = 0;
        endValue = right | bottom << 16;
    }
    command[3] = endValue;
    return &command[4];
}

u32* nn::gr::TextureUnit::makeEnableCommand(u32* command, bool isDummyIncluded)
{
    if (isDummyIncluded) {
        *command = 0;
        command[1] = 0x200080;
        command[2] = 0;
        command[3] = 0;
        command = &command[4];
    }
    bool isEnabled = mUnits[0].mIsEnabled;
    s32 isUnit0Enabled = mType != cTextureType_Disabled ? 1 : 0;
    if (isEnabled) isEnabled = true;
    s32 bits = isUnit0Enabled | isEnabled << 1;
    bool isEnabled2 = mUnits[1].mIsEnabled;
    if (isEnabled2) isEnabled2 = true;
    s32 bits2 = bits | isEnabled2 << 2 | mProceduralTexCoord << 8;
    bool isProceduralEnabled = mIsProceduralEnabled;
    bool usesTexCoord1 = mUnits[1].mUsesTexCoord1;
    if (isProceduralEnabled) isProceduralEnabled = true;
    if (usesTexCoord1) usesTexCoord1 = true;
    *command = bits2 | isProceduralEnabled << 0xA | usesTexCoord1 << 0xD | 0x11000;
    command[1] = 0xF0080;
    return &command[2];
}

u32* nn::gr::TextureUnit::makeUnit0Command(u32* command, bool isEnableIncluded)
{
    u32* last;
    u32* next = command;
    if (isEnableIncluded) next = mParent->makeEnableCommand(command, true);
    s32 isShadow = 0;
    *next = field<s32>(this, 0x16) & 0xFFFFFF | mBorderColor[3] << 0x18;
    next[1] = 0xF0081;
    next[2] = ror(field<s32>(this, 0x4), 16);
    next[3] = 0xF0082;
    u32* parameters = &next[4];
    TextureType type = mType;
    s32 magFilterBit = mMagFilter << 1;
    TextureFilter minFilter = mMinFilter;
    if (type == cTextureType_Shadow || type == cTextureType_ShadowCube) isShadow = 1;
    *parameters = magFilterBit | (minFilter != cTextureFilter_Linear && minFilter != cTextureFilter_LinearMipmapNearest && minFilter != cTextureFilter_LinearMipmapLinear ? 0 : 1) << 2 | (mFormat == 0xC ? 2 : 0) << 4 | mWrapT << 8 | mWrapS << 0xC | isShadow << 0x14 | (minFilter == cTextureFilter_NearestMipmapLinear || minFilter == cTextureFilter_LinearMipmapLinear ? 1 : 0) << 0x18 | type << 0x1C;
    parameters[1] = 0xF0083;
    TextureFilter minFilter2 = mMinFilter;
    s32 lod = 0;
    if (minFilter2 != cTextureFilter_Linear && minFilter2 != cTextureFilter_Nearest) {
        f32 lodBias = mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 lodBiasValue = (lodBias + 16.0f) * 256.0f;
            if (!(0.0f > lodBiasValue)) {
                if (lodBiasValue < 8192.0f) {
                    if (lodBiasValue < 4096.0f) goto L5C;
                } else {
                    lodBiasValue = 8191.0f;
                }
                lod = toUInt(lodBiasValue - 4096.0f);
                goto L5F;
            }
            lodBiasValue = 0.0f;
        L5C:;
            lod = toUInt(lodBiasValue + 4096.0f);
        }
    L5F:;
        lod = lod | mMaxLod << 16 | mMinLod << 0x18;
    }
    parameters[2] = lod;
    parameters[3] = 0xF0084;
    u32* address = &parameters[4];
    TextureType type2 = mType;
    if (type2 == cTextureType_2D || type2 == cTextureType_Projection || type2 == cTextureType_Shadow) {
        *address = (u32)mAddress >> 3;
        address[1] = 0xF0085;
        last = &address[1];
    } else {
        if (type2 != cTextureType_Cube && type2 != cTextureType_ShadowCube) goto L92;
        *address = (u32)mCubeAddresses[0] >> 3;
        address[1] = 0xF0085;
        address[2] = (s32)0xE03FFFFF & (u32)mCubeAddresses[1] >> 3;
        address[3] = 0xF0086;
        address[4] = (s32)0xE03FFFFF & (u32)mCubeAddresses[2] >> 3;
        address[5] = 0xF0087;
        address[6] = (s32)0xE03FFFFF & (u32)mCubeAddresses[3] >> 3;
        address[7] = 0xF0088;
        address[8] = (s32)0xE03FFFFF & (u32)mCubeAddresses[4] >> 3;
        address[9] = 0xF0089;
        address[10] = (s32)0xE03FFFFF & (u32)mCubeAddresses[5] >> 3;
        last = &address[11];
        *last = 0xF008A;
    }
    address = &last[1];
L92:;
    *address = mFormat;
    address[1] = 0xF008E;
    return &address[2];
}

u32* nn::gr::SmallTextureUnit::makeUnit1Command(u32* command, bool isEnableIncluded)
{
    u32* addressCommands;
    u32* next = command;
    if (isEnableIncluded) next = mParent->makeEnableCommand(command, true);
    *next = field<s32>(this, 0x16) & 0xFFFFFF | mBorderColor[3] << 0x18;
    next[1] = 0xF0091;
    next[2] = ror(field<s32>(this, 0x4), 16);
    next[3] = 0xF0092;
    TextureFilter minFilter = mMinFilter;
    next[4] = mMagFilter << 1 | (minFilter != cTextureFilter_Linear && minFilter != cTextureFilter_LinearMipmapNearest && minFilter != cTextureFilter_LinearMipmapLinear ? 0 : 1) << 2 | (mFormat == 0xC ? 2 : 0) << 4 | mWrapT << 8 | mWrapS << 0xC | (minFilter == cTextureFilter_NearestMipmapLinear || minFilter == cTextureFilter_LinearMipmapLinear ? 1 : 0) << 0x18;
    s32 lod = 0;
    next[5] = 0xF0093;
    u32* lodCommands = &next[6];
    TextureFilter minFilter2 = mMinFilter;
    if (minFilter2 == cTextureFilter_Linear || minFilter2 == cTextureFilter_Nearest) {
        *lodCommands = lod;
        lodCommands[1] = 0xF0094;
        addressCommands = &lodCommands[2];
    } else {
        f32 lodBias = mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 lodBiasValue = (lodBias + 16.0f) * 256.0f;
            if (!(0.0f > lodBiasValue)) {
                if (lodBiasValue < 8192.0f) {
                    if (lodBiasValue < 4096.0f) goto L55;
                } else {
                    lodBiasValue = 8191.0f;
                }
                lod = toUInt(lodBiasValue - 4096.0f);
                goto L58;
            }
            lodBiasValue = 0.0f;
        L55:;
            lod = toUInt(lodBiasValue + 4096.0f);
        }
    L58:;
        *lodCommands = lod | mMaxLod << 16 | mMinLod << 0x18;
        lodCommands[1] = 0xF0094;
        addressCommands = &lodCommands[2];
    }
    *addressCommands = (u32)mAddress >> 3;
    addressCommands[1] = 0xF0095;
    addressCommands[2] = mFormat;
    addressCommands[3] = 0xF0096;
    return &addressCommands[4];
}

u32* nn::gr::TextureUnit::makeFullCommand(u32* command, bool isEnableIncluded)
{
    return mUnits[1].makeUnit2Command(mUnits[0].makeUnit1Command(makeUnit0Command(makeEnableCommand(command, isEnableIncluded), false), false), false);
}

u32* nn::gr::SmallTextureUnit::makeUnit2Command(u32* command, bool isEnableIncluded)
{
    u32* addressCommands;
    u32* next = command;
    if (isEnableIncluded) next = mParent->makeEnableCommand(command, true);
    *next = field<s32>(this, 0x16) & 0xFFFFFF | mBorderColor[3] << 0x18;
    next[1] = 0xF0099;
    next[2] = ror(field<s32>(this, 0x4), 16);
    next[3] = 0xF009A;
    TextureFilter minFilter = mMinFilter;
    next[4] = mMagFilter << 1 | (minFilter != cTextureFilter_Linear && minFilter != cTextureFilter_LinearMipmapNearest && minFilter != cTextureFilter_LinearMipmapLinear ? 0 : 1) << 2 | (mFormat == 0xC ? 2 : 0) << 4 | mWrapT << 8 | mWrapS << 0xC | (minFilter == cTextureFilter_NearestMipmapLinear || minFilter == cTextureFilter_LinearMipmapLinear ? 1 : 0) << 0x18;
    s32 lod = 0;
    next[5] = 0xF009B;
    u32* lodCommands = &next[6];
    TextureFilter minFilter2 = mMinFilter;
    if (minFilter2 == cTextureFilter_Linear || minFilter2 == cTextureFilter_Nearest) {
        *lodCommands = lod;
        lodCommands[1] = 0xF009C;
        addressCommands = &lodCommands[2];
    } else {
        f32 lodBias = mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 lodBiasValue = (lodBias + 16.0f) * 256.0f;
            if (!(0.0f > lodBiasValue)) {
                if (lodBiasValue < 8192.0f) {
                    if (lodBiasValue < 4096.0f) goto L55;
                } else {
                    lodBiasValue = 8191.0f;
                }
                lod = toUInt(lodBiasValue - 4096.0f);
                goto L58;
            }
            lodBiasValue = 0.0f;
        L55:;
            lod = toUInt(lodBiasValue + 4096.0f);
        }
    L58:;
        *lodCommands = lod | mMaxLod << 16 | mMinLod << 0x18;
        lodCommands[1] = 0xF009C;
        addressCommands = &lodCommands[2];
    }
    *addressCommands = (u32)mAddress >> 3;
    addressCommands[1] = 0xF009D;
    addressCommands[2] = mFormat;
    addressCommands[3] = 0xF009E;
    return &addressCommands[4];
}

u32* nn::gr::Combiner::makeCommand(u32* command)
{
    s32 index = 0;
    do {
        s32 offset = index * 3;
        index++;
        s32 stage = (s32)((u8*)this + offset * 8);
        *command = field<u8>(stage, 0x4) | field<u8>(stage, 0x5) << 4 | field<u8>(stage, 0x6) << 8 | field<u8>(stage, 0xD) << 16 | field<u8>(stage, 0xE) << 0x14 | field<u8>(stage, 0xF) << 0x18;
        command[1] = field<u16>(stage, 0x16) | (s32)0x804F0000;
        command[2] = field<u8>(stage, 0x1) | field<u8>(stage, 0x2) << 4 | field<u8>(stage, 0x3) << 8 | field<u8>(stage, 0xA) << 0xC | field<u8>(stage, 0xB) << 16 | field<u8>(stage, 0xC) << 0x14;
        command[3] = field<u8>(stage, 0x0) | field<u8>(stage, 0x9) << 16;
        command[4] = field<s32>(stage, 0x12) & 0xFFFFFF | field<u8>(stage, 0x15) << 0x18;
        command[5] = field<u8>(stage, 0x7) | field<u8>(stage, 0x10) << 16;
        command = &command[6];
    } while ((u32)index < 6);
    *command = field<u8>(this, 0x20) << 8 | field<u8>(this, 0x29) << 0xC | (field<u8>(this, 0x38) << 9 | field<u8>(this, 0x41) << 0xD) | (field<u8>(this, 0x50) << 0xA | field<u8>(this, 0x59) << 0xE) | (field<u8>(this, 0x68) << 0xB | field<u8>(this, 0x71) << 0xF);
    command[1] = 0x200E0;
    command[2] = field<s32>(this, 0x90) & 0xFFFFFF | mBufferColor[3] << 0x18;
    command[3] = 0xF00FD;
    return &command[4];
}

u32* nn::gr::Viewport::makeCommand(u32* command)
{
    s32 halfWidthValue;
    s32 inverseWidthMantissa;
    s32 inverseWidth;
    s32 halfHeightValue;
    s32 inverseHeightMantissa;
    s32 inverseHeight;
    s32 width = mWidth;
    s32 halfWidthBits = bits((f32)(u32)width * 0.5f);
    s32 halfWidthExponent = halfWidthBits & 0x7FFFFFFF;
    if (halfWidthExponent != 0) {
        halfWidthExponent = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
        if (halfWidthExponent < 0) {
            halfWidthValue = (u32)halfWidthBits >> 0x1F << 0x17;
            goto L16;
        }
    }
    halfWidthValue = (u32)(halfWidthBits << 9) >> 16 | halfWidthExponent << 16 | (u32)halfWidthBits >> 0x1F << 0x17;
L16:;
    s32 inverseWidthBits = bits(2.0f / (f32)(u32)width);
    s32 inverseWidthExponent = inverseWidthBits & 0x7FFFFFFF;
    if (inverseWidthExponent == 0) {
        inverseWidthMantissa = inverseWidthBits & 0x7FFFFF;
    } else {
        inverseWidthExponent = (s32)((u32)(inverseWidthBits << 1) >> 0x18) - 64;
        inverseWidthMantissa = inverseWidthBits & 0x7FFFFF;
        if (inverseWidthExponent < 0) {
            inverseWidth = (u32)inverseWidthBits >> 0x1F << 0x1E;
            goto L2B;
        }
    }
    inverseWidth = inverseWidthMantissa | inverseWidthExponent << 0x17 | (u32)inverseWidthBits >> 0x1F << 0x1E;
L2B:;
    s32 inverseWidthValue = inverseWidth << 1;
    s32 height = mHeight;
    s32 halfHeightBits = bits((f32)(u32)height * 0.5f);
    s32 halfHeightExponent = halfHeightBits & 0x7FFFFFFF;
    if (halfHeightExponent != 0) {
        halfHeightExponent = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
        if (halfHeightExponent < 0) {
            halfHeightValue = (u32)halfHeightBits >> 0x1F << 0x17;
            goto L3F;
        }
    }
    halfHeightValue = (u32)(halfHeightBits << 9) >> 16 | halfHeightExponent << 16 | (u32)halfHeightBits >> 0x1F << 0x17;
L3F:;
    s32 inverseHeightBits = bits(2.0f / (f32)(u32)height);
    s32 inverseHeightExponent = inverseHeightBits & 0x7FFFFFFF;
    if (inverseHeightExponent == 0) {
        inverseHeightMantissa = inverseHeightBits & 0x7FFFFF;
    } else {
        inverseHeightExponent = (s32)((u32)(inverseHeightBits << 1) >> 0x18) - 64;
        inverseHeightMantissa = inverseHeightBits & 0x7FFFFF;
        if (inverseHeightExponent < 0) {
            inverseHeight = (u32)inverseHeightBits >> 0x1F << 0x1E;
            goto L53;
        }
    }
    inverseHeight = inverseHeightMantissa | inverseHeightExponent << 0x17 | (u32)inverseHeightBits >> 0x1F << 0x1E;
L53:;
    *command = halfWidthValue;
    command[1] = 0x70041;
    command[2] = inverseWidthValue;
    command[3] = 0xF0042;
    command[4] = halfHeightValue;
    command[5] = 0x70041 | 0xF0042 >> 0x12;
    command[6] = inverseHeight << 1;
    command[7] = 0xF0044;
    command[8] = mX | mY << 16;
    command[9] = 0xF0068;
    return &command[10];
}
