#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjBoomerangBaseDelegate.hpp"
#include "Actor/Object/ObjBoomerangBase_40C.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShapeSphere;
class ContactInfo;
class HitInfo;
class Shadow;

// The boomerang of the player or of Shadow Link: flies out, turns around at a wall or after a while, and returns to the one who threw it.
// 0x52c bytes
class ObjBoomerangBase : public Actor, public ObjBoomerangBase_40C
{
public:
    enum State {
        cState_Move = 0,
        cState_Reverse = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjBoomerangBase, Actor);
    ObjBoomerangBase(ActorParam* param); // 00315E64
    ~ObjBoomerangBase(); // 0031656C
    virtual void calc(); // 00315B14 v1C
    virtual bool onHit(ContactInfo* contact); // 00315C50 v4C
    void playReflect(); // 003150D8
    bool bounceOff(ContactInfo* contact); // 003154F4
    void updateModel(); // 00315878
    void enterMove(); // 003156A4
    void executeMove(); // 00315CE8
    void enterReverse(); // 00315848
    void executeReverse(); // 0031525C
    void startLavaEffect(ContactInfo* contact); // 00315760
    bool startReturn(); // 00315930
    bool onMoveContact(ContactInfo* contact); // 00315960
    void setThrownByShadowLink(); // 0031520C

    ContactListenerDelegate mListenerDelegate; // 410
    ActorModel* mModel; // 420
    ObjBoomerangBaseDelegate mMoveDelegate; // 424
    CollisionShapeSphere* mShape; // 434
    Shadow* mShadow; // 438
    sead::Vector3f mScale; // 43C
    sead::Vector3f mFirstPosition; // 448
    StateMachine<ObjBoomerangBase> mStateMachine; // 454
    f32 mSpeed; // 478
    f32 mMaxSpeed; // 47C
    s32 mSpinAngle; // 480
    s32 mSpinSpeed; // 484
    Timer mFlyTimer; // 488
    s32 mHoverFrames; // 494
    s32 unk498; // 498
    Collider mCollider; // 49C
    bool mIsLv2; // 500
    u8 unk501[0x3];
    HitInfo* mHitInfo; // 504
    xlink::HandleELink mReflectEffect; // 508
    xlink::HandleELink mLavaEffect; // 510
    bool mIsLavaEffectOn; // 518
    bool mIsCrossBattle; // 519
    u8 unk51A[0x2];
    ObjBoomerangBaseDelegate mHitDelegate; // 51C
};

inline ObjBoomerangBase::~ObjBoomerangBase()
{

}
