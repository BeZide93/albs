#include "Actor/Enemy/EnemyDevilandParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyDeviland.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern u8 data_006962C0[];

void EnemyDeviland::init()
{
    EnemyBase::init();
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** foundActor = sActorMgr2->findNextActor(cActorId_EnemyShadowLink, sActorMgr2->mTable.mActors);
    ActorBase* shadowLink = *foundActor;
    if (shadowLink) mShadowLinkId = shadowLink->mId;
}

bool EnemyDeviland::preCalc()
{
    return Actor::preCalc();
}

void EnemyDeviland::executeAppear()
{
    s32 nextState;
    if (isAnimEnd()) {
        if (!isPlayerInRange(10.0f, 0.0f)) {
            nextState = 2;
        } else {
            if (mIsShooter == 1) {
                mStateMachine.change(cState_Fire);
                return;
            }
            nextState = 1;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyDeviland::enterDie()
{
    die(-1);
    xlink::EventELink* event = mEffect.mEvent;
    if (event && event->mId == mEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

void EnemyDeviland::executeStandby()
{
    if (isFlagOn(0)) mStateMachine.change(cState_AppearReady);
}

void EnemyDeviland::exitFire(s32 next)
{
    mShotNum = 0;
}

void EnemyDeviland::exitHide(s32 next)
{
    mEnemyFlags |= 128;
    enableAttack();
}

void EnemyDeviland::enterFall()
{
    changeAnim(5, -1, 0);
    disableAttack();
}

void EnemyDeviland::enterFire()
{
    playAnim(1, -1, 0);
}

void EnemyDeviland::enterHide()
{
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
    mEnemyFlags &= ~0x82;
}

void EnemyDeviland::enterWait()
{
    playAnim(1, 0, 0);
    if ((u8)mStateMachine.mPrevState == cState_Fire) {
        mWaitTimer.mDuration = 0x5A;
        mWaitTimer.mRate = 0.011111111f;
        mWaitTimer.mTime = 0;
    }
}

void EnemyDeviland::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Standby) return;
    mStateMachine.change(mLife <= 0 ? 0xD : 2);
}

void EnemyDeviland::executeStruggle()
{
    playSE2(sead::SafeString("SE_Deviland_struggle"), NULL);
    if ((s32)mStateMachine.mTimer > 0xB4) mStateMachine.change(cState_StruggleDown);
}

void EnemyDeviland::executeDiveGround()
{
    if (isAnimEnd()) {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mStateMachine.change(cState_Hide);
    }
}

void EnemyDeviland::exitAppear(s32 next)
{
    mEnemyFlags |= 0x84;
}

void EnemyDeviland::enterAppear()
{
    s32 handle[3];
    sead::Vector3f effectPosition;
    f32 x;
    f32 radius;
    mEnemyFlags = mEnemyFlags & ~0x84 | 2;
    playAnim(0, -1, 0);
    if (!mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Doodlebug");
        mEffect = (*(xlink::HandleELink*)handle);
    }
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    effectPosition.x = mPosition.x;
    effectPosition.y = y;
    effectPosition.z = z;
    f32 effectY = y + 0.3f;
    effectPosition.y = effectY;
    if ((u16)mArgs[2] == 0) {
        radius = 3.0f;
    } else {
        radius = 2.0f;
        effectPosition.y = effectY + 0.5f;
    }
    xlink::EventELink* event2 = mEffect.mEvent;
    f32 scale = radius * 0.5555556f;
    if (event2 && event2->mId == mEffect.mId) event2->setPositionAndScale(&effectPosition, scale);
    mSandDiver.useNormalContacts();
    mSandDiver.dive(toInt(getAnimFrameMax()), 0.0f);
}

void EnemyDeviland::executeAppearReady()
{
    if ((s32)mStateMachine.mTimer <= 0x5A) return;
    xlink::EventELink* event = mEffect.mEvent;
    if (event && event->mId == mEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    mStateMachine.change(cState_Appear);
}

void EnemyDeviland::exitStandby(s32 next)
{
    mEnemyFlags |= 0x84;
}

void EnemyDeviland::executeInSandPillar()
{

}

void EnemyDeviland::enterReaction()
{

}

void EnemyDeviland::enterStruggle()
{
    changeAnim(5, 9, 0);
    setKnockBackTurn(0, 0x7FFF);
}

void EnemyDeviland::executeOnSandPillar()
{
    if (!sActorMgr->mTable.findById(mSandPillarId)) {
        mSandPillarId = 0;
        mStateMachine.change(cState_Struggle);
    }
}

void EnemyDeviland::executeStruggleDown()
{
    if (isAnimFrame(30.0f)) mSandDiver.dive(toInt(getAnimFrameMax()), 1.5f);
    if (isAnimEnd()) mStateMachine.change(cState_Hide);
}

void EnemyDeviland::pushShadowLink()
{
    sead::Vector3f push;
    sead::Vector3f offset;
    f32 radius = (u16)mArgs[2] == 0 ? 3.0f : 2.0f;
    Actor* actor = sActorMgr->mTable.findById(mShadowLinkId);
    if (actor) {
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
        if (enemyShadowLink) {
            offset.setSub(enemyShadowLink->mPosition, mPosition);
            f32 dx = offset.x;
            f32 dy = offset.y;
            f32 dz = offset.z;
            Actor* actor2 = sActorMgr->mTable.findById(mShadowLinkId);
            if (actor2) {
                bool isInSameHeight = isInHeight(sead::DynamicCast<Actor>(actor2)->mPosition.y, 0.0f);
                if (isInSameHeight && radius * radius > dx * dx + dy * dy + dz * dz) {
                    s32 state = (u8)mStateMachine.mState;
                    if (state == 1 || state == 2 || state == 5 || state == 6) {
                        push.setSub(mPosition, enemyShadowLink->mPosition);
                        push.normalize();
                        push.setMul(push, 0.05f);
                        enemyShadowLink->accelerate(&push);
                    }
                }
            }
        }
    }
}

void EnemyDeviland::exitDiveGround(s32 next)
{
    mEnemyFlags |= 0x84;
}

void EnemyDeviland::enterDiveGround()
{
    mEnemyFlags &= ~0x84;
    playAnim(2, -1, 0);
    mSandDiver.dive(toInt(getAnimFrameMax()), 1.5f);
}

void EnemyDeviland::turnToPlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    f32 dz;
    f32 dx;
    s32 playerAngle;
    switch ((u8)mStateMachine.mState) {
    case 1: case 2: case 3: case 4: case 5: case 6:
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        dz = toPlayer.z;
        dx = toPlayer.x;
        if (dz == 0.0f && dx == 0.0f) {
            playerAngle = 0;
        } else if (!(dz >= 0.0f)) {
            if (!(dx >= 0.0f)) {
                if (!(dz <= dx)) {
                    playerAngle = (s32)(s32)0xC0000000 - atanTable(dz / dx);
                } else {
                    playerAngle = atanTable(dx / dz) + (s32)(s32)0x80000000;
                }
            } else if (!(-dz >= dx)) {
                playerAngle = atanTable(-dz / dx) + 0x40000000;
            } else {
                playerAngle = (s32)(s32)0x80000000 - atanTable(dx / -dz);
            }
        } else if (!(dx >= 0.0f)) {
            if (!(dz >= -dx)) {
                playerAngle = atanTable(dz / -dx) + (s32)(s32)0xC0000000;
            } else {
                playerAngle = -atanTable(-dx / dz);
            }
        } else if (!(dz >= dx)) {
            playerAngle = 0x40000000 - atanTable(dz / dx);
        } else {
            playerAngle = atanTable(dx / dz);
        }
        chase(&mAngle, playerAngle, sEnemyDevilandTurnSpeed);
        break;
    case 0: default:
        break;
    }
}

void EnemyDeviland::exitAppearReady(s32 next)
{
    mEnemyFlags |= 128;
}

void EnemyDeviland::enterAppearReady()
{
    s32 handle[3];
    sead::Vector3f effectPosition;
    f32 x = mStartPosition.x;
    f32 startY = mStartPosition.y;
    f32 startZ = mStartPosition.z;
    mPrevPosition.x = x;
    f32 hiddenY = startY - 1.5f;
    mPrevPosition.y = hiddenY;
    mPrevPosition.z = startZ;
    mPosition.x = x;
    mPosition.y = hiddenY;
    mPosition.z = startZ;
    if (!mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Appear");
        mEffect = (*(xlink::HandleELink*)handle);
    }
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    effectPosition.x = mPosition.x;
    effectPosition.y = y2;
    effectPosition.z = z2;
    effectPosition.y = y2 + 1.8f;
    xlink::EventELink* event2 = mEffect.mEvent;
    if (event2 && event2->mId == mEffect.mId) event2->setPosition(&effectPosition);
    mEnemyFlags &= ~128;
}

void EnemyDeviland::exitInSandPillar(s32 next)
{

}

void EnemyDeviland::exitOnSandPillar(s32 next)
{

}

void EnemyDeviland::exitStruggleDown(s32 next)
{
    mEnemyFlags |= 128;
    setKnockBackTurn(-1, 0x7FFF);
}

void EnemyDeviland::enterInSandPillar()
{
    playAnim(5, -1, 0);
}

void EnemyDeviland::enterOnSandPillar()
{
    changeAnim(5, -1, 0);
}

void EnemyDeviland::enterStruggleDown()
{
    mEnemyFlags &= ~128;
    playAnim(6, -1, 0);
}

void EnemyDeviland::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_ZeroKnockBack) return;
    playAnim(4, -1, 0);
}

EnemyReactionKind EnemyDeviland::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind newReaction;
    s32 prevState;
    if (reaction == cRT_HammerFlatDie) return reaction;
    s8 state = mStateMachine.mState;
    if (state == 0xC) {
        EnemyReaction* reaction2 = mReaction;
        s32 state2 = (u8)reaction2->mStateMachine.mState;
        if (state2 == 7 || state2 == 6 || state2 == 5 || state2 == 0xA) {
            if ((u8)damage->mKind == 8) goto L3E;
            if (damage->mDamage != 0) goto L2E;
        }
        prevState = (u8)reaction2->mStateMachine.mPrevState;
        if ((prevState != 7 && prevState != 6 && prevState != 5 && prevState != 0xA) || state2 != 2) goto L45;
        if ((u8)damage->mKind != 8) {
            if (damage->mDamage == 0) goto L45;
            goto L2E;
        }
    L3E:;
        setLife(0);
        return cRT_HammerFlatDie;
    L2E:;
        setLife(0);
        setDieKnockBack(9, -1, 0, -1.0f, -1.0f, -1, false, 0x7FFF);
        newReaction = cRT_KnockBack;
        return newReaction;
    }
L45:;
    s8 kind = damage->mKind;
    if (state == 0xA || state == 9 || state == 7 || state == 8) {
        if (damage->mDamage != 0) {
            setLife(0);
            if ((u8)damage->mKind == 8) {
                newReaction = cRT_HammerFlatDie;
                return newReaction;
            }
            setDieKnockBack(9, -1, 0, -1.0f, -1.0f, -1, false, 0x7FFF);
            return reaction;
        }
    } else {
        if (kind == 8 || kind == 0xC) {
            mInvincibleTimer.mDuration = 0x32;
            mInvincibleTimer.mRate = 0.02f;
            mInvincibleTimer.mTime = 0;
            return cRT_ZeroKnockBack;
        }
        if (reaction == cRT_Launch || reaction == cRT_DalianFaint || kind == 16) return cRT_ZeroKnockBack;
    }
    if (((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) || mLife <= 0) {
        if (reaction == cRT_AttackBack) {
            newReaction = cRT_None;
            return newReaction;
        }
        if (reaction != cRT_IceKnockBack) {
            newReaction = reaction;
            return newReaction;
        }
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
        }
        return cRT_IceFreeze;
    }
    return cRT_ZeroKnockBack;
}

