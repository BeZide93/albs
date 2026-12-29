#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyHitSlide.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySalamanderDelegate.hpp"
#include "Actor/Enemy/EnemySalamanderJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class ContactInfo;
class EnemyDamage;

// Walks around burning and leaves fire behind. A gust of wind or a rod of ice puts it out; then it flees until it catches fire again.
// 0x98c bytes
class EnemySalamander : public EnemyBase
{
public:
    enum State {
        cState_Walk00 = 0,
        cState_Wind = 1,
        cState_Walk01 = 2,
        cState_PreBurn = 3,
        cState_Burn = 4,
        cState_Ignition = 5,
        cState_Reaction = 6,
        cState_Die = 7,
        cState_Wait = 8,
        cState_PreAppeal = 9,
        cState_PostAppeal = 10,
    };

    SEAD_RTTI_OVERRIDE(EnemySalamander, EnemyBase);
    EnemySalamander(ActorParam* param); // 002B4BA0
    ~EnemySalamander(); // 002B5584
    virtual void calc(); // 002B4634 v1C
    virtual void postCalc(s32 result); // 002B3830 v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002B4350 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002B41D4 v60
    virtual void onFocusStart(); // 002B4344 v6C
    virtual void onFocusEnd(); // 002B4338 v70
    virtual EnemyBase* onFocusPrepare(); // 002B41B0 v74
    void updateWobble(); // 002B3C88
    void enterWalk00(); // 002B3D34
    void executeWalk00(); // 002B35AC
    void enterWind(); // 002B3B38
    void executeWind(); // 002B4B00
    void enterWalk01(); // 002B3E70
    void executeWalk01(); // 002B3774
    void enterPreBurn(); // 002B401C
    void executePreBurn(); // 002B38F8
    void enterBurn(); // 002B39D4
    void executeBurn(); // 002B4A5C
    void enterIgnition(); // 002B4040
    void executeIgnition(); // 002B3920
    void enterReaction(); // 002B40D0
    void executeReaction(); // 002B3BB8
    void enterDie(); // 002B38C4
    void executeDie(); // 002B4910
    void enterWait(); // 002B3A64
    void executeWait(); // 002B4ACC
    void enterPreAppeal(); // 002B4104
    void executePreAppeal(); // 002B3C48
    void enterPostAppeal(); // 002B4160
    void executePostAppeal(); // 002B3FD8
    void turnAwayFrom(f32 x, f32 y, f32 z); // 002B3834
    void onCollide(ContactInfo* contact); // 002B4914
    bool filterPush(ContactInfo* contact); // 002B49A0

    EnemyHitSlide mHitSlide; // 8BC
    StateMachine<EnemySalamander> mStateMachine; // 8EC
    ActorHeap mAnimHeap; // 910
    EnemySalamanderJointCallback mJointCallback; // 914
    Timer mStateTimer; // 934
    Timer mFireTimer; // 940
    Timer mHitCounter; // 94C
    Animator* mFlameAnim; // 958
    s32 mMoveAngle; // 95C
    EnemySalamanderDelegate mOwnCollisionDelegate; // 960
    EnemySalamanderDelegate mOwnPushFilterDelegate; // 970
    s32 mWobbleFrames; // 980
    bool mIsTurning; // 984
    bool mIsBurning; // 985
    bool mDiesNext; // 986
    bool mHasWalked; // 987
    bool mIsFocused; // 988
    bool mIsAppealing; // 989
    u8 unk98A[0x2];
};
