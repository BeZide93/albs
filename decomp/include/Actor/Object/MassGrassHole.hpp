#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class Animator;
class MassGrassHole;
struct S_MassGrassHole_654;

// 0x4 bytes, as far as is known
struct S_MassGrassHole_654
{
    s32 unk0; // 0
};

// Grass that hides a hole in the ground.
// 0x684 bytes
class MassGrassHole : public MassGrassBase
{
public:
    MassGrassHole();
    SEAD_RTTI_OVERRIDE(MassGrassHole, MassGrassBase);
    ~MassGrassHole(); // 002382C0
    virtual void postCalc(s32 result); // 00237940 v20
    virtual s32 getLightSlotIndex(ActorModel* model); // 00533D34 v2C
    virtual s32 getAction(ActionInfo* info); // 00533CD4 v4C
    virtual s32 startAction(ActionInfo* info); // 0023772C v50
    virtual void onUnitBreak(s32 index); // 002381B4 v6C
    void createHoleModels(); // 00237A7C
    void createUnits(); // 00237DA8

    sead::PtrArray<ActorModel> mHoleModels; // 64C
    Animator* mHoleAnimators[10]; // 658
    ActorHeap mHoleHeap; // 680
};
