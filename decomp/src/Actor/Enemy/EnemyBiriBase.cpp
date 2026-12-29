#include "Actor/Enemy/EnemyBiriBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriType.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00695470;
extern s32 data_00695474;
extern s32 data_00695478;
extern s32 data_0069547C;
extern s32 data_00726DC8;
extern s32 data_00726DCC;

void EnemyBiriBase::enterWalk()
{
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari) setVelocity(mMoveAngle, 0.01f);
    if (getAnim() == 3) {
        changeAnim(0, 0x14, 0);
    } else {
        changeAnim(0, 8, 0);
    }
    changeHitAttr(mDefaultHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
}

void EnemyBiriBase::executeReaction()
{
    f32 x;
    if ((u8)mReaction->mStateMachine.mState != cState_Walk) return;
    mModelScale.x = 1.0f;
    mModelScale.y = 1.0f;
    mModelScale.z = 1.0f;
    mStateMachine.change(mLife <= 0 ? 7 : 0);
}

void EnemyBiriBase::enterAfter()
{
    f32 x;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari || mIsFocused) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    playAnim(3, 4, 0);
    changeHitAttr(mDefaultHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_EnemyGigabari) playSE(sead::SafeString("SE_Gigabari_ELEC_END"), NULL);
}

void EnemyBiriBase::enterCheck()
{
    mEnemyFlags &= (-0x3C0);
    mViewDistanceSq = -1.0f;
}

void EnemyBiriBase::enterReady()
{
    f32 x;
    CollisionShape* attackShape;
    s32 shapeFlags;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari || mIsFocused) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    playAnim(1, 4, 0);
    if ((u8)mStateMachine.mPrevState == cState_Appear) {
        changeHitAttr(mSparkHitAttr);
        attackShape = mAttackShape;
        shapeFlags = attackShape->mFlags | 0x20000;
    } else {
        changeHitAttr(mDefaultHitAttr);
        attackShape = mAttackShape;
        shapeFlags = attackShape->mFlags & ~0x20000;
    }
    attackShape->mFlags = shapeFlags;
}

void EnemyBiriBase::enterSpark()
{
    f32 rate;
    s32 startTime;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari || mIsFocused) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        if (mIsFocused) {
            rate = 0.011111111f;
            startTime = 0;
            mStateTimer.mDuration = 0x5A;
            goto L1A;
        }
    }
    startTime = 0;
    rate = 0.0055555557f;
    mStateTimer.mDuration = 0xB4;
L1A:;
    mStateTimer.mRate = rate;
    mStateTimer.mTime = startTime;
    playAnim(2, 4, 0);
    changeHitAttr(mSparkHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x20000;
    s32 quarterSeconds = ((s32)getRandom()->getU32(2) + 2) * 0xF;
    mWalkTimer.mDuration = quarterSeconds << 2;
    if (quarterSeconds << 2 == 0) {
        mWalkTimer.mRate = 0.0f;
    } else {
        mWalkTimer.mRate = 1.0f / (f32)(u32)(quarterSeconds << 2);
    }
    mWalkTimer.mTime = 0;
}

void EnemyBiriBase::executePreAppeal()
{
    if (!mIsFocused) return;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Ready);
}

