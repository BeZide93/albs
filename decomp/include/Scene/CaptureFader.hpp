#pragma once

#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CaptureFader;
class FaderDrawInfo;
struct S_003239D4;
struct S_C_006E0A24_0;
class WorldCapture;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_003239D4
{
    s32 unk0; // 0
};

// 0x7c bytes, as far as is known
struct S_C_006E0A24_0
{
    u8 unk0[0x74];
    s32 unk74; // 74
    s32 unk78; // 78
};

// Lets a picture of the old scene stand, and fades it out.
// 0x1f4 bytes, as far as is known
class CaptureFader : public FaderBase
{
public:
    CaptureFader(sead::TaskConstructArg* arg, const char* name) : FaderBase(arg, name) {}
    SEAD_RTTI_OVERRIDE(CaptureFader, FaderBase);
    ~CaptureFader(); // 00323B2C
    virtual void updateFade(); // 00231E50 v58
    virtual void onFadeChange(s32* change); // 003239D4 v5C
    virtual void startFade(); // 00323A70 v68
    virtual void drawFade(FaderDrawInfo* info); // 00323A80 v6C
    virtual void startFrame(); // 00323A64 v70
    virtual void loadResources(sead::Heap* heap); // 003239B8 v74
    virtual void convertCapture(); // 003239A0 v78

    WorldCapture* mCapture; // 1EC
    s8 mTiming; // 1F0
    u8 mCaptureKind; // 1F1
    bool mAllocatesTextures; // 1F2
    u8 unk1F3[0x1];
};
