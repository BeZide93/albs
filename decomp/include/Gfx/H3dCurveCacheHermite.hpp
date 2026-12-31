#pragma once

#include "Types.hpp"

class AnimKeyCache;
class H3dCurveHermite128;
class H3dCurveHermite48;
class H3dCurveHermite64;
class H3dCurveStepLinear32;
class H3dCurveStepLinear64;
class H3dCurveUnifiedHermite32;
class H3dCurveUnifiedHermite48;
class H3dCurveUnifiedHermite96;
class H3dKeyHermite128;
class H3dKeyHermite48;
class H3dKeyHermite64;
class H3dKeyStepLinear32;
class H3dKeyStepLinear64;
class H3dKeyUnifiedHermite32;
class H3dKeyUnifiedHermite48;
class H3dKeyUnifiedHermite96;

// 0x20 bytes, as far as is known
class AnimKeyCache
{
public:
    bool setStepLinear32Mirrored(H3dCurveStepLinear32* curve, H3dKeyStepLinear32* key, f32 frameOffset, f32 frame); // 00678718
    bool setStepLinear32(H3dCurveStepLinear32* curve, H3dKeyStepLinear32* key, f32 frameOffset, f32 frame); // 0067B868
    bool setStepLinear64Mirrored(H3dCurveStepLinear64* curve, H3dKeyStepLinear64* key, f32 frameOffset, f32 frame); // 006788F8
    bool setStepLinear64(H3dCurveStepLinear64* curve, H3dKeyStepLinear64* key, f32 frameOffset, f32 frame); // 0067BA30
    bool setUnifiedHermite32Mirrored(H3dCurveUnifiedHermite32* curve, H3dKeyUnifiedHermite32* key, f32 frameOffset, f32 frame); // 00678A34
    bool setUnifiedHermite32(H3dCurveUnifiedHermite32* curve, H3dKeyUnifiedHermite32* key, f32 frameOffset, f32 frame); // 0067BB60
    bool setUnifiedHermite48Mirrored(H3dCurveUnifiedHermite48* curve, H3dKeyUnifiedHermite48* key, f32 frameOffset, f32 frame); // 00678C5C
    bool setUnifiedHermite48(H3dCurveUnifiedHermite48* curve, H3dKeyUnifiedHermite48* key, f32 frameOffset, f32 frame); // 0067BD88
    bool setUnifiedHermite96Mirrored(H3dCurveUnifiedHermite96* curve, H3dKeyUnifiedHermite96* key, f32 frameOffset, f32 frame); // 00678E40
    bool setUnifiedHermite96(H3dCurveUnifiedHermite96* curve, H3dKeyUnifiedHermite96* key, f32 frameOffset, f32 frame); // 0067BF6C
    bool setHermite48Mirrored(H3dCurveHermite48* curve, H3dKeyHermite48* key, f32 frameOffset, f32 frame); // 00678F84
    bool setHermite48(H3dCurveHermite48* curve, H3dKeyHermite48* key, f32 frameOffset, f32 frame); // 0067C0A8
    bool setHermite64Mirrored(H3dCurveHermite64* curve, H3dKeyHermite64* key, f32 frameOffset, f32 frame); // 006791A4
    bool setHermite64(H3dCurveHermite64* curve, H3dKeyHermite64* key, f32 frameOffset, f32 frame); // 0067C2C8
    bool setHermite128Mirrored(H3dCurveHermite128* curve, H3dKeyHermite128* key, f32 frameOffset, f32 frame); // 0067939C
    bool setHermite128(H3dCurveHermite128* curve, H3dKeyHermite128* key, f32 frameOffset, f32 frame); // 0067C4C0

    void* mKey; // 0
    s32 mLoop; // 4
    f32 mStartFrame; // 8
    f32 mEndFrame; // C
    f32 mCoefficients[4]; // 10
};

// Whole frames, a value of 16 bits and two slopes of 12 bits each, in 32nds.
// 0x6 bytes, as far as is known
class H3dKeyHermite48
{
public:
    u8 mFrame; // 0
    u8 mValueLow; // 1
    u8 mValueHigh; // 2
    u8 mInSlopeLow; // 3
    u8 mInSlopeHighOutSlopeLow; // 4
    s8 mOutSlopeHigh; // 5
};

// Frame in the lower 12 bits, value in the upper 20; the slopes are in 256ths.
// 0x8 bytes, as far as is known
class H3dKeyHermite64
{
public:
    u32 mFrameAndValue; // 0
    s16 mInSlope; // 4
    s16 mOutSlope; // 6
};
