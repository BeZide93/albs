#pragma once

#include "Gfx/MosaicCapture.hpp"
#include "Scene/FaderBase.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FaderDrawInfo;
class MosaicCapture;
class MosaicFader;
struct S_003AEEB4;
struct S_C_006E904C_0;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_003AEEB4
{
    s32 unk0; // 0
};

// 0x78 bytes, as far as is known
struct S_C_006E904C_0
{
    u8 unk0[0x74];
    s32 unk74; // 74
};

// The old picture dissolves into a mosaic, the new one comes out of a mosaic.
// 0x1f0 bytes, as far as is known
class MosaicFader : public FaderBase
{
public:
    SEAD_RTTI_OVERRIDE(MosaicFader, FaderBase);
    MosaicFader(sead::TaskConstructArg* arg) : FaderBase(arg, sead::SafeString("MosaicFader").cstr()) { mCapture = new MosaicCapture; } // 003AF0E4
    ~MosaicFader(); // 003AF184
    virtual void pauseCalc(bool isPaused); // 003AF0E0 v10
    virtual void updateFade(); // 003AF0BC v58
    virtual void onFadeChange(s32* change); // 003AEEB4 v5C
    virtual bool isCovering(); // 0055F1A8 v64
    virtual void startFade(); // 003AEF6C v68
    virtual void drawFade(FaderDrawInfo* info); // 003AEF7C v6C
    virtual void startFrame(); // 002FE724 v70
    virtual void waitForMosaic(); // 003AEEB0 v74

    MosaicCapture* mCapture; // 1EC
};
