#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjIceBlock;
struct S_ObjIceBlock_4F8;
struct S_ObjIceBlock_504;
struct S_ObjIceBlock_510;
struct S_ObjIceBlock_514;
struct S_ObjIceBlock_518;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjIceBlock_4F8
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_ObjIceBlock_504
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x40 bytes, as far as is known
struct S_ObjIceBlock_510
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_ObjIceBlock_518
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_ObjIceBlock_514
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// An ice block the player can lift and throw: it slides, melts after 10 seconds and breaks what it hits.
// 0x654 bytes
class ObjIceBlock : public CarryObject
{
public:
    enum State {
        cState_Wait = 0,
        cState_Lifted = 1,
        cState_Thrown = 2,
        cState_Slide = 3,
        cState_Melt = 4,
        cState_Break = 5,
        cState_Fall = 6,
        cState_WaterDrop = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjIceBlock, CarryObject);
    ObjIceBlock(ActorParam* param); // 00191550
    ~ObjIceBlock(); // 00191C44
    virtual void calc(); // 00191208 v1C
    virtual bool onLift(s32 carrierId); // 00191380 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 001912B4 v5C
    virtual f32 getCarrySpeedRate(); // 00525ED8 v60
    bool onWallContact(ContactInfo* contact); // 001507A4
    void updateModel(); // 00151214
    void enterWait(); // 00191050
    bool onBreakContact(ContactInfo* contact); // 001912E0
    void executeWait(); // 00191494
    void enterLifted(); // 0019111C
    void enterThrown(); // 00191144
    void enterSlide(); // 001910C4
    void enterMelt(); // 0019100C
    void enterBreak(); // 0019106C
    void enterFall(); // 00393144
    void enterWaterDrop(); // 00392AAC
    void executeLifted(); // 00190C9C
    void executeThrown(); // 00190D4C
    void executeSlide(); // 00190994
    void executeMelt(); // 001913DC
    void executeBreak(); // 00190988
    void executeFall(); // 001913AC
    void executeWaterDrop(); // 001910EC

    ActorModel* mBlockModel; // 4F4
    StateMachine<ObjIceBlock> mStateMachine; // 4F8
    CollisionShape* mShape; // 51C
    Collider mCollider; // 520
    Shadow* mShadow; // 584
    bool mIsDone; // 588
    bool mHasCheckedFloor; // 589
    u8 unk58A[0x2];
    f32 mThrowerY; // 58C
    f32 mScaleRate; // 590
    f32 mShapeOffsetY; // 594
    s32 mStartRoom; // 598
    Timer mThrowTimer; // 59C
    Timer mSlideTimer; // 5A8
    sead::Vector3f mScale; // 5B4
    FallMotion mFallMotion; // 5C0
    ContactDelegate mWallDelegate; // 5D4
    ContactDelegate mBreakDelegate; // 5E4
    SoundHandle mBreakSound; // 5F4
};
