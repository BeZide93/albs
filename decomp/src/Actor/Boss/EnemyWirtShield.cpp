#include "Actor/Boss/EnemyWirtShield.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern u8 data_0069B05C[];
extern s32 sEnemyWirtBodyTypeInfo;

void EnemyWirtBody::addShield(s32 shield, s32 actorId)
{
    mShieldIds[safeIndex(shield, 0xF)] = actorId;
    mShieldSlots[safeIndex(shield, 0xF)] = shield;
    mShieldNum++;
}

void EnemyWirtShield::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(0xD, -1, 0);
}

EnemyReactionKind EnemyWirtShield::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 effect[2];
    EnemyReactionKind result;
    xlink::UserInstanceELink* effectUser;
    const char* effectName;
    f32 x;
    s8 kind = damage->mKind;
    if (reaction != cRT_AttackBack) {
        if (reaction == cRT_Launch) {
            result = cRT_KnockBack;
        } else {
            if (kind == 9) {
                if (mHookShotId == 0) return cRT_None;
                s8 state = mStateMachine.mState;
                if (state == 2 || state == 5) {
                    effectUser = mEventPlayer.mEffects;
                    effectName = "Break";
                    if (!effectUser) goto L3A;
                } else {
                    if (state != 3 && state != 4) goto L3A;
                    effectUser = mEventPlayer.mEffects;
                    effectName = "BreakRed";
                    if (!effectUser) goto L3A;
                }
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, effectName);
            L3A:;
                s8 state2 = mStateMachine.mState;
                if (state2 == 6) return cRT_None;
                if (state2 != -1) {
                    StateMachine<EnemyWirtShield>::Exit* exit = mStateMachine.mExit;
                    if (field<s32>(exit, state2 * 8) == 0) {
                        s32 v4 = field<s32>(exit, state2 * 8 + 0x4);
                        if ((v4 & 1) == 0 || v4 == 0) goto L51;
                    }
                    (mStateMachine.mOwner->*exit[state2])(6);
                }
            L51:;
                EventPlayer* events = mStateMachine.mEvents;
                s32 state3 = (u8)mStateMachine.mState;
                mStateMachine.mState = 6;
                mStateMachine.mTimer = 0;
                mStateMachine.mPrevState = state3;
                if (events) {
                    const char* p2 = ((u32)field<s32>(this, 0x8C4) > 6 ? (sead::SafeString*)(field<s32>(this, 0x8C8) + 0xD8) : (sead::SafeString*)field<s32>(this, 0x8C8))->cstr();
                    mStateMachine.mEvents->start(p2);
                }
                s8 state4 = mStateMachine.mState;
                StateMachine<EnemyWirtShield>::Enter* enter = mStateMachine.mEnter;
                if (field<s32>(enter, state4 * 8) == 0) {
                    s32 v9 = field<s32>(enter, state4 * 8 + 0x4);
                    if ((v9 & 1) == 0 || v9 == 0) return cRT_None;
                }
                (mStateMachine.mOwner->*enter[state4])();
                return cRT_None;
            }
            if (!mIsVulnerable) {
                startInvalidEffect(mHit);
                setInvincible(damage->mKind, (s8)damage->mElement);
                if (kind == 5) {
                    bool swordRecoil = sPlayerMgr->startSwordRecoil(&mPosition, false, 0.6f);
                    if (!swordRecoil) goto LB9;
                } else {
                    if (kind != 8) {
                        if (kind != 0xE) goto LB9;
                        playSEAt("SE_WirtShield_ReflectNet", &mPosition, NULL);
                        goto LB9;
                    }
                    bool hasRecoiled = sPlayerMgr->startHammerRecoil(&mPosition, 0.6f);
                    if (!hasRecoiled) goto LB9;
                }
                playSEAt("SE_WirtShield_ReflectSword", &mPosition, NULL);
            LB9:;
                mWobbleTimer = 32;
                return cRT_None;
            }
            if (mLife > 0 && ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3 || reaction == cRT_DrinkPurple || kind == 2)) {
                showHit(mHit, 0xC, 0, 1);
                playAnim(0xD, -1, 0);
                mVelocity.x = 0.0f;
                mVelocity.z = 0.0f;
                return cRT_ZeroKnockBack;
            }
            result = reaction;
            mStatus |= 128;
        }
        return result;
    }
    return cRT_None;
}