void EnemyBiriBase::updateWobble()
{
    s32 wobbleFrames = mWobbleFrames;
    if (wobbleFrames > 0) {
        mWobbleFrames = wobbleFrames - 1;
        f32 scale = 1.0f;
        if (wobbleFrames - 1 < 0x18 && wobbleFrames - 1 > 0) {
            s32 phase = ((s32)(wobbleFrames - ((s32)(wobbleFrames + ((u32)(wobbleFrames - 1 >> 0x1F) >> 0x1D)) - 1 & ~7)) - 1) * 0xFFFFFF << 5;
            f32* entry = &sSinCosTable[((u32)phase >> 0x18) * 4];
            scale = 1.0f + (*entry + entry[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        }
        mModelScale.x = scale;
        mModelScale.y = 1.0f / scale;
        mModelScale.z = scale;
    }
}

f32 EnemyBiriBase::getDamageRate(HitInfo* hit)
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

void EnemyBiriBase::enterAppear()
{
    sead::Vector3f direction;
    f32 x;
    mEnemyFlags &= ~32;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    mPosition.setAdd(mPosition, direction);
    direction.x = 0.0f;
    direction.y = 0.0f;
    sinCos(&direction.y, (f32*)&direction, mStartAngleY);
    f32 directionX = direction.y;
    mVelocity.z = direction.x;
    mVelocity.x = directionX;
    mVelocity.y = 0.0f;
    if ((u16)mArgs[2] == 0) {
        mAppearVelocity.setMul(mVelocity, 0.02f);
        mVelocity.setMul(mVelocity, 0.015f);
    } else {
        mAppearVelocity.setMul(mVelocity, 0.04f);
        mVelocity.setMul(mVelocity, 0.05f);
    }
    playAnim(8, 2, 0);
    changeHitAttr(mSparkHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x20000;
    mAngle = 0;
    s32 frameNum = toInt(getAnimFrameMax());
    mAppearTimer.mDuration = frameNum;
    if (frameNum == 0) {
        mAppearTimer.mRate = 0.0f;
    } else {
        mAppearTimer.mRate = 1.0f / (f32)(u32)frameNum;
    }
    mAppearTimer.mTime = 0;
}

void EnemyBiriBase::executePostAppeal()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mNeedsFocus = false;
    }
    if (mIsFocused) return;
    mStateMachine.change(cState_Walk);
}

void EnemyBiriBase::enterAppear2()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, 4, 0);
    changeHitAttr(mSparkHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x20000;
}

void EnemyBiriBase::enterReaction()
{
    changeHitAttr(mDefaultHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mEnemyFlags |= 0x30;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari) {
        s32 quarterSeconds = ((s32)getRandom()->getU32(2) + 2) * 0xF;
        mWalkTimer.mDuration = quarterSeconds << 2;
        if (quarterSeconds << 2 == 0) {
            mWalkTimer.mRate = 0.0f;
        } else {
            mWalkTimer.mRate = 1.0f / (f32)(u32)(quarterSeconds << 2);
        }
        mWalkTimer.mTime = 0;
    }
}

void EnemyBiriBase::enterPreAppeal()
{
    changeAnim(0, -1, 0);
    changeHitAttr(mDefaultHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
    mNeedsFocus = true;
}

void EnemyBiriBase::enterPostAppeal()
{
    playAnim(0, 0x14, 0);
    changeHitAttr(mDefaultHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 0.0f;
    mStateTimer.mTime = 0;
}

void EnemyBiriBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(4, -1, 0);
}

EnemyReactionKind EnemyBiriBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 newReaction;
    if (reaction != cRT_AttackBack) {
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyGigabari && mLife <= 0 && reaction == cRT_IceBreak) {
            newReaction = 0x11;
            return (EnemyReactionKind)newReaction;
        }
        s8 kind = damage->mKind;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && !sPlayerMgr2->isInvincible()) {
            Collider* attack = mAttack;
            if ((u8)attack->mAttr.mDamageKind == 6) {
                if (kind == 5) {
                    if (damage->mSwordKind == 4) goto L25;
                } else if (kind != 8) {
                    if (kind == 0x11) goto L8D;
                    goto L25;
                }
                sPlayerMgr->damageWithElectricity(-attack->mAttr.mDamage);
                goto L8D;
            }
        }
    L25:;
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyGigabari || mLife <= 0 || ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3)) {
            mStatus |= 128;
            return reaction;
        }
        showHit(mHit, 0xC, 1, 1);
        s8 state = mStateMachine.mState;
        if (state != 0) {
            if (state != -1) {
                StateMachine<EnemyBiriBase>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 exitOffset = field<s32>(exit, state * 8 + 0x4);
                    if ((exitOffset & 1) == 0 || exitOffset == 0) goto L4F;
                }
                (mStateMachine.mOwner->*exit[state])(0);
            }
        L4F:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 prevState = (u8)mStateMachine.mState;
            mStateMachine.mState = 0;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = prevState;
            if (events) {
                const char* stateName = ((sead::SafeString*)field<s32>(this, 0x8E8))->cstr();
                mStateMachine.mEvents->start(stateName);
            }
            s8 state3 = mStateMachine.mState;
            StateMachine<EnemyBiriBase>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, state3 * 8) == 0) {
                s32 enterOffset = field<s32>(enter, state3 * 8 + 0x4);
                if ((enterOffset & 1) == 0 || enterOffset == 0) goto L8B;
            }
            (mStateMachine.mOwner->*enter[state3])();
        }
    L8B:;
        mWobbleFrames = 0x18;
    }
