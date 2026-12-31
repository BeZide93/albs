#include "Actor/Enemy/EnemyKeeseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyKeese.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "Types.hpp"

extern s32 data_00697464;
extern s32 data_00697468;

void EnemyKeese::onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    if (((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) && mLife > 0) {
        playAnim(0, -1, 0);
        mModelScale.x = 1.0f;
        mModelScale.y = 1.0f;
        mModelScale.z = 1.0f;
    }
}

void EnemyKeese::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    mEnemyFlags |= 16;
    mIsDisturbed = true;
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        playAnim(1, -1, 0);
        mModelScale.x = 0.90000004f;
        mModelScale.y = 0.90000004f;
        mModelScale.z = 0.90000004f;
    }
}

EnemyReactionKind EnemyKeese::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)damage->mKind == 0xB) {
        s8 state = mStateMachine.mState;
        if (state == 1 || state == 8) {
            mStateMachine.change(cState_Attack);
            return cRT_None;
        }
    }
    return (EnemyReactionKind)(reaction == cRT_DalianFaint ? 0xF : reaction);
}

void EnemyKeese::calc()
{
    f32 x;
    StateMachine<EnemyKeese>::Execute* function;
    s32 object;
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 3) {
            if (state2 == 4) {
                s8 state3 = mStateMachine.mState;
                StateMachine<EnemyKeese>::Execute* execute = mStateMachine.mExecute;
                function = &execute[state3];
                s32 v2 = field<s32>(execute, state3 * 8 + 0x4);
                object = (s32)((u8*)mStateMachine.mOwner + (v2 >> 1));
                if ((v2 & 1) == 0) goto L46;
            } else {
                s32 noReactionFrames = mNoReactionFrames;
                if (noReactionFrames != 0) {
                    mNoReactionFrames = noReactionFrames - 1;
                    s8 state4 = mStateMachine.mState;
                    StateMachine<EnemyKeese>::Execute* execute2 = mStateMachine.mExecute;
                    function = &execute2[state4];
                    s32 v4 = field<s32>(execute2, state4 * 8 + 0x4);
                    object = (s32)((u8*)mStateMachine.mOwner + (v4 >> 1));
                    if ((v4 & 1) == 0) goto L46;
                } else {
                    if (isAttackBlocked()) {
                        if ((mStatus & 0x2000000) == 0) {
                            s8 state5 = mStateMachine.mState;
                            StateMachine<EnemyKeese>::Execute* execute3 = mStateMachine.mExecute;
                            function = &execute3[state5];
                            s32 v6 = field<s32>(execute3, state5 * 8 + 0x4);
                            object = (s32)((u8*)mStateMachine.mOwner + (v6 >> 1));
                            if ((v6 & 1) == 0) goto L46;
                            goto L43;
                        }
                        s8 state6 = mStateMachine.mState;
                        if (state6 == 1 || state6 == 8 || (state6 == 2 && mVelocity.x == 0.0f && mVelocity.z == 0.0f)) {
                            mStateMachine.change(cState_Attack);
                            mNoReactionFrames = 0x1E;
                            s8 state9 = mStateMachine.mState;
                            StateMachine<EnemyKeese>::Execute* execute6 = mStateMachine.mExecute;
                            function = &execute6[state9];
                            s32 v14 = field<s32>(execute6, state9 * 8 + 0x4);
                            object = (s32)((u8*)mStateMachine.mOwner + (v14 >> 1));
                            if ((v14 & 1) == 0) goto L46;
                            goto L43;
                        }
                    }
                    if (!checkReaction(0, NULL)) {
                        s8 state7 = mStateMachine.mState;
                        StateMachine<EnemyKeese>::Execute* execute4 = mStateMachine.mExecute;
                        function = &execute4[state7];
                        s32 v8 = field<s32>(execute4, state7 * 8 + 0x4);
                        object = (s32)((u8*)mStateMachine.mOwner + (v8 >> 1));
                        if ((v8 & 1) == 0) goto L46;
                    } else {
                        mStateMachine.change(cState_Reaction);
                        s8 state8 = mStateMachine.mState;
                        StateMachine<EnemyKeese>::Execute* execute5 = mStateMachine.mExecute;
                        function = &execute5[state8];
                        s32 v11 = field<s32>(execute5, state8 * 8 + 0x4);
                        object = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
                        if ((v11 & 1) == 0) goto L46;
                    }
                }
            }
        } else {
            s8 state10 = mStateMachine.mState;
            StateMachine<EnemyKeese>::Execute* execute7 = mStateMachine.mExecute;
            function = &execute7[state10];
            s32 v15 = field<s32>(execute7, state10 * 8 + 0x4);
            object = (s32)((u8*)mStateMachine.mOwner + (v15 >> 1));
            if ((v15 & 1) == 0) goto L46;
        }
    L43:;
        function = (StateMachine<EnemyKeese>::Execute*)(field<s32>(function, 0x0) + field<s32>(object, 0x0));
    L46:;
        ((void (*)(s32))field<s32>(function, 0x0))(object);
        EventPlayer* events = mStateMachine.mEvents;
        s32 timer = (s32)mStateMachine.mTimer + 1;
        mStateMachine.mTimer = timer;
        if (events) events->update(true, (f32)(u32)timer);
        if (getAnim() == 0) {
            s32 actorId = getActorId();
            if (actorId != cActorId_EnemyChasupa) {
                playSE2(sead::SafeString("SE_Keease_V_FLY"), NULL);
            } else {
                playSE2(sead::SafeString("SE_Chasupa_V_FLY"), NULL);
            }
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        state = mStateMachine.mState;
        if (state == 0 || state == 2) setPlayerLook(2, 5.0f);
    }
}

