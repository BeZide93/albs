#pragma once

#include "Actor/Enemy/ShadowLinkSwordDelegate.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ContactInfo;
class EnemyShadowLink;

// The sword of the shadow Link: cuts, spin attacks, sword beams, clashes with the player's sword, and the apples it eats to heal.
// 0x1e4 bytes, as far as is known
class ShadowLinkSword : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
        cState_Brace = 2,
        cState_Roll = 3,
        cState_SpRoll = 4,
        cState_Dash = 5,
    };

    ShadowLinkSword(EnemyShadowLink* owner); // 0038766C
    virtual void update(); // 00386FF4 v00
    virtual void loadModel(); // 00384CA0 v04
    virtual void onTakeOut(); // 003870E0 v08
    virtual void updateModel(); // 003858B0 v0C
    virtual void use(s16 action); // 0038715C v10
    virtual void onPutAway(); // 003852EC v14
    virtual void setModelVisible(bool isVisible); // 00386C40 v18
    virtual bool canUse(); // 0055A398 v1C
    void enterWait(); // 00385EDC
    void updateCutEffect(); // 003867E4
    void updateMatrices(); // 00386B28
    bool onContact(ContactInfo* contact); // 00387090
    bool onClash(ContactInfo* contact); // 00387140
    void executeWait(); // 00387668
    void enterAttack(); // 003863E8
    void executeAttack(); // 003854C0
    void exitAttack(s32 next); // 003862F0
    void enterBrace(); // 00386224
    void executeBrace(); // 003853A0
    void exitBrace(s32 next); // 0038611C
    void enterRoll(); // 00385C50
    void executeRoll(); // 003873D8
    void exitRoll(s32 next); // 00385A90
    void enterSpRoll(); // 003865BC
    void executeSpRoll(); // 00385620
    void exitSpRoll(s32 next); // 00386368
    void enterDash(); // 00385B10
    void executeDash(); // 0038722C
    void exitDash(s32 next); // 00385A50
    bool startEatingAppleRed(); // 00385458
    bool startEatingAppleGreen(); // 003859E8
    bool updateShape(); // 00385EE0
    void updateRollCutEffect(); // 00386930
    bool checkNoClash(); // 00386CA8
    s32 getPower(); // 0055A360
    void startTerritoryEffect(); // 003869FC

    StateMachine<ShadowLinkSword> mStateMachine; // 10
    bool mIsColliderOn; // 34
    bool mHasClashed; // 35
    bool mHasPushedPlayer; // 36
    bool mHasHitPlayer; // 37
    bool mIsEatingAppleRed; // 38
    bool mIsEatingAppleGreen; // 39
    s8 mCut; // 3A
    u8 mSwordIndex; // 3B
    ActorModel* mModel; // 3C
    ActorModel* mAppleRedModel; // 40
    ActorModel* mAppleGreenModel; // 44
    CollisionShapeCylinder mShape; // 48
    Collider mCollider; // B4
    f32 mAnimRate; // 118
    Spring mAppleScale; // 11C
    Spring mRollSize; // 124
    s32 mHitFrames; // 12C
    s32 mHitJoint; // 130
    s16 mBeamTimer; // 134
    s16 mClashTimer; // 136
    s16 mAppleTimer; // 138
    s16 mAction; // 13A
    sead::Vector3f mModelScale; // 13C
    sead::Vector3f mSwordScale; // 148
    HitInfo mHitInfo; // 154
    ShadowLinkSwordDelegate mContactDelegate; // 19C
    ShadowLinkSwordDelegate mClashDelegate; // 1AC
    xlink::HandleELink mCutEffect; // 1BC
    xlink::HandleELink mRollCutEffect; // 1C4
    s32 unk1CC; // 1CC
    u8 unk1D0[0x4];
    xlink::HandleELink mChargeEffect; // 1D4
    xlink::HandleELink mTerritoryEffect; // 1DC
};