L8D:;
    newReaction = 0;
    return (EnemyReactionKind)newReaction;
}

void EnemyBiriBase::calc()
{
    s32 pulseKind;
    if (mNeedsFocus) mKeepsCameraFocus = true;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGigabari && (mEnemyFlags & 128) != 0) {
        if (checkHitInRoom(mBodyShape, NULL, 0x200, NULL, NULL)) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.6f);
        if (checkHitInRoom(mBodyShape, NULL, 0x400, NULL, NULL)) sPlayerMgr->startHammerRecoil(&mPosition, 0.6f);
    }
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 7 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        move();
        updateCollision();
        mPosition.y = mPrevPosition.y;
        updateModel(NULL, 0);
        updateWobble();
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_EnemyGigabari) {
            f32 lifeRate_ = getLifeRate();
            if (lifeRate_ > 0.2f) {
                if (lifeRate_ > 0.4f) return;
                pulseKind = 1;
                if (mLife > 0) goto L8A;
            } else {
                pulseKind = 2;
                if (mLife > 0) goto L8A;
            }
            pulseKind = 0;
        L8A:;
            mPulseKind = pulseKind;
        }
    }
}

void EnemyBiriBase::executeDie()
{
    s32 newParam[177];
    f32 b2f4;
    f32 b2f0;
    sead::Vector3f vector;
    s32 flags;
    ActorParam* actorParam;
    s32 actorId2;
    f32 x;
    if (wasFrozen()) {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyGigabari) goto L54;
    }
    actorId2 = getActorId();
    if (actorId2 != cActorId_EnemyBiri) {
        s32 actorId3 = getActorId();
        if (actorId3 != cActorId_EnemyKatabiri) {
            s32 actorId4 = getActorId();
            if (actorId4 != cActorId_EnemyBari) {
                s32 actorId5 = getActorId();
                if (actorId5 != cActorId_EnemyKatabari) goto L28;
            }
            if ((u8)(u16)mArgs[1] == 0) goto L54;
        L28:;
            s32 childNum = 2;
            s32 actorId7 = getActorId();
            s32 splitKind = (u16)mArgs[0];
            if (actorId7 == cActorId_EnemyGigabari) childNum = 16;
            if (splitKind == 1) {
                for (s32 i = 0; i < childNum; i++) {
                    s32 actorId8 = getActorId();
                    if (actorId8 != cActorId_EnemyBari) {
                        actorParam = ((ActorParam*)&mParamProfile)->addCopyToMap(cActorId_EnemyKatabiri);
                    } else {
                        actorParam = ((ActorParam*)&mParamProfile)->addCopyToMap(cActorId_EnemyBiri);
                    }
                    if (actorParam) {
                        actorParam->mArgs[3] = 1;
                        actorParam->mAngleY = 0x40000000 / childNum * ((i << 2) + 2) + mAngle;
                        actorParam->mPosition = mPosition;
                        actorParam->mParentId = mId;
                        b2f4 = 0.0f;
                        b2f0 = 0.0f;
                        sinCos(&b2f0, &b2f4, actorParam->mAngleY);
                        f32 x13 = b2f4 * 0.01f;
                        vector.x = b2f0 * 0.01f;
                        vector.y = 0.0f;
                        vector.z = x13;
                        actorParam->mPosition.setSub(actorParam->mPosition, vector);
                        sActorMgr->spawn(actorParam, 0);
                        actorParam->mPosition = mStartPosition;
                        actorParam->mPosition.setSub(actorParam->mPosition, vector);
                        if (mLinkCount != 0) {
                            s16 v6 = mLinks[0];
                            ActorParam* checkerParam = sMapMgr->mRooms->addHolocaustLink(v6, actorParam->mPlacementId);
                            if (checkerParam) {
                                ActorBase* checkerActor = sActorMgr->mTable.findByPlacementId(v6, 0);
                                if (checkerActor) {
                                    if ((data_00726DC8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726DC8) != 0) data_00726DCC = (s32)data_006F64F4;
                                    ActorBase* checker = (ActorBase*)checkerActor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726DCC);
                                    if (checker) checker = checkerActor;
                                    if (checker) ((TagHolocaustChecker*)checker)->setLinks(checkerParam);
                                }
                            }
                        }
                    }
                }
            } else {
                s32 j = 0;
                if (childNum > 0) {
                    s32 v12 = 0x40000000 / childNum;
                    do {
                        ((ActorParam*)newParam)->mAngleY = 0;
                        ((ActorParam*)newParam)->mAngleZ = 0;
                        ((ActorParam*)newParam)->mAngleX = 0;
                        ((ActorParam*)newParam)->mPlacementType = 0;
                        ((ActorParam*)newParam)->mParentId = 0;
                        field<s32>(((ActorParam*)newParam), 0x2C0) = 0;
                        ((ActorParam*)newParam)->reset();
                        s32 actorId9 = getActorId();
                        if (actorId9 != cActorId_EnemyBari) {
                            ((ActorParam*)&mParamProfile)->copyTo(((ActorParam*)newParam), cActorId_EnemyKatabiri);
                        } else {
                            ((ActorParam*)&mParamProfile)->copyTo(((ActorParam*)newParam), cActorId_EnemyBiri);
                        }
                        ((ActorParam*)newParam)->mPosition = mPosition;
                        s32 angle = mAngle;
                        ((ActorParam*)newParam)->mArgs[3] = 1;
                        ((ActorParam*)newParam)->mAngleY = v12 * ((j << 2) + 2) + angle;
                        ((ActorParam*)newParam)->mParentId = mId;
                        sActorMgr->spawn(((ActorParam*)newParam), 0);
                        j++;
                    } while (j < childNum);
                }
            }
            s32 actorId10 = getActorId();
            if (actorId10 != cActorId_EnemyGigabari) {
                mEnemyFlags |= 0x2000;
                playSE(sead::SafeString("SE_Bari_DIVIDE"), NULL);
                return;
            }
            mStateMachine.change(cState_Check);
            playSE(sead::SafeString("SE_Gigabari_DIVIDE"), NULL);
            return;
        }
    }