void EnemyKeese::executeDie()
{
    mEnemyFlags |= 0x1000;
}

// A needle roller wakes it instead of being an attack that was blocked.
bool EnemyKeese::onGuardContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MojNeedleRoller) {
            s8 state = mStateMachine.mState;
            if (state == 1 || state == 8) mStateMachine.change(cState_Attack);
            return false;
        }
    }
    return EnemyBase::onGuardContact(contact);
}

void EnemyKeese::executeRest()
{
    if (isOnGround() || mRestsAtHome) {
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
            return;
        }
        if ((mFlagNums[0] == 0 || !isFlagOn(0)) && (mFlagNums[0] != 0 || !isPlayerInRange(5.5f, 0.0f)) && (mFlagNums[0] == 0 || !mIsDisturbed)) return;
    }
    mStateMachine.change(cState_Attack);
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyChasupa) {
        playSE(sead::SafeString("SE_Keease_V_FLY_START"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Chasupa_V_FLY_START"), NULL);
}

void EnemyKeese::executeWait()
{
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if ((mFlagNums[0] != 0 && isFlagOn(0)) || (mFlagNums[0] == 0 && isPlayerInRange(5.5f, 0.0f)) || (mFlagNums[0] != 0 && mIsDisturbed)) {
        mStateMachine.change(cState_Attack);
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyChasupa) {
            playSE(sead::SafeString("SE_Keease_V_FLY_START"), NULL);
            return;
        }
        playSE(sead::SafeString("SE_Chasupa_V_FLY_START"), NULL);
    }
}

EnemyKeese::EnemyKeese(ActorParam* param)
    : EnemyBase(param, &sEnemyKeeseParam)
{
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mFlyStep = 0;
    mFlySpeed = 0.0f;
    mFlyAngle = 0;
    f32 z = sead::Vector3f::zero.z;
    copy<2>(&mTargetPosition, (void*)&sead::Vector3f::zero);
    mTargetPosition.z = z;
    mRestHeight = 0.0f;
    mTurnFrames = 0;
    mBehavior = 0;
    s32 v = data_00697464;
    s32 v2 = data_00697468;
    mGuardContactDelegate.mOwner = this;
    mGuardContactDelegate.mFunction[0] = v;
    mGuardContactDelegate.mFunction[1] = v2;
    mIsDisturbed = true;
    mNoReactionFrames = 0;
    mRestsAtHome = false;
    createAnim(5);
    for (s32 i = 0; i < 5; i++) {
        addAnim(i, sEnemyKeeseAnimNames[i]);
    }
    startAnim();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Hovering, "cState_Hovering", &EnemyKeese::enterHovering, &EnemyKeese::executeHovering, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyKeese::enterWait, &EnemyKeese::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyKeese::enterAttack, &EnemyKeese::executeAttack, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKeese::enterReaction, &EnemyKeese::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKeese::enterDie, &EnemyKeese::executeDie, NULL);
    mStateMachine.registerState(cState_Descend, "cState_Descend", &EnemyKeese::enterDescend, &EnemyKeese::executeDescend, NULL);
    mStateMachine.registerState(cState_GoHome, "cState_GoHome", &EnemyKeese::enterGoHome, &EnemyKeese::executeGoHome, NULL);
    mStateMachine.registerState(cState_AlwaysFly, "cState_AlwaysFly", &EnemyKeese::enterAlwaysFly, &EnemyKeese::executeAlwaysFly, NULL);
    mStateMachine.registerState(cState_Rest, "cState_Rest", &EnemyKeese::enterRest, &EnemyKeese::executeRest, NULL);
    s32 v9 = (u8)(u16)param->mArgs[1];
    mBehavior = v9;
    if (v9 == 0) {
        mStateMachine.change(cState_Wait);
    } else if (v9 == 1) {
        mStateMachine.change(cState_AlwaysFly);
    }
    updateModel(NULL, 0);
    mEnemyFlags |= 0x8000;
    if ((u8)mStateMachine.mState == cState_Wait) {
        setMoveKind(1);
    } else {
        setMoveKind(2);
    }
    setDieTurn(-1, 0x7FFF, false);
    disableCodes5And6();
    mAttackOffset.y = 0.0f;
    mMinHeightDiff = -3.0f;
    mMaxHeightDiff = 3.0f;
    if (mBehavior == 0) {
        mEnemyFlags &= ~4;
        mParts.enableAttacks(0);
        mEnemyFlags &= ~32;
        disableAttack();
    }
    setExtraSphere(&sEnemyKeeseExtraOffset, 0, 0.5f);
    mStunAnim = 3;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieKnockBack(4, -1, -1, -1.0f, -1.0f, -1, false, 0x7FFF);
    setAttackDelegate((ContactDelegate*)&mGuardContactDelegate);
    if (mFlagNums[0] != 0) mIsDisturbed = false;
    mBodyOffset.y = 0.5f;
    mBodyOffset.z = -0.5f;
    mAttackOffset.y = 0.5f;
    mAttackOffset.z = -0.5f;
    if ((u8)mStateMachine.mState == cState_Wait) mEnemyFlags &= ~16;
}

EnemyKeese::~EnemyKeese()
{

}

// The player's shield stopped the attack in this frame.
bool EnemyBase::isAttackBlocked()
{
    s32 v;
    if (mHit->mDamage == 0 && mGuardContact->mActorId != 0) {
        Collider* attack = mAttack;
        if (attack && attack->mAttr.mDamage != 0 && !sPlayerMgr->isBlinking()) {
            GuardContact* guardContact = mGuardContact;
            s32 playerId = sPlayerMgr->getPlayerId();
            if (guardContact->mActorId == playerId) {
                v = 1;
                return v;
            }
        }
    }
    v = 0;
    return v;
}
