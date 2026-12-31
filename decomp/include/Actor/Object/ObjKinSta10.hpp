#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjKinSta10_40C.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class ObjKinSta10;
struct S_00193A04;
struct S_ObjKinSta10_420;
struct S_ObjKinSta10_42C;
struct S_ObjKinSta10_42C_0;
struct S_ObjKinSta10_438;
struct S_ObjKinSta10_440;

// 0x4 bytes, as far as is known
struct S_ObjKinSta10_420
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_ObjKinSta10_42C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_ObjKinSta10_440
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjKinSta10_42C
{
    S_ObjKinSta10_42C_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjKinSta10_438
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x50 bytes, as far as is known
struct S_00193A04
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// Ten small Maiamai as one object, for when they become a big one.
// 0x45c bytes
class ObjKinSta10 : public Actor, public ObjKinSta10_40C
{
public:
    enum State {
        cState_Wait = 0,
        cState_Erase = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjKinSta10, Actor);
    ObjKinSta10(ActorParam* param); // 00193A04
    ~ObjKinSta10(); // 00194034
    virtual void calc(); // 00193880 v1C
    void updateModel(); // 00193918
    void enterWait(); // 0019385C
    void executeWait(); // 00193A00
    void enterErase(); // 00193874
    void executeErase(); // 00193858
    static void create(sead::Vector3f* position, s32 ownerId); // 00193988

    ContactListenerDelegate mListenerDelegate; // 410
    StateMachine<ObjKinSta10> mStateMachine; // 420
    Animator* mAnimator; // 444
    s32 unk448; // 448
    Timer mTimer; // 44C
    ActorModel* mModel; // 458
};