L54:;
    s32 parentId = mParentId;
    if (parentId == 0) {
        mEnemyFlags |= 0x1000;
        return;
    }
    Actor* actor = sActorMgr->mTable.findById(parentId);
    if (actor) {
        s32 actorId6 = actor->getActorId();
        if (actorId6 == cActorId_EnemyGigabari) {
            flags = mEnemyFlags | 0x2000;
            goto L67;
        }
    }
    flags = mEnemyFlags | 0x1000;
L67:;
    mEnemyFlags = flags;
}

bool EnemyBiriBase::onCollide(ContactInfo* contact)
{
    s32 isHit = EnemyBase::onCollide(contact);
    if (isHit != 0 && (u8)mStateMachine.mState == cState_Walk) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            s32 wallAngle = angleOf(contact->mNormal);
            s32 moveAngle = mMoveAngle;
            s32 turn = wallAngle - (moveAngle + (s32)(s32)0x80000000);
            if ((u32)(turn + 0x3FFFFFFF) < 0x7FFFFFFF) mTargetMoveAngle = turn + moveAngle + turn + (s32)(s32)0x80000000;
        }
    }
    return isHit;
}

void EnemyBiriBase::executeWalk()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGigabari) {
        s32 targetMoveAngle = mTargetMoveAngle;
        if (!mIsReturning) {
            if (chase(&mMoveAngle, targetMoveAngle, 0x16C16C0)) {
                u32 v2 = getRandom()->getU32(0x40000000);
                mTargetMoveAngle = v2 + mMoveAngle + (s32)(s32)0xE0000000;
            }
        } else if (chase(&mMoveAngle, targetMoveAngle, 0x2D82D80)) {
            u32 v4 = getRandom()->getU32(0x15555555);
            mTargetMoveAngle = v4 - (0x15555555 >> 1) + mMoveAngle;
        }
        f32 x = mPosition.x - mStartPosition.x;
        f32 x2 = mPosition.z - mStartPosition.z;
        f32 x3 = mPosition.y - mStartPosition.y;
        bool isReturning = mIsReturning;
        if (__builtin_sqrtf(x * x + x3 * x3 + x2 * x2) < 1.5f) {
            if (isReturning) mIsReturning = false;
        } else if (!isReturning) {
            vector.setSub(mStartPosition, mPosition);
            vector2 = vector;
            mTargetMoveAngle = angleOf(vector2);
            mIsReturning = true;
        }
        setVelocity(mMoveAngle, 0.01f);
        approach(&mAngle, 0, 0.02f);
    } else {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            vector3.setSub(*sPlayerMgr2->mPlayerPosition, mPosition);
            vector4 = vector3;
            mTargetMoveAngle = angleOf(vector4);
        }
        chase(&mMoveAngle, mTargetMoveAngle, 0xB60B60);
        setVelocity(mMoveAngle, 0.02f);
        mAngle = mMoveAngle;
    }
    u32 time = mWalkTimer.mTime;
    if (time < mWalkTimer.mDuration) {
        mWalkTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Ready);
    }
}