void EnemyWirtShield::calc()
{
    sead::Matrix34f matrix;
    s32 effect[2];
    xlink::EventELink* event4;
    const char* effectName;
    xlink::EventELink* event3;
    xlink::EventELink* event5;
    xlink::EventELink* event;
    nw::eft::EmitterSet* emitterSet;
    xlink::EventELink* event2;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 0xA && state != 0xB && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        s8 state2 = mStateMachine.mState;
        s32 effectState = mEffectState;
        if (state2 != effectState) {
            switch (state2) {
            case 1: case 2: case 5:
                if (effectState == 1 || effectState == 2 || effectState == 5) goto LCC;
                event2 = mEffect.mEvent;
                if (event2 && event2->mId == mEffect.mId) {
                    nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
                    if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                    event2->mFlags = event2->mFlags & ~4 | 8;
                }
                effectName = "Popcorn";
                if (mEventPlayer.mEffects) {
                    event3 = mEffect.mEvent;
                    if (!event3 || event3->mId != mEffect.mId) goto LAD;
                    goto L67;
                }
                break;
            case 3:
                event4 = mEffect.mEvent;
                if (event4 && event4->mId == mEffect.mId) {
                    nw::eft::EmitterSet* emitterSet3 = event4->mEffect.mEmitterSet;
                    if (emitterSet3 && event4->mEffect.mCreateId == emitterSet3->mCreateId && emitterSet3->mEmitterNum > 0) emitterSet3->mIsFading = 1;
                    event4->mFlags = event4->mFlags & ~4 | 8;
                }
                effectName = "PopReady";
                if (mEventPlayer.mEffects) {
                    event3 = mEffect.mEvent;
                    if (event3 && event3->mId == mEffect.mId) goto L67;
                    goto LAD;
                }
                break;
            case 4:
                event5 = mEffect.mEvent;
                if (event5 && event5->mId == mEffect.mId) {
                    nw::eft::EmitterSet* emitterSet4 = event5->mEffect.mEmitterSet;
                    if (emitterSet4 && event5->mEffect.mCreateId == emitterSet4->mCreateId && emitterSet4->mEmitterNum > 0) emitterSet4->mIsFading = 1;
                    event5->mFlags = event5->mFlags & ~4 | 8;
                }
                effectName = "PopAttack";
                if (mEventPlayer.mEffects) {
                    event3 = mEffect.mEvent;
                    if (event3 && event3->mId == mEffect.mId) goto L67;
                    goto LAD;
                }
                break;
            case 0: default:
                event = mEffect.mEvent;
                if (!event || event->mId != mEffect.mId) goto LCC;
                emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
                goto LCC;
            }
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
            goto LCC;
        L67:;
            event3->fade();
        LAD:;
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, effectName);
            mEffect = (*(xlink::HandleELink*)effect);
        }
    LCC:;
        s8 state3 = mStateMachine.mState;
        s32 v13 = state3;
        s32 v14 = 7;
        if (v13 != v14) {
            v13 = state3;
            v14 = 8;
        }
        mEffectState = state3;
        if (v13 == v14) {
            applyGravity(&mVelocity.y, true, getGravity());
            if ((touchesWater() || isOnGround()) && mVelocity.y <= 0.0f) mVelocity.y = getGroundVelocityY();
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        s32 wobbleTimer = mWobbleTimer;
        if (wobbleTimer > 0) {
            f32 scale = 1.0f;
            mWobbleTimer = wobbleTimer - 1;
            if (wobbleTimer - 1 < 32 && wobbleTimer - 1 > 0) {
                s32 phase = ((s32)(wobbleTimer - ((s32)(wobbleTimer + ((u32)(wobbleTimer - 1 >> 0x1F) >> 0x1D)) - 1 & ~7)) - 1) * 0xFFFFFF << 5;
                f32* sine = &sSinCosTable[((u32)phase >> 0x18) * 4];
                scale = 1.0f + (*sine + sine[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * 0.33f * (f32)(wobbleTimer - 1) * 0.03125f;
            }
            mEffectScale = scale;
        }
        if (mEffect.mEvent) {
            f32 m = mJointCallback.mRootMatrix.m[0][3];
            f32 effectScale = mEffectScale;
            f32 m2 = mJointCallback.mRootMatrix.m[1][3];
            f32 m3 = mJointCallback.mRootMatrix.m[2][3];
            matrix.m[0][0] = effectScale;
            matrix.m[1][0] = 0.0f;
            matrix.m[2][0] = 0.0f;
            matrix.m[0][1] = 0.0f;
            matrix.m[1][1] = 1.0f;
            matrix.m[2][1] = 0.0f;
            matrix.m[0][2] = 0.0f;
            matrix.m[1][2] = 0.0f;
            matrix.m[2][2] = 1.0f / effectScale;
            matrix.m[2][3] = m3;
            matrix.m[0][3] = m;
            matrix.m[1][3] = m2;
            xlink::EventELink* event6 = mEffect.mEvent;
            if (event6 && event6->mId == mEffect.mId) event6->setMatrix(&matrix);
        }
    }
}

void EnemyWirtShield::executeDie()
{
    mEnemyFlags |= 0x2000;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (!enemyWirtBody) return;
    enemyWirtBody->removeShield(mArgs[1]);
}

EnemyWirtBody* EnemyWirtShield::getBody()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    Actor* actor2 = actor;
    if (actor2) {
        actor = (Actor*)actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyWirtBody::getRuntimeTypeInfoStatic());
        if (actor) actor = actor2;
    }
    return (EnemyWirtBody*)actor;
}

bool EnemyWirtShield::onContact(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState == cState_Shooting) mStateMachine.change(cState_ShotBack);
    return Actor::onContact(contact);
}

