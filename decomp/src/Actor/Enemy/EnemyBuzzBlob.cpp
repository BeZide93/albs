#include "Actor/Enemy/EnemyBuzzBlobParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyBuzzBlob.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

f32 EnemyBuzzBlob::getDamageRate(HitInfo* hit)
{
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isInvincible() && (u8)mAttack->mAttr.mDamageKind == 6) {
        HitKind kind = hit->mKind;
        x = 0.0f;
        if (kind == cHitKind_Sword) {
            if (4 != (s32)((u32)hit->mSwordBits >> 0x1C)) return x;
        } else if (kind == cHitKind_Hammer) {
            return x;
        }
    }
    x = 1.0f;
    return x;
}

void EnemyBuzzBlob::exitAppear(s32 next)
{
    mEnemyFlags |= 2;
}

void EnemyBuzzBlob::enterAppear()
{
    s32 v;
    f32 x = getRandom()->getF32() * 1.0f;
    if (x < 0.33f) {
        v = 0;
    } else {
        if (x < 0.66f) {
            mAngle = 0x15555555;
            goto L18;
        }
        v = (s32)(s32)0xEAAAAAAB;
    }
    mAngle = v;
L18:;
    mEnemyFlags |= 0x85;
    mTimer.mDuration = 0x14;
    mTimer.mRate = 0.05f;
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyBuzzBlob::exitReaction(s32 next)
{
    if (next == 8) return;
    if ((u16)mArgs[2] == 1) {
        changeHitAttr(mThunderHitAttr);
        CollisionShape* attackShape = mAttackShape;
        attackShape->mFlags |= 0x20000;
    }
}

void EnemyBuzzBlob::enterBiriBiri()
{
    f32 x;
    mStep = 0;
    mTimer.mDuration = 0x5A;
    mTimer.mRate = 0.011111111f;
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, 1, 0);
}

void EnemyBuzzBlob::enterReaction()
{
    mEnemyFlags |= 0x30;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyBuzzBlob::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)((u8)reaction - 5) <= 4) {
        changeHitAttr(mDefaultHitAttr);
        CollisionShape* attackShape = mAttackShape;
        attackShape->mFlags &= ~0x20000;
    }
}

void EnemyBuzzBlob::moveToward(sead::Vector3f* target, s32 turnMax, f32 speed)
{
    sead::Vector3f toTarget;
    f32 x;
    s32 targetAngle;
    updateDirections();
    toTarget.setSub(*target, mPosition);
    toTarget.y = 0.0f;
    f32 targetZ = toTarget.z;
    f32 targetX = toTarget.x;
    if (targetZ == 0.0f && targetX == 0.0f) {
        targetAngle = 0;
    } else if (!(targetZ >= 0.0f)) {
        if (!(targetX >= 0.0f)) {
            if (!(targetZ <= targetX)) {
                targetAngle = (s32)(s32)0xC0000000 - atanTable(targetZ / targetX);
            } else {
                targetAngle = atanTable(targetX / targetZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-targetZ >= targetX)) {
            targetAngle = atanTable(-targetZ / targetX) + 0x40000000;
        } else {
            targetAngle = (s32)(s32)0x80000000 - atanTable(targetX / -targetZ);
        }
    } else if (!(targetX >= 0.0f)) {
        if (!(targetZ >= -targetX)) {
            targetAngle = atanTable(targetZ / -targetX) + (s32)(s32)0xC0000000;
        } else {
            targetAngle = -atanTable(-targetX / targetZ);
        }
    } else if (!(targetZ >= targetX)) {
        targetAngle = 0x40000000 - atanTable(targetZ / targetX);
    } else {
        targetAngle = atanTable(targetX / targetZ);
    }
    chaseRate(&mAngle, targetAngle, 0, turnMax, 0.1f);
    toTarget.normalize();
    mVelocity.setMul(mForward, speed * ((toTarget.x * mForward.x + toTarget.y * mForward.y + toTarget.z * mForward.z + 3.0f) * 0.25f));
}

EnemyReactionKind EnemyBuzzBlob::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v11;
    s8 kind = damage->mKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isInvincible()) {
        Collider* attack = mAttack;
        if ((u8)attack->mAttr.mDamageKind == 6 && (u32)((u8)mReaction->mStateMachine.mState - 5) > 4) {
            PlayerMgr* sPlayerMgr3 = sPlayerMgr;
            if (kind == 5) {
                if (damage->mSwordKind == 4) goto L75;
            } else if (kind != 8) {
                if (kind == 0x11 || kind == 4) goto L28;
                goto L75;
            }
            if (sPlayerMgr3) sPlayerMgr3->damageWithElectricity(-attack->mAttr.mDamage);
        L28:;
            s8 state = mStateMachine.mState;
            if (state == 5) return cRT_None;
            if (state != -1) {
                StateMachine<EnemyBuzzBlob>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 v3 = field<s32>(exit, state * 8 + 0x4);
                    if ((v3 & 1) == 0 || v3 == 0) goto L3E;
                }
                (mStateMachine.mOwner->*exit[state])(5);
            }
        L3E:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 state2 = (u8)mStateMachine.mState;
            mStateMachine.mState = 5;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = state2;
            if (events) {
                const char* p = ((u32)field<s32>(this, 0x8F8) > 5 ? (sead::SafeString*)(field<s32>(this, 0x8FC) + 0xB4) : (sead::SafeString*)field<s32>(this, 0x8FC))->cstr();
                mStateMachine.mEvents->start(p);
            }
            s8 state3 = mStateMachine.mState;
            StateMachine<EnemyBuzzBlob>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, state3 * 8) == 0) {
                s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
                if ((v8 & 1) == 0 || v8 == 0) return cRT_None;
            }
            (mStateMachine.mOwner->*enter[state3])();
            return cRT_None;
        }
    }