EnemyBiriBase::EnemyBiriBase(ActorParam* param, EnemyParam* enemyParam)
    : EnemyBiriType(param, enemyParam)
{
    f32 x;
    f32 offsetZ;
    u32 angle;
    mWalkTimer.mDuration = 0xFFFF;
    mWalkTimer.mRate = 0.000015259022f;
    mWalkTimer.mTime = 0;
    mStateTimer.mDuration = 0xFFFF;
    mStateTimer.mRate = 0.000015259022f;
    mStateTimer.mTime = 0;
    mTargetMoveAngle = 0;
    mMoveAngle = 0;
    mStateMachine.mOwner = NULL;
    s32 v = data_00695470;
    mOwnCollisionDelegate.mFunction[1] = data_00695474;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v;
    mIsReturning = false;
    mAppearTimer.mDuration = 0xFFFF;
    mAppearTimer.mRate = 0.000015259022f;
    mAppearTimer.mTime = 0;
    mIsSplit = (u16)param->mArgs[3] != 0 ? 1 : 0;
    mRemainingNum = 1;
    mWobbleFrames = 0;
    mIsFocused = false;
    mNeedsFocus = false;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGigabari && sStageMgr->mLocation.mCourse == cCourse_DungeonGanon) setLife(getLifeMax() << 1);
    s32 v3 = data_00695478;
    s32 v4 = data_0069547C;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v3;
    mOwnCollisionDelegate.mFunction[1] = v4;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    if (!mIsSplit) mModelOffset.y = 0.8f;
    mSparkHitAttr = getHitAttr(1);
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_EnemyGigabari) {
        angle = mAngle;
    } else {
        angle = getRandom()->getU32();
    }
    mTargetMoveAngle = angle;
    mMoveAngle = angle;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyBiriAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    createMaterialAnim(1);
    s32 actorId3 = getActorId();
    if (actorId3 != cActorId_EnemyBiri) {
        s32 actorId4 = getActorId();
        if (actorId4 != cActorId_EnemyKatabiri) {
            addMaterialAnim(0, "Bari");
            goto L9D;
        }
    }
    addMaterialAnim(0, "Biri");
L9D:;
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    s32 actorId5 = getActorId();
    if (actorId5 != cActorId_EnemyBiri) {
        s32 actorId6 = getActorId();
        if (actorId6 != cActorId_EnemyKatabiri) {
            s32 actorId7 = getActorId();
            if (actorId7 != cActorId_EnemyGigabari) {
                s32 actorId8 = getActorId();
                if (actorId8 != cActorId_EnemyKatabari) {
                    s32 actorId9 = getActorId();
                    if (actorId9 != cActorId_EnemyBari) {
                        s32 actorId10 = getActorId();
                        if (actorId10 != cActorId_EnemyKatabari) goto L10A;
                    }
                    if ((u8)(u16)mArgs[1] == 0) goto L2B8;
                    goto L10A;
                }
                s32 actorId11 = getActorId();
                if (actorId11 != cActorId_EnemyBari) {
                    s32 actorId12 = getActorId();
                    if (actorId12 != cActorId_EnemyKatabari) goto LF0;
                }
                if ((u8)(u16)mArgs[1] == 0) goto LF6;
            } else if (sStageMgr->mLocation.mCourse == cCourse_DungeonGanon) {
                setMaterialAnimFrame(4.0f);
                goto L10D;
            }
        LF0:;
            setMaterialAnimFrame(3.0f);
            goto L10D;
        }
        if (sStageMgr->mLocation.mCourse != cCourse_DungeonGanon) goto L10A;
    LF6:;
        setMaterialAnimFrame(2.0f);
        goto L10D;
    L10A:;
        setMaterialAnimFrame(1.0f);
        goto L10D;
    }
