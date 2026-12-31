#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class AreaThunder;
struct S_AreaThunder_40C;

// 0x4 bytes, as far as is known
struct S_AreaThunder_40C
{
    u8 unk0[0x4];
};

// Lightning: flag 0 is on during a flash, and a material of the dungeon's map lights up.
// 0x448 bytes
class AreaThunder : public Actor
{
public:
    enum State {
        cState_Off = 0,
        cState_On = 1,
    };

    SEAD_RTTI_OVERRIDE(AreaThunder, Actor);
    AreaThunder(ActorParam* param); // 00151B98
    ~AreaThunder(); // 00152040
    virtual void postCalc(s32 result); // 00151870 v20
    void enterOff(); // 00151AEC
    void executeOff(); // 00151B70
    void enterOn(); // 00151788
    void executeOn(); // 00151B48

    StateMachine<AreaThunder> mStateMachine; // 40C
    s32 mTimer; // 430
    ActorModel* mMapModel; // 434
    s32 mMaterial; // 438
    s32 mMaterialKind; // 43C
    f32 mBrightness; // 440
    f32 mTargetBrightness; // 444
};

extern f32* sThunderBrightness[4];
