#pragma once

#include "Actor/Enemy/EnemyAmosDelegate.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class HitAttr;
class HitInfo;

// A statue that comes to life when the player is near and hops after them: the Armos, and the Gimos of stone, fire and ice.
// 0x960 bytes
class EnemyAmos : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_StartUp = 1,
        cState_Chase = 2,
        cState_Store = 3,
        cState_Fall = 4,
        cState_Fixed = 5,
        cState_Melt = 6,
        cState_Reaction = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyAmos, EnemyBase);
    EnemyAmos(ActorParam* param); // 004F3DBC
    ~EnemyAmos(); // 004F48C0
    virtual void calc(); // 004F37A8 v1C
    virtual void postCalc(s32 result); // 004F24B4 v20
    virtual bool isInRange(); // 004F327C v34
    virtual f32 getDamageRate(HitInfo* hit); // 004F2E68 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 004F3668 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 004F3320 v60
    void setCooled(bool isCooled); // 004F32A4
    void updateShapes(); // 004F3574
    void enterWait(); // 004F2854
    void executeWait(); // 004F3C60
    void exitWait(s32 next); // 004F2624
    void enterStartUp(); // 004F3050
    void executeStartUp(); // 004F25AC
    void exitStartUp(s32 next); // 004F2F68
    void enterChase(); // 004F2B9C
    void executeChase(); // 004F2218
    void exitChase(s32 next); // 004F2B70
    void enterStore(); // 004F2E24
    void executeStore(); // 004F23D4
    void enterFall(); // 004F2634
    void executeFall(); // 004F3AC8
    void exitFall(s32 next); // 004F25D4
    void enterFixed(); // 004F2D50
    void executeFixed(); // 004F23B0
    void enterMelt(); // 004F27C4
    void executeMelt(); // 004F3BF0
    void exitMelt(s32 next); // 004F2614
    void enterReaction(); // 004F31D8
    void executeReaction(); // 004F2A04
    void enterDie(); // 004F2588
    void executeDie(); // 004F3AB8
    bool onWeaponContact(ContactInfo* contact); // 004F2AC4
    void playLandEffect(); // 004F3158
    bool onMeltContact(ContactInfo* contact); // 004F31F8
    bool onFilterHit(ContactInfo* contact); // 004F3254
    bool onGroundContact(ContactInfo* contact); // 004F3258
    bool isPlayerOutOfRange(f32 height); // 00589F28

    Animator* mLavaAnimator; // 8BC
    CollisionShape* mBlockShape; // 8C0
    CollisionShape* mUpperBlockShape; // 8C4
    CollisionShape* mMeltShape; // 8C8
    CollisionBody* mCollisionBody; // 8CC
    CollisionBody* mUpperCollisionBody; // 8D0
    StateMachine<EnemyAmos> mStateMachine; // 8D4
    HitAttr* mWaitHitAttr; // 8F8
    xlink::HandleELink mFireEffect; // 8FC
    f32 mGravity; // 904
    f32 mStartHeight; // 908
    f32 mMinVelocityY; // 90C
    f32 mModelY; // 910
    f32 mModelVelocityY; // 914
    s16 mRecoilTimer; // 918
    bool mIsSlopeAhead; // 91A
    bool mStaysAwake; // 91B
    bool mIsHitByFire; // 91C
    u8 unk91D[0x3];
    EnemyAmosDelegate mFilterDelegate; // 920
    EnemyAmosDelegate mWeaponDelegate; // 930
    EnemyAmosDelegate mMeltDelegate; // 940
    EnemyAmosDelegate mGroundDelegate; // 950
};