L2B8:;
    setMaterialAnimFrame(0.0f);
L10D:;
    s32 quarterSeconds = ((s32)getRandom()->getU32(2) + 2) * 0xF;
    mWalkTimer.mDuration = quarterSeconds << 2;
    if (quarterSeconds << 2 == 0) {
        mWalkTimer.mRate = 0.0f;
    } else {
        mWalkTimer.mRate = 1.0f / (f32)(u32)(quarterSeconds << 2);
    }
    mWalkTimer.mTime = 0;
    updateModel(NULL, 0);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x40000;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyBiriBase::enterWalk, &EnemyBiriBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyBiriBase::enterAppear, &EnemyBiriBase::executeAppear, NULL);
    mStateMachine.registerState(cState_Appear2, "cState_Appear2", &EnemyBiriBase::enterAppear2, &EnemyBiriBase::executeAppear2, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &EnemyBiriBase::enterReady, &EnemyBiriBase::executeReady, NULL);
    mStateMachine.registerState(cState_Spark, "cState_Spark", &EnemyBiriBase::enterSpark, &EnemyBiriBase::executeSpark, NULL);
    mStateMachine.registerState(cState_After, "cState_After", &EnemyBiriBase::enterAfter, &EnemyBiriBase::executeAfter, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBiriBase::enterReaction, &EnemyBiriBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBiriBase::enterDie, &EnemyBiriBase::executeDie, NULL);
    mStateMachine.registerState(cState_Check, "cState_Check", &EnemyBiriBase::enterCheck, &EnemyBiriBase::executeCheck, NULL);
    mStateMachine.registerState(cState_PreAppeal, "cState_PreAppeal", &EnemyBiriBase::enterPreAppeal, &EnemyBiriBase::executePreAppeal, NULL);
    mStateMachine.registerState(cState_PostAppeal, "cState_PostAppeal", &EnemyBiriBase::enterPostAppeal, &EnemyBiriBase::executePostAppeal, NULL);
    s32 enemyFlags = mEnemyFlags;
    if ((u16)param->mArgs[2] == 0) {
        enemyFlags |= 0x8000;
        mEnemyFlags = enemyFlags;
    }
    mEnemyFlags = enemyFlags | 0x800;
    setMoveKind(1);
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    mStunAnim = 7;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setDieKnockBack(5, 6, -1, 0.25f, 0.02f, 0x17, false, 0x7FFF);
    s32 actorId13 = getActorId();
    if (actorId13 != cActorId_EnemyBiri) {
        s32 actorId14 = getActorId();
        if (actorId14 != cActorId_EnemyKatabiri) goto L2A7;
    }
    mEnemyFlags |= 0x400000;
L2A7:;
    f32 offsetX = mAttackOffset.x;
    f32 offsetY = mAttackOffset.y;
    s32 actorId15 = getActorId();
    if (actorId15 != cActorId_EnemyGigabari) {
        s32 actorId16 = getActorId();
        if (actorId16 != cActorId_EnemyBari) {
            s32 actorId17 = getActorId();
            if (actorId17 != cActorId_EnemyKatabari) {
                offsetZ = -0.3f;
                goto L2D1;
            }
        }
        setExtraSphere(&sEnemyBariExtraOffset, 0, 0.65f);
        offsetZ = -0.5f;
    } else {
        setExtraSphere(&sEnemyGigabariExtraOffset, 0, 1.2f);
        offsetZ = -0.7f;
    }
L2D1:;
    mBody2Offset.x = offsetX;
    mBody2Offset.y = offsetY;
    mBody2Offset.z = offsetZ;
    mAttackOffset.x = offsetX;
    mAttackOffset.y = offsetY;
    mAttackOffset.z = offsetZ;
    if (!mIsSplit) {
        mStateMachine.change(cState_Walk);
    } else {
        mStateMachine.change(cState_Appear);
    }
    mEnemyFlags |= 0x20000000;
    mPushRate = !mIsSplit || (u16)param->mArgs[2] == 0 ? 0.4f : 0.01f;
}