L75:;
    if ((u16)mArgs[2] == 1 && kind == 0x11) {
        if ((u8)mStateMachine.mState == cState_BiriBiri) return cRT_None;
        v11 = (EnemyReactionKind)33;
    } else {
        v11 = reaction;
        mStatus |= 128;
    }
    return v11;
}

void EnemyBuzzBlob::calc()
{
    s32 color2[4];
    s32 normalColor[4];
    s32 hitColor[4];
    s32 constantColor[1];
    f32 hitColorRate2;
    f32 riseStep;
    f32 newRate;
    bool isAlive = updateDamage();
    if (isAlive) {
        s8 state = mStateMachine.mState;
        if (state != 2 && state != 8 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mShowsHitColor = false;
        mStateMachine.execute();
        f32 fallSpeed = mVelocity.y - 0.03f;
        if (fallSpeed < -0.15f) fallSpeed = -0.15f;
        mVelocity.y = fallSpeed;
        stopFall(&mVelocity.y);
        if ((u16)mArgs[2] == 1) {
            s8 state2 = mStateMachine.mState;
            if (state2 != 0 && state2 != 2 && state2 != 8) playSE2(sead::SafeString("SE_BuzzBlob_ELEC"), NULL);
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        if ((u16)mArgs[2] == 1) {
            ((sead::Color4f*)normalColor)->r = 0.15f;
            ((sead::Color4f*)normalColor)->a = 0.25f;
            ((sead::Color4f*)hitColor)->r = 0.3f;
            ((sead::Color4f*)normalColor)->g = 0.5f;
            ((sead::Color4f*)normalColor)->b = 0.0f;
            ((sead::Color4f*)hitColor)->a = 1.0f;
            ((sead::Color4f*)hitColor)->g = 0.5f;
            ((sead::Color4f*)hitColor)->b = 0.0f;
            if (!mShowsHitColor) {
                f32 hitColorRate = mHitColorRate;
                f32 fadeStep = -hitColorRate * 0.25f;
                if (!(fadeStep > 0.0f)) fadeStep = -fadeStep;
                if (fadeStep < 0.01f) {
                    fadeStep = 0.01f;
                } else if (fadeStep > 0.1f) {
                    fadeStep = 0.1f;
                }
                if (!(hitColorRate < 0.0f)) {
                    if (!(hitColorRate > 0.0f)) goto LB6;
                    newRate = hitColorRate - fadeStep;
                    if (!(newRate <= 0.0f) && !(newRate > hitColorRate)) goto LAA;
                } else {
                    newRate = hitColorRate + fadeStep;
                    if (!(0.0f <= newRate) && !(hitColorRate > newRate)) goto LAA;
                }
                mHitColorRate = 0.0f;
                goto LB6;
            }
            hitColorRate2 = mHitColorRate;
            riseStep = (1.0f - hitColorRate2) * 0.25f;
            if (!(riseStep > 0.0f)) riseStep = -riseStep;
            if (riseStep < 0.01f) {
                riseStep = 0.01f;
            } else if (riseStep > 0.1f) {
                riseStep = 0.1f;
            }
            if (!(hitColorRate2 < 1.0f)) {
                if (!(hitColorRate2 > 1.0f)) goto LB6;
                newRate = hitColorRate2 - riseStep;
                if (!(newRate <= 1.0f) && !(newRate > hitColorRate2)) goto LAA;
            } else {
                newRate = hitColorRate2 + riseStep;
                if (!(1.0f <= newRate) && !(hitColorRate2 > newRate)) goto LAA;
            }
            mHitColorRate = 1.0f;
            goto LB6;
        LAA:;
            mHitColorRate = newRate;
        LB6:;
            ((sead::Color4f*)color2)->r = cColorElementMin;
            ((sead::Color4f*)color2)->g = cColorElementMin;
            ((sead::Color4f*)color2)->b = cColorElementMin;
            ((sead::Color4f*)color2)->a = cColorElementMax;
            ((sead::Color4f*)color2)->setLerp((*(sead::Color4f*)hitColor), (*(sead::Color4f*)normalColor), mHitColorRate);
            s32 green = toInt(((sead::Color4f*)color2)->g * 255.0f);
            s32 blue = toInt(((sead::Color4f*)color2)->b * 255.0f);
            s32 alpha = toInt(((sead::Color4f*)color2)->a * 255.0f);
            field<u8>(constantColor, 0x0) = toInt(((sead::Color4f*)color2)->r * 255.0f);
            field<u8>(constantColor, 0x1) = green;
            field<u8>(constantColor, 0x2) = blue;
            field<u8>(constantColor, 0x3) = alpha;
            ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
            for (s32 i = 0; actorModel->mMaterialStates->mNum > i; i++) {
                s32 v22 = i * 0x11;
                s32 v23 = v22 * 5;
                H3dMaterialState* states = actorModel->mMaterialStates->mStates;
                s32 materialState = (s32)((u8*)states + v23 * 4);
                if ((s32)((u8*)states + v23 * 4) != 0) {
                    actorModel->setConstantColor(i, 3, (u32*)constantColor);
                    field<u16>(materialState, 0x0) |= 0x400;
                }
            }
        }
    }
}

void EnemyBuzzBlob::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyBuzzBlob::executeHide()
{
    s32 v3;
    if ((u16)mArgs[1] == 1) {
        s32 v2 = isPlayerInHeight(0.0f);
        if (getPlayerDistanceSq() < 20.25f) {
            v3 = 1;
        } else {
            v3 = 0;
        }
        if ((v3 & v2) == 0) return;
    } else if (!isFlagOn(0)) {
        return;
    }
    mStateMachine.change(cState_Appear);
}

void EnemyBuzzBlob::executeHome()
{
    f32 speed = mSpeed;
    f32 x = speed + (0.01f - speed) * 0.25f;
    mSpeed = x;
    moveToward(&mStartPosition, sEnemyBuzzBlobTurnMax, x);
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (isPlayerInHeight(0.0f)) {
        f32 x10 = mStartPosition.x - mPosition.x;
        f32 x11 = mStartPosition.z - mPosition.z;
        if (x10 * x10 + x11 * x11 < 6.25f) mStateMachine.change(cState_Walk);
    }
}

void EnemyBuzzBlob::executeWait()
{
    s32 v;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        v = 0;
    } else {
        v = 1;
    }
    if (!isPlayerInHeight(0.0f) || getPlayerDistanceSq() >= 9.0f) {
        if (v != 0) mStateMachine.change(cState_Walk);
    } else {
        mStateMachine.change(cState_Chase);
    }
}

void EnemyBuzzBlob::executeWalk()
{
    s32 turnDirection;
    s32 isTimeOver;
    sead::Random* random = getRandom();
    u32 turn = random->getU32(sEnemyBuzzBlobTurnMax);
    mTargetAngle = turn * mTurnDirection + mAngle;
    u32 time = mTurnTimer.mTime;
    if (mTurnTimer.mDuration > time) {
        mTurnTimer.mTime = (s32)time + 1;
    } else {
        s32 turnTime = (s32)random->getU32(0x8C) + 0x64;
        mTurnTimer.mDuration = turnTime;
        if (turnTime == 0) {
            mTurnTimer.mRate = 0.0f;
        } else {
            mTurnTimer.mRate = 1.0f / (f32)(u32)turnTime;
        }
        mTurnTimer.mTime = 0;
        s32 step = (s16)random->getU32(3);
        mStep = step;
        if (step == 0) {
            turnDirection = -1;
        } else {
            if (step != 2) goto L34;
            turnDirection = 1;
        }
        mTurnDirection = turnDirection;
    }
L34:;
    chase(&mAngle, mTargetAngle, sEnemyBuzzBlobTurnMax);
    f32 speed = mSpeed;
    f32 newSpeed = speed + (0.01f - speed) * 0.25f;
    mSpeed = newSpeed;
    setVelocity(mAngle, newSpeed);
    u32 time2 = mTimer.mTime;
    if (time2 < mTimer.mDuration) {
        mTimer.mTime = (s32)time2 + 1;
        isTimeOver = 0;
    } else {
        isTimeOver = 1;
    }
    if (!isPlayerInHeight(0.0f) || getPlayerDistanceSq() >= 9.0f) {
        if (isTimeOver != 0) {
            if (isPlayerInHeight(0.0f)) {
                f32 homeX = mStartPosition.x - mPosition.x;
                f32 homeZ = mStartPosition.z - mPosition.z;
                if (homeX * homeX + homeZ * homeZ <= 25.0f) {
                    if (random->getF32() * 100.0f >= 30.0f) {
                        mStateMachine.change(cState_Wait);
                        return;
                    }
                    mStateMachine.change(cState_Walk);
                    return;
                }
            }
            mStateMachine.change(cState_Home);
        }
    } else {
        mStateMachine.change(cState_Chase);
    }
}

EnemyBuzzBlob::EnemyBuzzBlob(ActorParam* param)
    : EnemyBase(param, &sEnemyBuzzBlobParam), mSpeed(0.01f), unk8C0(0.0f), mHitColorRate(0.0f), mTurnDirection(-1), mStep(0), mThunderHitAttr(NULL), mTargetAngle(0)
{
    mStateMachine.mOwner = NULL;

    sead::FixedSafeString<20> modelName;
    modelName.copy(mArgs[2] == 0 ? "BuzzBlob" : "BuzzBlob_Thunder");
    createModel(sEnemyBuzzBlobParam.mModelFlags, 0, mProfile->mModelResources[0]->findModelIndex(modelName), 0xB);

    createAnim(10);
    addAnim(0, "appear");
    addAnim(1, "wait");
    addAnim(2, "walk");
    addAnim(3, "walk_fast");
    addAnim(4, "biribiri_st");
    addAnim(5, "biribiri_ed");
    addAnim(6, "damage");
    addAnim(7, "dead");
    addAnim(8, "jitabata");
    addAnim(9, "piyopiyo");
    startAnim();
    if (mArgs[2] == 1) {
        createMaterialAnim(1);
        addMaterialAnim(0, "BuzzBlob_Thunder");
        startMaterialAnim();
        setMaterialAnimSpeed(1.0f);
        updateMaterialAnim(0);
        mThunderHitAttr = getHitAttr(1);
        changeHitAttr(mThunderHitAttr);
        mAttackShape->mFlags |= 0x20000;
        mAttackShape->mFlags |= 0x40000;
    }
    setAnimBlend(0);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyBuzzBlob::enterHide, &EnemyBuzzBlob::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyBuzzBlob::enterAppear, &EnemyBuzzBlob::executeAppear, &EnemyBuzzBlob::exitAppear);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBuzzBlob::enterReaction, &EnemyBuzzBlob::executeReaction, &EnemyBuzzBlob::exitReaction);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyBuzzBlob::enterWait, &EnemyBuzzBlob::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyBuzzBlob::enterWalk, &EnemyBuzzBlob::executeWalk, NULL);
    mStateMachine.registerState(cState_BiriBiri, "cState_BiriBiri", &EnemyBuzzBlob::enterBiriBiri, &EnemyBuzzBlob::executeBiriBiri, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyBuzzBlob::enterChase, &EnemyBuzzBlob::executeChase, NULL);
    mStateMachine.registerState(cState_Home, "cState_Home", &EnemyBuzzBlob::enterHome, &EnemyBuzzBlob::executeHome, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBuzzBlob::enterDie, &EnemyBuzzBlob::executeDie, NULL);

    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    arg.mVariation = mArgs[2] == 0 ? 0 : 1;
    createEventPlayerFromArg(&arg, NULL);
    mEnemyFlags |= 0x8000;

    mStateMachine.change(param->mArgs[1] == 0 ? cState_Walk : cState_Hide);
    setExtraSphere(&sEnemyBuzzBlobExtraOffset, 0, 0.5f);
    setLaunchAnim(8, -1);
    mStunAnim = 9;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setFallAnim(8);
    setKnockBackAnim(6, -1, 0x7FFF);
    setDieKnockBack(7, -1, -1, 0.2f, 0.02f, 30, false, 0x7FFF);
    setAnimBlend(8);
    updateVisibility(mStateMachine.mState != cState_Hide);
    updateModel(NULL, 0);
}

EnemyBuzzBlob::~EnemyBuzzBlob()
{

}
