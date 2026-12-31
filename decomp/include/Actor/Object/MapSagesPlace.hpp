#pragma once

#include "Actor/Object/MapFixed.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AnimData;
class AnimTrack;
class Animator;
class MapSagesPlace;
struct S_00234DB4;
struct S_00234DB4_530;
struct S_00234DB4_530_0;
struct S_00234DB4_568;
struct S_00234DB4_56C;
struct S_00234DB4_570;
struct S_004D2F20_530_0;
struct S_004D392C;
struct S_MapSagesPlace_550;

// 0x578 bytes, as far as is known
struct S_00234DB4
{
    s32 unk0; // 0
    u8 unk4[0x2cc];
    s32 unk2D0; // 2D0
    u8 unk2D4[0xc];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x3c];
    s32 unk320; // 320
    u8 unk324[0x30];
    StateMachineBase* unk354; // 354
    u8 unk358[0x2];
    u16 unk35A; // 35A
    u8 unk35C[0x1d4];
    S_00234DB4_530* unk530; // 530
    u8 unk534[0x18];
    sead::Vector3f* unk54C; // 54C
    StateMachineBase unk550; // 550
    S_00234DB4* unk564; // 564
    S_00234DB4_568* unk568; // 568
    S_00234DB4_56C* unk56C; // 56C
    S_00234DB4_570* unk570; // 570
    s32 unk574; // 574
};

// 0x14 bytes, as far as is known
struct S_00234DB4_530_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_00234DB4_568
{
    s32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x10];
};

// 0x28 bytes, as far as is known
class AnimTrack
{
public:
    AnimTrack(); // 00270A2C
    static bool isFramePassed(f32 frame, f32 current, f32 previous, f32 end); // 00260C78

    s32 mAnim; // 0
    AnimData* mResource; // 4
    f32 mFrame; // 8
    f32 mPrevFrame; // C
    f32 mSpeed; // 10
    f32 mEndFrame; // 14
    s32 mLoopNum; // 18
    bool mIsLoop; // 1C
    u8 unk1D[0x3];
    f32 mWeight; // 20
    s8 mSlotIndex; // 24
    bool mIsNew; // 25
    bool mIsFrameSet; // 26
    u8 unk27[0x1];
};

// 0x14 bytes, as far as is known
struct S_004D2F20_530_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_MapSagesPlace_550
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_004D392C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00234DB4_530
{
    S_00234DB4_530_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00234DB4_570
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00234DB4_56C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// The place of the sages. Its aurora goes away when the Triforce of Courage appears.
// 0x578 bytes
class MapSagesPlace : public MapFixed
{
public:
    enum State {
        cState_Wait = 0,
        cState_Appear = 1,
        cState_Hold = 2,
    };

    SEAD_RTTI_OVERRIDE(MapSagesPlace, MapFixed);
    MapSagesPlace(ActorParam* param); // 00234DB4
    ~MapSagesPlace(); // 0023538C
    virtual void calc(); // 004D3870 v1C
    void enterWait(); // 00234CDC
    void executeWait(); // 00234DB0
    void enterAppear(); // 00234CE0
    void executeAppear(); // 00234C30
    void enterHold(); // 00234CD8
    void executeHold(); // 00234DAC
    void appear(); // 00234D98

    Animator* mChangeAnimator; // 54C
    StateMachine<MapSagesPlace> mStateMachine; // 550
    s32 mAuroraMesh; // 574
};

extern s32 cActorId_MapSagesPlace;