void EnemyWirtShield::executeHide()
{
    if (mFlagNums[0] == 0 || isFlagOn(0)) {
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Appear);
        }
    }
}

void EnemyWirtShield::executeWait()
{
    sead::Vector3f toTarget;
    f32 x;
    if (getAnim() == 0xB) {
        if (isAnimEnd()) playAnim(3, -1, 0);
    } else {
        changeAnim(3, -1, 0);
    }
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) {
        sead::Vector3f* shieldPosition = enemyWirtBody->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    turnToPlayer();
    f32 x15 = mTargetPosition.x;
    f32 x16 = mPosition.x - x15;
    f32 x17 = mPosition.y - mTargetPosition.y;
    f32 x18 = mPosition.z - mTargetPosition.z;
    EnemyWirtBody* body6 = (EnemyWirtBody*)bits(__builtin_sqrtf(x16 * x16 + x17 * x17 + x18 * x18));
    if (0x3E4CCCCD <= (s32)body6) {
        toTarget.setSub(mTargetPosition, mPosition);
        mVelocity = toTarget;
        mVelocity.normalize();
        mVelocity.setMul(mVelocity, 0.1f);
        body6 = getBody();
        if (body6) mVelocity.setAdd(mVelocity, body6->mVelocity);
    } else {
        mPosition.x = x15;
        mPosition.y = mTargetPosition.y;
        mPosition.z = mTargetPosition.z;
    }
}

EnemyWirtShield::EnemyWirtShield(ActorParam* param)
    : EnemyBase(param, &sEnemyWirtShieldParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mRootJoint = -1;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_0069B05C);
    mOwnContactDelegate.mOwner = this;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mWobbleTimer = 0;
    mEffect.mEvent = NULL;
    mEffectScale = 1.0f;
    mEffectState = 0;
    mIsVulnerable = false;
    mContactDelegate = (ContactDelegate*)&mOwnContactDelegate;
    s32 rootJoint = mModel->findJoint("skl_root");
    if (rootJoint != 0xFFFF) {
        mJointCallback.mRootJoint = rootJoint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[rootJoint];
        h3dBoneTransform->mFlags |= 16;
    }
    mModel->mJointCallback = &mJointCallback;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) enemyWirtBody->addShield(mArgs[1], mId);
    createAnim(0xF);
    for (s32 i = 0; i < 0xF; i++) {
        addAnim(i, sEnemyWirtShieldAnimNames[i]);
    }
    startAnim();
    playAnim(3, -1, 0);
    updateModel(NULL, 0);
    EnemyWirtBody* enemyWirtBody2 = getBody();
    if (enemyWirtBody2) {
        sead::Vector3f* shieldPosition = enemyWirtBody2->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    mPosition = mTargetPosition;
    mModelScale.x = 1.4f;
    mModelScale.y = 1.4f;
    mModelScale.z = 1.4f;
    mAttackSize = sEnemyWirtShieldAttackSize;
    mBodySize = sEnemyWirtShieldBodySize;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xC;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyWirtShield::enterHide, &EnemyWirtShield::executeHide, &EnemyWirtShield::exitHide);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyWirtShield::enterAppear, &EnemyWirtShield::executeAppear, &EnemyWirtShield::exitAppear);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyWirtShield::enterWait, &EnemyWirtShield::executeWait, NULL);
    mStateMachine.registerState(cState_ShotReady, "cState_ShotReady", &EnemyWirtShield::enterShotReady, &EnemyWirtShield::executeShotReady, NULL);
    mStateMachine.registerState(cState_Shooting, "cState_Shooting", &EnemyWirtShield::enterShooting, &EnemyWirtShield::executeShooting, NULL);
    mStateMachine.registerState(cState_ShotBack, "cState_ShotBack", &EnemyWirtShield::enterShotBack, &EnemyWirtShield::executeShotBack, NULL);
    mStateMachine.registerState(cState_Hookshot, "cState_Hookshot", &EnemyWirtShield::enterHookshot, &EnemyWirtShield::executeHookshot, NULL);
    mStateMachine.registerState(cState_PullWait, "cState_PullWait", &EnemyWirtShield::enterPullWait, &EnemyWirtShield::executePullWait, NULL);
    mStateMachine.registerState(cState_PullBack, "cState_PullBack", &EnemyWirtShield::enterPullBack, &EnemyWirtShield::executePullBack, NULL);
    mStateMachine.registerState(cState_ReturnTarget, "cState_ReturnTarget", &EnemyWirtShield::enterReturnTarget, &EnemyWirtShield::executeReturnTarget, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyWirtShield::enterReaction, &EnemyWirtShield::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyWirtShield::enterDie, &EnemyWirtShield::executeDie, NULL);
    mStateMachine.change(cState_Hide);
    mEffectState = mStateMachine.mState;
    mEnemyFlags &= ~0x1000020;
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(0xE, -1, -1, 0.35f, 0.02f, 0xC, false, 0x7FFF);
    mStunAnim = 0xC;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mPulledHitAttr = getHitAttr(1);
}

EnemyWirtShield::~EnemyWirtShield()
{

}