ActorParam* MapRooms::addHolocaustLink(s32 checkerId, u16 placementId)
{
    void** ptrs = mActorParams.mPtrs;
    void** end = &ptrs[mActorParams.mPtrNum];
    if (ptrs != end) {
        while (field<s16>(*ptrs, 0x54) != checkerId) {
            ptrs = &ptrs[1];
            if (ptrs == end) return NULL;
        }
        s32 actorId = ((ActorParam*)*ptrs)->getActorId();
        if (actorId == cActorId_TagHolocaustChecker) {
            void* ptrs2 = *ptrs;
            u8 index = field<u8>(ptrs2, 0x58);
            field<u16>(ptrs2, index * 6 + 0x5A) = placementId;
            void* ptrs3 = *ptrs;
            u8 index2 = field<u8>(ptrs3, 0x58);
            field<u16>(ptrs3, index2 * 6 + 0x5C) = 0;
            void* ptrs4 = *ptrs;
            u8 index3 = field<u8>(ptrs4, 0x58);
            field<u16>(ptrs4, index3 * 6 + 0x5E) = 0;
            void* ptrs5 = *ptrs;
            field<u8>(ptrs5, 0x58)++;
            return (ActorParam*)*ptrs;
        }
    }
    return NULL;
}

EnemyBase* EnemyBiriBase::onFocusPrepare()
{
    mStateMachine.change(cState_PreAppeal);
    EnemyBase::onFocusPrepare();
    return this;
}

void EnemyBiriBase::onFocusEnd()
{
    mIsFocused = false;
    EnemyBase::onFocusEnd();
}

void EnemyBiriBase::onFocusStart()
{
    mIsFocused = true;
    EnemyBase::onFocusStart();
}

f32 EnemyBiriBase::getAttackRate(bool isFirst)
{
    s32 actorId = getActorId();
    return actorId == cActorId_EnemyGigabari && sStageMgr->mLocation.mCourse == cCourse_DungeonGanon ? 2.0f : 1.0f;
}

void ActorParam::copyTo(ActorParam* dest, s32 actorId)
{
    memcpy(dest, this, 0x2C4);
    dest->mProfile = ActorProfile::get(actorId);
}

// The copy gets ids of its own, so that the split enemies can be found again.
ActorParam* ActorParam::addCopyToMap(s32 actorId)
{
    MapRooms* rooms = sMapMgr->mRooms;
    ActorParam* actorParam = NULL;
    if (rooms->mExtraParamNum < rooms->mExtraParamMax) {
        ActorParam* freeExtraParams = rooms->mFreeExtraParams;
        if (freeExtraParams) {
            rooms->mFreeExtraParams = (ActorParam*)freeExtraParams->mProfile;
            freeExtraParams->mAngleX = (s32)actorParam;
            freeExtraParams->mAngleY = (s32)actorParam;
            freeExtraParams->mAngleZ = (s32)actorParam;
            freeExtraParams->mPlacementType = (s32)actorParam;
            freeExtraParams->mParentId = (s32)actorParam;
            field<s32>(freeExtraParams, 0x2C0) = (s32)actorParam;
            __aeabi_memclr(freeExtraParams, 0x2C4);
            freeExtraParams->mPlacementId = -1;
            freeExtraParams->mRoom = -1;
            freeExtraParams->mPlacedRoom = -1;
            freeExtraParams->mSerial = -1;
            f32 x = sead::Vector3f::ones.x;
            f32 vector3f = flt((s32)data_007A9258);
            freeExtraParams->mScale.z = flt((s32)data_007A925C);
            freeExtraParams->mScale.x = x;
            freeExtraParams->mScale.y = vector3f;
        }
        s32 extraParamNum = rooms->mExtraParamNum;
        if (extraParamNum < rooms->mExtraParamMax) {
            rooms->mExtraParams[extraParamNum] = freeExtraParams;
            rooms->mExtraParamNum++;
        }
        memcpy(freeExtraParams, this, 0x2C4);
        s32 v5 = rooms->mLastSerial + 1;
        rooms->mLastSerial = v5;
        s32 v6 = rooms->mLastPlacementId + 1;
        rooms->mLastPlacementId = v6;
        freeExtraParams->mSerial = v5;
        freeExtraParams->mPlacementId = v6;
        freeExtraParams->mProfile = ActorProfile::get(actorId);
        s32 ptrNum = rooms->mActorParams.mPtrNum;
        if (ptrNum < rooms->mActorParams.mPtrNumMax) {
            rooms->mActorParams.mPtrs[ptrNum] = freeExtraParams;
            rooms->mActorParams.mPtrNum++;
        }
        actorParam = freeExtraParams;
    }
    return actorParam;
}
