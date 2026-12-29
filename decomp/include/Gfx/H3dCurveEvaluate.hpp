#pragma once

#include "Gfx/H3dCurve.hpp"
#include "Types.hpp"

class AnimKeyCache;
class CommandBlock;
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
struct S_00678718___4;
struct S_006788F8___4;
struct S_00678A34___4;
struct S_00678C5C___4;
struct S_00678E40___4;
struct S_00678F84___4;
struct S_006791A4___4;
struct S_0067939C___4;

// 0x8 bytes, as far as is known
class CommandBlock
{
public:
    CommandBlock(); // 00678708

    u32* mCommands; // 0
    s32 mCommandNum; // 4
};

// 0x4 bytes, as far as is known
struct S_00678718___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_006788F8___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00678A34___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00678C5C___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00678E40___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00678F84___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_006791A4___4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0067939C___4
{
    u8 unk0[0x4];
};

// Frame in the lower 12 bits, value in the upper 20.
// 0x4 bytes, as far as is known
class H3dKeyStepLinear32
{
public:
    u32 mFrameAndValue; // 0
};

// 0x24 bytes, as far as is known
class H3dCurveStepLinear32 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 006794E0
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067C5FC
    f32 evaluateStep(f32 frame); // 0067A510
    f32 evaluateLinear(f32 frame); // 0067A940

    H3dKeyStepLinear32* mKeys; // 20
};

// 0x8 bytes, as far as is known
class H3dKeyStepLinear64
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
};

// 0x24 bytes, as far as is known
class H3dCurveStepLinear64 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 006796F4
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067CBE0
    f32 evaluateStep(f32 frame); // 0067A5F0
    f32 evaluateLinear(f32 frame); // 0067AAB8

    H3dKeyStepLinear64* mKeys; // 20
};

// Whole frames, a value of 12 bits and one slope of 12 bits, in 32nds.
// 0x4 bytes, as far as is known
class H3dKeyUnifiedHermite32
{
public:
    u8 mFrame; // 0
    u8 mValueLow; // 1
    u8 mValueHighSlopeLow; // 2
    s8 mSlopeHigh; // 3
};

// 0x24 bytes, as far as is known
class H3dCurveUnifiedHermite32 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 006798D0
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067CFE0
    f32 evaluateStep(f32 frame); // 0067A69C
    f32 evaluateLinear(f32 frame); // 0067ABB4
    f32 evaluateHermite(f32 frame); // 0067B1D8

    H3dKeyUnifiedHermite32* mKeys; // 20
};

// 0x24 bytes, as far as is known
class H3dCurveUnifiedHermite48 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 00679AEC
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067D700
    f32 evaluateStep(f32 frame); // 0067A75C
    f32 evaluateLinear(f32 frame); // 0067AD1C
    f32 evaluateHermite(f32 frame); // 0067B35C
    H3dKeyUnifiedHermite48* findKey(f32 frame); // 0067D648

    H3dKeyUnifiedHermite48* mKeys; // 20
};

// One slope for both sides of the key.
// 0xc bytes, as far as is known
class H3dKeyUnifiedHermite96
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mSlope; // 8
};

// 0x24 bytes, as far as is known
class H3dCurveUnifiedHermite96 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 00679D10
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067DCE0
    f32 evaluateStep(f32 frame); // 0067A784
    f32 evaluateLinear(f32 frame); // 0067AE04
    f32 evaluateHermite(f32 frame); // 0067B458

    H3dKeyUnifiedHermite96* mKeys; // 20
};

// 0x24 bytes, as far as is known
class H3dCurveHermite48 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 00679EFC
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067E1FC
    f32 evaluateStep(f32 frame); // 0067A838
    f32 evaluateLinear(f32 frame); // 0067AF10
    f32 evaluateHermite(f32 frame); // 0067B558
    H3dKeyHermite48* findKey(f32 frame); // 0067E150

    H3dKeyHermite48* mKeys; // 20
};

// 0x24 bytes, as far as is known
class H3dCurveHermite64 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 0067A120
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067E914
    f32 evaluateStep(f32 frame); // 0067A868
    f32 evaluateLinear(f32 frame); // 0067B000
    f32 evaluateHermite(f32 frame); // 0067B678
    H3dKeyHermite64* findKey(f32 frame); // 0067E848

    H3dKeyHermite64* mKeys; // 20
};

// 0x10 bytes, as far as is known
class H3dKeyHermite128
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mInSlope; // 8
    f32 mOutSlope; // C
};

// 0x24 bytes, as far as is known
class H3dCurveHermite128 : public H3dCurve
{
public:
    bool advanceCache(AnimKeyCache* cache, f32 frame); // 0067A334
    void fillCache(AnimKeyCache* cache, f32 frame); // 0067EF3C
    f32 evaluateStep(f32 frame); // 0067A894
    f32 evaluateLinear(f32 frame); // 0067B0DC
    f32 evaluateHermite(f32 frame); // 0067B770

    H3dKeyHermite128* mKeys; // 20
};