bool EnemyDeviland::onCollide(ContactInfo* contact)
{
    s8 state = mStateMachine.mState;
    s32 otherId = contact->mOtherId;
    if (state == 1 || state == 6 || state == 0xA || state == 0xB) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_ObjSandPillar) {
                s32 sandPillarId = mSandPillarId;
                if ((sandPillarId == 0 || sandPillarId != otherId) && isGroundContact(&contact->mAttribute, &contact->mNormal, false)) {
                    mSandPillarId = otherId;
                    s8 state2 = mStateMachine.mState;
                    if (state2 != 8) {
                        if (state2 != -1) {
                            StateMachine<EnemyDeviland>::Exit* exit = mStateMachine.mExit;
                            if (field<s32>(exit, state2 * 8) == 0) {
                                s32 v = field<s32>(exit, state2 * 8 + 0x4);
                                if ((v & 1) == 0 || v == 0) goto L3F;
                            }
                            (mStateMachine.mOwner->*exit[state2])(8);
                        }
                    L3F:;
                        EventPlayer* events = mStateMachine.mEvents;
                        s32 state3 = (u8)mStateMachine.mState;
                        mStateMachine.mState = 8;
                        mStateMachine.mTimer = 0;
                        mStateMachine.mPrevState = state3;
                        if (events) {
                            const char* p = ((u32)field<s32>(this, 0x8C4) > 8 ? (sead::SafeString*)(field<s32>(this, 0x8C8) + 0x120) : (sead::SafeString*)field<s32>(this, 0x8C8))->cstr();
                            mStateMachine.mEvents->start(p);
                        }
                        s8 state4 = mStateMachine.mState;
                        StateMachine<EnemyDeviland>::Enter* enter = mStateMachine.mEnter;
                        if (field<s32>(enter, state4 * 8) == 0) {
                            s32 v6 = field<s32>(enter, state4 * 8 + 0x4);
                            if ((v6 & 1) == 0 || v6 == 0) return EnemyBase::onCollide(contact);
                        }
                        (mStateMachine.mOwner->*enter[state4])();
                    }
                }
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyDeviland::calc()
{
    s32 b2c[3];
    sead::Vector3f push;
    turnToPlayer();
    bool isPlayerNear = isPlayerInRange((u16)mArgs[2] == 0 ? 3.0f : 2.0f, 0.0f);
    if (isPlayerNear) {
        s32 state = (u8)mStateMachine.mState;
        if (state == 1 || state == 2 || state == 5 || state == 6) {
            push.setSub(mPosition, *Actor::getPlayerPosition());
            push.normalize();
            push.setMul(push, 0.05f);
            field<s32>(b2c, 0x0) = 0;
            sPlayerMgr->addCarryMove(&push, (s32*)b2c);
        }
    }
    pushShadowLink();
    bool isActive = updateDamage();
    if (!isActive) return;
    s8 state2 = mStateMachine.mState;
    if (state2 != 0xC && state2 != 0xD && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mSandDiver.update();
    s32 isAbove = mSandDiver.mState >= cSandDiverState_Above ? 1 : 0;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = isAbove != 0 ? enemyFlags | 16 : enemyFlags & ~16;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    mSandDiver.collide(&mVelocity);
    updateModel(NULL, 0);
}

void EnemyDeviland::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyDeviland::executeFall()
{
    if (isOnGround()) mStateMachine.change(cState_Struggle);
}

void EnemyDeviland::executeFire()
{
    sead::Vector3f shotPosition;
    s32 ownerId[2];
    f32 x;
    if (isPlayerInRange(8.0f, 0.0f) || !isPlayerInRange(10.0f, 0.0f)) {
        if (!isPlayerInRange(10.0f, 0.0f)) {
            mStateMachine.change(cState_DiveGround);
        } else {
            updateDirections();
            if ((s32)mStateMachine.mTimer > 0x5A || (u8)mStateMachine.mPrevState == cState_Reaction) {
                if (getAnim() != 1) {
                    if (isAnimFrame(23.0f)) {
                        s32 mouthJoint = mMouthJoint;
                        sead::Matrix34f* mouthMatrix = &mModel->mSkeletonState->mMatrices[mouthJoint];
                        shotPosition.x = mouthMatrix->m[0][3];
                        shotPosition.y = mouthMatrix->m[1][3];
                        shotPosition.z = mouthMatrix->m[2][3];
                        shotPosition.setMulAdd(0.6f, mForward, shotPosition);
                        shotPosition.y -= 0.3f;
                        field<s32>(ownerId, 0x0) = mId;
                        createEnemyShot(&shotPosition, mAngle, (s32*)ownerId, cEnemyShotKind_FireBall, 0);
                        mShotNum++;
                        goto L62;
                    }
                    if (!isAnimEnd()) goto L62;
                }
                playAnim(3, 0, 0);
            }
        L62:;
            if (mShotNum >= 3) goto L65;
        }
        return;
    }
L65:;
    mStateMachine.change(cState_Wait);
}

void EnemyDeviland::executeHide()
{
    if ((s32)mStateMachine.mTimer > 0x78 && isPlayerInRange(10.0f, 0.0f)) mStateMachine.change(cState_AppearReady);
}

void EnemyDeviland::executeWait()
{
    if ((u8)mStateMachine.mPrevState == cState_Fire) {
        u32 time = mWaitTimer.mTime;
        if (time < mWaitTimer.mDuration) {
            mWaitTimer.mTime = (s32)time + 1;
            return;
        }
    } else if ((s32)mStateMachine.mTimer <= 0xF0) {
        return;
    }
    mStateMachine.change(cState_DiveGround);
}

EnemyDeviland::EnemyDeviland(ActorParam* param)
    : EnemyBase(param, &sEnemyDevilandParam), mSandDiver(this, &mPosition, false, 1.5f, 0.5f)
{
    mStateMachine.mOwner = NULL;
    mIsShooter = false;
    mSandPillarId = 0;
    mShadowLinkId = 0;
    mMouthJoint = 0;
    mShotNum = 0;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_006962C0);
    mCollideDelegate.mOwner = this;
    mEffect.mEvent = NULL;
    Course course = sStageMgr->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    mModel->mBoundRadius = 3.5f;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(0xA);
    for (s32 i = 0; i < 0xA; i++) {
        addAnim(i, sEnemyDevilandAnimNames[i]);
    }
    startAnim();
    playAnim(2, -1, 0);
    setAnimFrame(getAnimFrameMax());
    updateAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xE;
    mStateMachine.initialize(this, 14);
    mStateMachine.registerState(cState_Standby, "cState_Standby", &EnemyDeviland::enterStandby, &EnemyDeviland::executeStandby, &EnemyDeviland::exitStandby);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyDeviland::enterWait, &EnemyDeviland::executeWait, NULL);
    mStateMachine.registerState(cState_DiveGround, "cState_DiveGround", &EnemyDeviland::enterDiveGround, &EnemyDeviland::executeDiveGround, &EnemyDeviland::exitDiveGround);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyDeviland::enterHide, &EnemyDeviland::executeHide, &EnemyDeviland::exitHide);
    mStateMachine.registerState(cState_AppearReady, "cState_AppearReady", &EnemyDeviland::enterAppearReady, &EnemyDeviland::executeAppearReady, &EnemyDeviland::exitAppearReady);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyDeviland::enterAppear, &EnemyDeviland::executeAppear, &EnemyDeviland::exitAppear);
    mStateMachine.registerState(cState_Fire, "cState_Fire", &EnemyDeviland::enterFire, &EnemyDeviland::executeFire, &EnemyDeviland::exitFire);
    mStateMachine.registerState(cState_InSandPillar, "cState_InSandPillar", &EnemyDeviland::enterInSandPillar, &EnemyDeviland::executeInSandPillar, &EnemyDeviland::exitInSandPillar);
    mStateMachine.registerState(cState_OnSandPillar, "cState_OnSandPillar", &EnemyDeviland::enterOnSandPillar, &EnemyDeviland::executeOnSandPillar, &EnemyDeviland::exitOnSandPillar);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyDeviland::enterFall, &EnemyDeviland::executeFall, NULL);
    mStateMachine.registerState(cState_Struggle, "cState_Struggle", &EnemyDeviland::enterStruggle, &EnemyDeviland::executeStruggle, NULL);
    mStateMachine.registerState(cState_StruggleDown, "cState_StruggleDown", &EnemyDeviland::enterStruggleDown, &EnemyDeviland::executeStruggleDown, &EnemyDeviland::exitStruggleDown);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyDeviland::enterReaction, &EnemyDeviland::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyDeviland::enterDie, &EnemyDeviland::executeDie, NULL);
    if ((u16)mArgs[1] == 1) mIsShooter = true;
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_Hide);
    } else {
        bool isDead = isFlagOn(0);
        if (isDead) {
            mIsDead = true;
        } else {
            mStateMachine.change(cState_Standby);
        }
    }
    setDieKnockBack(4, -1, -1, 0.0f, 0.0f, 0, false, 0x7FFF);
    mEnemyFlags |= 0x8000;
    mMouthJoint = mModel->findJoint("mouth");
    mSandDiver.mLiftDuration = 0x3C;
    mSandDiver.mBreaksSandPillars = true;
    mSandDiver.mIsLiftedOnSandPillar = true;
    disablePush();
    setLaunchAnim(8, -1);
    setSandPillarAnims(5, -1);
    setFaintKnockBackRate(0.0f);
    setKnockBackTurn(-1, 0x7FFF);
}

EnemyDeviland::~EnemyDeviland()
{

}

f32 EnemyDeviland::getAttackRate(bool isFirst)
{
    return mIsCrossBattle ? 0.5f : 1.0f;
}
