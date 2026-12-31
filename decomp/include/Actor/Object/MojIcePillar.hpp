#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojIcePillarDelegate.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojIcePillar;
struct S_001C0FD0;
struct S_MojIcePillar_40C;

// 0x4 bytes, as far as is known
struct S_MojIcePillar_40C
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
struct S_001C0FD0
{
    u8 unk0[0x4];
    sead::SafeString* unk4; // 4
    sead::SafeString* unk8; // 8
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// Pillar of ice that fire melts and a bomb breaks; what stands on it is told when that happens.
// 0x48c bytes
class MojIcePillar : public Actor
{
public:
    enum State {
        cState_Sleep = 0,
        cState_Melt = 1,
        cState_Break = 2,
        cState_Erase = 3,
    };

    SEAD_RTTI_OVERRIDE(MojIcePillar, Actor);
    MojIcePillar(ActorParam* param); // 001C0FD0
    ~MojIcePillar(); // 001C187C
    virtual void calc(); // 001C0C34 v1C
    virtual bool isInRange(); // 001C0BD4 v34
    void executeSleep(); // 001C09D0
    void enterSleep(); // 001C0BD0
    bool onHit(ContactInfo* contact); // 001C0C18
    void enterMelt(); // 001C0AF4
    void executeMelt(); // 001C0D20
    void enterBreak(); // 001C0B48
    void executeBreak(); // 001C099C
    void enterErase(); // 001C0BC0
    void executeErase(); // 001C09B4

    StateMachine<MojIcePillar> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionShape* mShape; // 434
    CollisionBody* mCollisionBody; // 438
    HitInfo* mHitInfo; // 43C
    sead::Vector3f mMeltScale; // 440
    s32 mIsTilted; // 44C
    sead::Matrix33f mRotation; // 450
    s32 mLinkedActorId; // 474
    bool mIsLinkSearched; // 478
    u8 unk479[0x3];
    MojIcePillarDelegate mHitDelegate; // 47C
};

extern s32 sMojIcePillarModelTilt;
