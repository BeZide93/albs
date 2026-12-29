#pragma once

#include "Gfx/GraphicsContext.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Animator;
class FaderDrawInfo;
class LoadingFaderBattleOut;
struct S_003BC614;
struct S_C_006E9EC4_1EC;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// 0x51 bytes, as far as is known
struct S_C_006E9EC4_1EC
{
    u8 unk0[0x50];
    u8 unk50; // 50
};

// 0x4 bytes, as far as is known
struct S_003BC614
{
    s32 unk0; // 0
};

// The way out of a Shadow Link battle: the captured picture breaks up while the stage is loading.
// 0x2fc bytes
class LoadingFaderBattleOut : public CapFaderUraOmote
{
public:
    SEAD_RTTI_OVERRIDE(LoadingFaderBattleOut, CapFaderUraOmote);
    LoadingFaderBattleOut(sead::TaskConstructArg* arg); // 003BC894
    ~LoadingFaderBattleOut(); // 003BC8F4
    virtual void startFade(); // 003BC604 v68
    virtual void drawFade(FaderDrawInfo* info); // 003BC77C v6C
    virtual void loadResources(sead::Heap* heap); // 003BC468 v74
    virtual void updateCapture(); // 003BC5B4 v7C
    virtual void onCaptureFadeChange(s32* change); // 003BC614 v80

    sead::GraphicsContext mGraphicsContext; // 210
    Animator* mMaterialAnimator; // 2F8
};
