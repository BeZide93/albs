#pragma once

#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/RenderEnvironment.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CollisionShapeSphere;
class EffectLight;
class LightSet;
class ModelResource;
namespace nw { namespace eft { class EmitterSet; } }
namespace sead { class Color4f; }
namespace sead { class Heap; }

// 0xfac bytes, as far as is known
class LightMgr
{
public:
    LightMgr(); // 0016C9B0
    void swapBuffers(); // 0016B6A4
    void endFrame(); // 0016AA24
    void calc(sead::Matrix34f* leftView, sead::Matrix34f* rightView); // 0016AAAC
    static void createInstance(sead::Heap* heap); // 0016B550
    void updateFrontLights(sead::Matrix34f* leftView, sead::Matrix34f* rightView); // 0016B990
    void updateFrontLights(sead::Matrix34f* view); // 0016C058
    bool darkenEffect(sead::Color4f* color, sead::Vector3f* position, nw::eft::EmitterSet* emitterSet); // 0016C0FC
    void lightEffect(sead::Color4f* color, sead::Vector3f* position, nw::eft::EmitterSet* emitterSet); // 0016BCBC
    void copyCommands(s32 a1); // 0016BC34
    void exitCourse(); // 0016A910
    void prepareCourse(); // 0016B438
    void loadCommon(); // 0016AF1C
    void prepareStage(); // 0016B1B8
    void startStageTransition(); // 0016B6F4
    void disable(); // 0016C704
    void exitStage(bool keepsLights); // 0016C710
    bool setLightSet(s32 slotIndex, s32 envIndex, const sead::SafeString& name, sead::Color4f* color); // 0016B110
    bool setDarkLights(const sead::SafeString& name, s32 envIndex); // 0016C494
    ModelResource* loadResource(const sead::SafeString& name); // 0016B2E4
    LightSet* findOrLoadLightSet(const sead::SafeString& name); // 0016C588
    bool addTransition(s16 envIndex); // 0016A91C
    bool startEnvironment(s32 room, s32 envIndex); // 0016B444
    void changeEnvironment(s32 envIndex, f32 frameNum); // 0016B5B8
    void applyPlayerLights(); // 0016B8DC
    void addLitNum(s32 num, s32 room); // 0016BAF8
    s32 getMainSlotIndex(); // 00522E00
    void setLightDirection(s32 slotIndex, sead::Vector3f* direction); // 0016C524
    void setSecondLightDirection(s32 slotIndex, sead::Vector3f* direction); // 0016C42C
    bool needsLightLuts(s32 slotIndex); // 0016B658
    void setLightPosition(s32 slotIndex, s32 lightIndex, sead::Vector3f* position); // 0016B0E4
    void lightEmitterSet(nw::eft::EmitterSet* emitterSet); // 0016C004
    void darkenEmitterSet(nw::eft::EmitterSet* emitterSet); // 0016C3C8
    s32 getMainSlotIndex(s32 room); // 00522D28
    s32 getSlot3Index(s32 room); // 00522C70
    s32 getSlot3Index(); // 00522DDC
    bool getKandelaarLight(CollisionShapeSphere* outSphere); // 00522BE4

    LightMgr* unk0; // 0
    sead::Matrix34f* unk4; // 4
    u8 unk8[0x8];
    RenderEnvironment mEnvironment; // 10
    u8 unk78[0x4];
    sead::PtrArrayImpl mLightSets; // 7C
    void* mFreeLightSets; // 88
    void* mLightSetWork; // 8C
    sead::PtrArrayImpl mTransitions; // 90
    LightTransition* mFreeTransitions; // 9C
    void* mTransitionWork; // A0
    s32 unkA4; // A4
    s32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
    u8 unkB8[0x1cc];
    LightSlot mSlots[51]; // 284
    LightSlot mPreviousSlots[6]; // DAC
    u8 unkEFC[0x38];
    LightTransition mCommonTransition; // F34
    LightSet* mCommonLightSet; // F6C
    LightSet* mCrossLightSet; // F70
    LightTransition* mTransition; // F74
    s32 mLitNum; // F78
    sead::Vector3f mEffectLightParams; // F7C
    f32 mMainLightFacing; // F88
    sead::Heap* mHeaps[2]; // F8C
    u8 mHeapIndex; // F94
    s8 mAppliedRoom; // F95
    u8 unkF96[0x2];
    LightTransition* mAppliedTransition; // F98
    EffectLight* mEffectLight; // F9C
    EffectLight* mSecondEffectLight; // FA0
    bool mIsAllForced; // FA4
    s8 mRoom; // FA5
    bool mIsEffectLightOff; // FA6
    bool mIsDisabled; // FA7
    bool mIsStopped; // FA8
    bool mIsJumpingToPlayer; // FA9
    bool mIsBlendingToPlayer; // FAA
    bool mIsUpdated; // FAB
};
