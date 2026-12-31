#include "Actor/Boss/ObjMediumGanonBallStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonBallRally.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Interpolation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 sGanonBallMoveFrames[4];
extern f32 sGanonBallEndSpeedRates[4];

void spawnMediumGanonBall(sead::Vector3f* position, s32* parentId, s16 level, s16 index)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonBall);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[0] = level;
    ((ActorParam*)param)->mArgs[1] = index;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mParentId = *parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjMediumGanonBall::onSwordContact(ContactInfo* contact)
{
    f32 x16;
    f32 x17;
    f32 x18;
    f32 recoil;
    s32 isHandled;
    s8 state = mStateMachine.mState;
    if (state == 6 || state == 3) {
        isHandled = 0;
    } else {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind == cHitKind_Sword || hitKind == cHitKind_Net) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                if (sActorMgr->mTable.findById(mParentId)) {
                    Actor* ganon = sActorMgr->mTable.findById(mParentId);
                    if (ganon) {
                        s32 rootJoint = field<s32>(ganon, 0xB88);
                        s32 matrix = field<s32>(field<s32>(field<s32>(ganon, 0x40C), 0x24), 0x14) + rootJoint * 0x30;
                        x16 = field<f32>(matrix, 0xC);
                        x17 = field<f32>(matrix, 0x1C);
                        x18 = field<f32>(matrix, 0x2C);
                    }
                    f32 minRecoil = 0.0f;
                    f32 x2 = x16 - playerPosition->x;
                    f32 x3 = x17 - playerPosition->y;
                    f32 x4 = x18 - playerPosition->z;
                    f32 distance = __builtin_sqrtf(x2 * x2 + x3 * x3 + x4 * x4);
                    if (!mIsPair) {
                        recoil = 0.6f;
                        minRecoil = 0.08f;
                        if (distance <= 7.5f) goto L52;
                        if (!(distance >= 11.0f)) {
                            recoil = -0.52000004f * (distance - 7.5f) / 3.5f + recoil;
                            goto L52;
                        }
                    } else {
                        recoil = 0.3f;
                        if (distance <= 7.5f) goto L52;
                        if (!(distance >= 8.0f)) {
                            recoil = -0.3f * (distance - 7.5f) / 0.5f + recoil;
                            goto L52;
                        }
                    }
                    recoil = minRecoil;
                L52:;
                    sPlayerMgr->startSwordRecoil(&mPosition, false, recoil);
                }
                hitByPlayer();
            }
        }
        isHandled = 1;
    }
    return isHandled;
}

void ObjMediumGanonBall::executeDelete()
{
    mIsDead = true;
}

void ObjMediumGanonBall::executeParent()
{
    s32 v = (s32)sActorMgr->mTable.findById(mParentId);
    if (v != 0) {
        EnemyMediumGanon* enemyMediumGanon = (EnemyMediumGanon*)v;
        s8 ganonState = field<s8>(v, 0x8CC);
        if (ganonState != 0xE && ganonState != 0xF && ganonState != 16 && ganonState != 0x11 && ganonState != 0x12) {
            v = 1;
            mIsDead = v;
        } else {
            if ((u16)mArgs[1] == 0) {
                s32 tridentJoint = enemyMediumGanon->mTridentJoint;
                sead::Matrix34f* matrix34f = &enemyMediumGanon->mModel->mSkeletonState->mMatrices[tridentJoint];
                mPosition.x = matrix34f->m[0][3];
                f32 height = matrix34f->m[1][3];
                mPosition.y = height;
                mPosition.z = matrix34f->m[2][3];
                mPosition.y = height + 0.55f;
            } else {
                enemyMediumGanon->getHandPosition(&mPosition);
            }
            v = (s32)enemyMediumGanon;
            mPlayerHeight = enemyMediumGanon->mStartPosition.y + 0.55f;
            mGanonHeight = ((EnemyMediumGanon*)v)->getFloatHeight() + 1.5f;
        }
    }
}

void ObjMediumGanonBall::exitIdle(s32 next)
{

}

void ObjMediumGanonBall::executeHitGanon()
{
    mIsDead = true;
}

void ObjMediumGanonBall::enterIdle()
{

}

bool ObjMediumGanonBall::hitByPlayer()
{
    s32 isAccepted;
    s32 nextRallyNum;
    s32 nextHitChance;
    if ((u8)mStateMachine.mState != cState_MoveToPlayer) {
        isAccepted = 0;
    } else {
        s32 nextColorLevel = getGanonBallRallyMax(mLevel);
        s32 colorLevel = mColorLevel;
        s32 colorDifference = nextColorLevel - colorLevel;
        if (colorDifference > 4) {
            nextColorLevel = colorLevel + 4;
        } else if (colorDifference < -4) {
            nextColorLevel = colorLevel - 4;
        }
        mColorLevel = nextColorLevel;
        s32 rallyMax = getGanonBallRallyMax(mLevel);
        s32 rallyNum = mRallyNum;
        if (rallyMax - rallyNum > 1) {
            nextRallyNum = rallyNum + 1;
        } else {
            if (rallyMax - rallyNum >= -1) {
                mRallyNum = rallyMax;
                s32 hitChance = mHitChance;
                if (0x64 - hitChance > 0x64) {
                    nextHitChance = hitChance + 0x64;
                } else {
                    if (0x64 - hitChance >= -0x64) {
                        mHitChance = 0x64;
                        goto L29;
                    }
                    nextHitChance = hitChance - 0x64;
                }
                mHitChance = nextHitChance;
                goto L29;
            }
            nextRallyNum = rallyNum - 1;
        }
        mRallyNum = nextRallyNum;
    L29:;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!mCanReflect && mEarlySwingTimer.mDuration <= mEarlySwingTimer.mTime && (!sPlayerMgr2 || !sPlayerMgr2->isSwordRolling())) {
            playSE(sead::SafeString("SE_MediumGanonBall_PL_HIT_MISS"), NULL);
            mStateMachine.change(cState_ReflectFail);
        } else {
            {
                SoundHandle sound;
                playSE(sead::SafeString("SE_MediumGanonBall_PL_HIT"), &sound);
                if (sound.isAttached()) sound.setPitch_0025B824(0.9f + (f32)mRallyNum * 0.025f);
            }
            mStateMachine.change(cState_MoveToGanon);
        }
        isAccepted = 1;
    }
    return isAccepted;
}

void spawnMediumGanonMultiBall(sead::Vector3f* position, s32* parentId, s16 level, s16 index)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonBall);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[0] = level;
    ((ActorParam*)param)->mArgs[1] = index;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mArgs[2] = 1;
    ((ActorParam*)param)->mParentId = *parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjMediumGanonBall::onEarlySwing(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && mCanReflect == 1 && !mIsPair) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (otherAttr->mHitKind == cHitKind_Sword && (!sPlayerMgr2 || !sPlayerMgr2->isSwordRolling() || !sPlayerMgr2->isBracingSword()) && mCanReflect == 1) {
            mCanReflect = false;
            mEarlySwingTimer.mDuration = 6;
            mEarlySwingTimer.mRate = 0.16666667f;
            mEarlySwingTimer.mTime = 0;
        }
    }
    return true;
}

bool ObjMediumGanonBall::hitBack()
{
    s32 nextColorLevel;
    s32 nextRallyNum;
    s32 nextHitChance;
    s32 isAccepted;
    if ((u8)mStateMachine.mState != cState_MoveToGanon) {
        isAccepted = 0;
    } else {
        s32 colorLevel = mColorLevel;
        if (-colorLevel > 2) {
            nextColorLevel = colorLevel + 2;
        } else {
            if (-colorLevel >= -2) {
                mColorLevel = 0;
                goto L12;
            }
            nextColorLevel = colorLevel - 2;
        }
        mColorLevel = nextColorLevel;
    L12:;
        s32 rallyMax = getGanonBallRallyMax(mLevel);
        s32 rallyNum = mRallyNum;
        if (rallyMax - rallyNum > 1) {
            nextRallyNum = rallyNum + 1;
        } else {
            if (rallyMax - rallyNum >= -1) {
                mRallyNum = rallyMax;
                s32 hitChance = mHitChance;
                if (0x64 - hitChance > 0x64) {
                    nextHitChance = hitChance + 0x64;
                } else {
                    if (0x64 - hitChance >= -0x64) {
                        mHitChance = 0x64;
                        goto L2A;
                    }
                    nextHitChance = hitChance - 0x64;
                }
                mHitChance = nextHitChance;
                goto L2A;
            }
            nextRallyNum = rallyNum - 1;
        }
        mRallyNum = nextRallyNum;
    L2A:;
        {
            SoundHandle sound;
            playSE(sead::SafeString("SE_MediumGanonBall_Ganon_HIT"), &sound);
            if (sound.isAttached()) sound.setPitch_0025B824(0.9f + (f32)mRallyNum * 0.025f);
        }
        mStateMachine.change(cState_MoveToPlayer);
        isAccepted = 1;
    }
    return isAccepted;
}

void ObjMediumGanonBall::exitDelete(s32 next)
{

}

void ObjMediumGanonBall::enterDelete()
{
    s32 breakEffect[3];
    xlink::EventELink* breakId;
    Actor* ganon = sActorMgr->mTable.findById(mParentId);
    xlink::EventELink* breakEvent = NULL;
    if (ganon) ((EnemyMediumGanon*)ganon)->onBallDelete();
    xlink::EventELink* moveEvent = mEffect.mEvent;
    if (moveEvent && moveEvent->mId == mEffect.mId) {
        nw::eft::EmitterSet* emitterSet = moveEvent->mEffect.mEmitterSet;
        if (emitterSet && moveEvent->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        moveEvent->mFlags = moveEvent->mFlags & ~4 | 8;
    }
    xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
    if (!effectUser) {
        breakId = breakEvent;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)breakEffect), effectUser, "Break");
        breakId = (xlink::EventELink*)((xlink::HandleELink*)breakEffect)->mId;
        breakEvent = ((xlink::HandleELink*)breakEffect)->mEvent;
    }
    if (breakEvent && (u32)breakEvent->mId == (u32)(s32)breakId) {
        breakEvent->mColor[0] = mColor.r;
        breakEvent->mColor[1] = mColor.g;
        breakEvent->mColor[2] = mColor.b;
        breakId = (xlink::EventELink*)(breakEvent->mFlags | 16);
        breakEvent->mFlags = (s32)breakId;
    }
}

void ObjMediumGanonBall::enterParent()
{
    Actor* ganon = sActorMgr->mTable.findById(mParentId);
    if (ganon) {
        if ((u16)mArgs[1] == 0) {
            s32 joint = field<s32>(ganon, 0xB80);
            s32 matrix = field<s32>(field<s32>(field<s32>(ganon, 0x40C), 0x24), 0x14) + joint * 0x30;
            mPosition.x = field<f32>(matrix, 0xC);
            f32 height = field<f32>(matrix, 0x1C);
            mPosition.y = height;
            mPosition.z = field<f32>(matrix, 0x2C);
            mPosition.y = height + 0.55f;
        } else {
            ((EnemyMediumGanon*)ganon)->getHandPosition(&mPosition);
            mPosition.y += 0.55f;
        }
        mPlayerHeight = ganon->mStartPosition.y + 0.55f;
        mGanonHeight = ((EnemyMediumGanon*)ganon)->getFloatHeight() + 1.5f;
        mStartHeight = mPosition.y;
    }
}

void ObjMediumGanonBall::executeMoveToGanon()
{
    s32 b48[8];
    f32 rate;
    ObjMediumGanonBall* ball;
    sActorMgr->mTable.findById(mParentId);
    ObjMediumGanonBall* otherBall = NULL;
    Actor::getPlayerPosition();
    u32 time = mSpeedTimer.mTime;
    u32 duration = mSpeedTimer.mDuration;
    if (time < duration) mSpeedTimer.mTime = (s32)time + 1;
    u32 time2 = unk4B4.mTime;
    if (time2 < unk4B4.mDuration) unk4B4.mTime = (s32)time2 + 1;
    if ((s32)duration != 0) {
        u32 time3 = mSpeedTimer.mTime;
        if ((s32)time3 != 0) {
            rate = duration <= time3 ? 1.0f : (f32)(u32)time3 * mSpeedTimer.mRate;
            goto L29;
        }
    }
    rate = 0.0f;
L29:;
    s32 sGanonBallEndSpeedRates3 = bits(sGanonBallEndSpeedRates[2]);
    s32 sGanonBallEndSpeedRates2 = bits(sGanonBallEndSpeedRates[3]);
    f32 level = (f32)mLevel;
    copy<2>(b48, (void*)sGanonBallEndSpeedRates);
    field<s32>(b48, 0x8) = sGanonBallEndSpeedRates3;
    field<s32>(b48, 0xC) = sGanonBallEndSpeedRates2;
    if (level > 3.0f) level = 3.0f;
    f32 speedRate = hermite(1.0f, -1.0f, field<f32>(b48, toInt(level) * 4), 0.0f, rate);
    makeVector(&mVelocity, mAngle, mSpeed * speedRate);
    if (mIsPair) {
        Actor* ganon = sActorMgr->mTable.findById(mParentId);
        if (ganon) {
            s32 i = 0;
            for (;;) {
                ball = ((EnemyMediumGanon*)ganon)->getBall(i);
                if (ball && ball != this) break;
                i++;
                if (i >= 2) goto L88;
            }
            otherBall = ball;
        }
        if (otherBall && (u8)otherBall->mStateMachine.mState == cState_MoveToGanon) {
            makeVector((sead::Vector3f*)((s32)b48 + 0x14), mAngle, 1.0f);
            ((sead::Vector3f*)b48)->setSub(otherBall->mPosition, mPosition);
            f32 distanceAhead = field<f32>(b48, 0x0) * field<f32>(b48, 0x14) + field<f32>(b48, 0x4) * field<f32>(b48, 0x18) + field<f32>(b48, 0x8) * field<f32>(b48, 0x1C);
            if (distanceAhead > 0.0f && distanceAhead < 4.5f) mVelocity.setMul(mVelocity, 0.5f * (distanceAhead - 0.0f) / 4.5f + 0.5f);
        }
    }
L88:;
    f32 movedX = mMoveStart.x - mPosition.x;
    f32 movedZ = mMoveStart.z - mPosition.z;
    f32 movedDistance = __builtin_sqrtf(movedX * movedX + movedZ * movedZ);
    if (0.0f < movedDistance) {
        f32 heightTime = movedDistance * 0.16666667f;
        if (heightTime > 1.0f) heightTime = 1.0f;
        f32 heightRate = hermite(0.0f, 0.5f, 1.0f, 0.0f, heightTime);
        f32 startHeight = mStartHeight;
        mPosition.y = startHeight + (mGanonHeight - startHeight) * heightRate;
    }
}

void ObjMediumGanonBall::executeReflectFail()
{
    f32 endRates[5];
    f32 rate;
    u32 time = mSpeedTimer.mTime;
    u32 duration = mSpeedTimer.mDuration;
    if (time < duration) mSpeedTimer.mTime = (s32)time + 1;
    u32 time2 = unk4B4.mTime;
    if (time2 < unk4B4.mDuration) unk4B4.mTime = (s32)time2 + 1;
    if ((s32)duration != 0) {
        u32 time3 = mSpeedTimer.mTime;
        if ((s32)time3 != 0) {
            rate = duration <= time3 ? 1.0f : (f32)(u32)time3 * mSpeedTimer.mRate;
            goto L20;
        }
    }
    rate = 0.0f;
L20:;
    f32 level = (f32)mLevel;
    copy<4>(endRates, (void*)sGanonBallEndSpeedRates);
    if (level > 3.0f) level = 3.0f;
    hermite(1.0f, -1.0f, endRates[toInt(level)], 0.0f, rate);
    chaseRate(&mAcceleration, sead::Vector3f::zero, 0.025f, 0.0f, 0.005f);
    mVelocity.setAdd(mVelocity, mAcceleration);
    mAngle = angleOf(mVelocity);
}

void ObjMediumGanonBall::exitHitGanon(s32 next)
{

}

void ObjMediumGanonBall::enterHitGanon()
{
    playSE(sead::SafeString("SE_MediumGanonBall_DAMAGE"), NULL);
    Actor* ganon = sActorMgr->mTable.findById(mParentId);
    if (ganon) ((EnemyMediumGanon*)ganon)->onBallHit(mArgs[1]);
}

void ObjMediumGanonBall::executeMoveToPlayer()
{
    s32 b48[5];
    sead::Vector3f direction;
    f32 rate;
    ObjMediumGanonBall* ball;
    ObjMediumGanonBall* otherBall;
    u32 time = mSpeedTimer.mTime;
    u32 duration = mSpeedTimer.mDuration;
    if (time < duration) mSpeedTimer.mTime = (s32)time + 1;
    u32 time2 = unk4B4.mTime;
    if (time2 < unk4B4.mDuration) unk4B4.mTime = (s32)time2 + 1;
    if ((s32)duration != 0) {
        u32 time3 = mSpeedTimer.mTime;
        if ((s32)time3 != 0) {
            rate = duration <= time3 ? 1.0f : (f32)(u32)time3 * mSpeedTimer.mRate;
            goto L20;
        }
    }
    rate = 0.0f;
L20:;
    f32 level = (f32)mLevel;
    copy<4>(b48, (void*)sGanonBallEndSpeedRates);
    if (level > 3.0f) level = 3.0f;
    f32 speedRate = hermite(1.0f, -1.0f, field<f32>(b48, toInt(level) * 4), 0.0f, rate);
    Actor::getPlayerPosition();
    makeVector(&mVelocity, mAngle, mSpeed * speedRate);
    if (mIsPair) {
        Actor* ganon = sActorMgr->mTable.findById(mParentId);
        if (ganon) {
            s32 i = 0;
            for (;;) {
                ball = ((EnemyMediumGanon*)ganon)->getBall(i);
                if (ball && ball != this) break;
                i++;
                if (i >= 2) goto L7C;
            }
            otherBall = ball;
            if (!otherBall) goto L7C;
        } else {
            otherBall = NULL;
            if (!otherBall) goto L7C;
        }
        if ((u8)otherBall->mStateMachine.mState == cState_MoveToPlayer) {
            makeVector(&direction, mAngle, 1.0f);
            ((sead::Vector3f*)b48)->setSub(otherBall->mPosition, mPosition);
            f32 distanceAhead = field<f32>(b48, 0x0) * direction.x + field<f32>(b48, 0x4) * direction.y + field<f32>(b48, 0x8) * direction.z;
            if (distanceAhead > 0.0f && distanceAhead < 4.5f) mVelocity.setMul(mVelocity, 0.5f * (distanceAhead - 0.0f) / 4.5f + 0.5f);
        }
    }
L7C:;
    f32 movedX = mMoveStart.x - mPosition.x;
    f32 movedZ = mMoveStart.z - mPosition.z;
    f32 movedDistance = __builtin_sqrtf(movedX * movedX + movedZ * movedZ);
    if (0.0f < movedDistance) {
        f32 heightTime = movedDistance * 0.16666667f;
        if (heightTime > 1.0f) heightTime = 1.0f;
        f32 heightRate = hermite(0.0f, 0.5f, 1.0f, 0.0f, heightTime);
        f32 startHeight = mStartHeight;
        mPosition.y = startHeight + (mPlayerHeight - startHeight) * heightRate;
    }
}

void ObjMediumGanonBall::enterMoveToGanon()
{
    s32 vectors[21];
    s32 hitsGanon;
    mMoveSoundTimer.mDuration = 0x14;
    mMoveSoundTimer.mRate = 0.05f;
    mMoveSoundTimer.mTime = 0;
    s32 rallyNum = mRallyNum;
    Actor* ganon = sActorMgr->mTable.findById(mParentId);
    if (ganon) {
        mSpeed = calcGanonBallSpeed(rallyNum, mLevel);
        if (!mIsPair) {
            ((sead::Vector3f*)vectors)->setSub(mPosition, *Actor::getPlayerPosition());
            field<f32>(vectors, 0x4) = 0.0f;
            setLength((sead::Vector3f*)vectors, 0.2f);
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2 && !sPlayerMgr2->isSwordRolling()) {
                makeVector((sead::Vector3f*)((s32)vectors + 0xC), *sPlayerMgr2->mPlayerAngle, 0.4f);
                field<f32>(vectors, 0x10) = 0.0f;
                ((sead::Vector3f*)vectors)->setAdd(*(sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0xC));
            }
        } else {
            field<f32>(vectors, 0x0) = 0.0f;
            field<f32>(vectors, 0x4) = 0.0f;
            field<f32>(vectors, 0x8) = 0.0f;
        }
        Actor* rootOwner = sActorMgr->mTable.findById(mParentId);
        if (rootOwner) {
            s32 joint = field<s32>(rootOwner, 0xB88);
            s32 matrix = field<s32>(field<s32>(field<s32>(rootOwner, 0x40C), 0x24), 0x14) + joint * 0x30;
            field<s32>(vectors, 0x2C) = field<s32>(matrix, 0xC);
            field<s32>(vectors, 0x30) = field<s32>(matrix, 0x1C);
            field<s32>(vectors, 0x34) = field<s32>(matrix, 0x2C);
        }
        ((sead::Vector3f*)((s32)vectors + 0xC))->setSub(*(sead::Vector3f*)((s32)vectors + 0x2C), mPosition);
        field<f32>(vectors, 0x10) = 0.0f;
        setLength((sead::Vector3f*)((s32)vectors + 0xC), 0.6f);
        ((sead::Vector3f*)vectors)->setAdd(*(sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0xC));
        ((sead::Vector3f*)vectors)->normalize();
        ((sead::Vector3f*)vectors)->setMul(*(sead::Vector3f*)vectors, mSpeed);
        mAngle = angleOf(*(sead::Vector3f*)vectors);
        copy<3>(&mVelocity, vectors);
        mGanonHeight = ((EnemyMediumGanon*)ganon)->getFloatHeight() + 1.5f;
        if (mIsPair) {
            s32 angle = mAngle;
            s32 pairAngle = sGanonBallPairAngle;
            mAngle = (u16)mArgs[1] == 0 ? pairAngle + angle : angle - pairAngle;
        }
    }
    s32 frames0 = sGanonBallMoveFrames[0];
    s32 frames1 = sGanonBallMoveFrames[1];
    s32 frames2 = sGanonBallMoveFrames[2];
    f32 level = (f32)mLevel;
    field<s32>(vectors, 0x1C) = sGanonBallMoveFrames[3];
    field<s32>(vectors, 0x10) = frames0;
    field<s32>(vectors, 0x14) = frames1;
    field<s32>(vectors, 0x18) = frames2;
    if (level > 3.0f) level = 3.0f;
    s32 frames = field<s32>(vectors, toInt(level) * 4 + 0x10);
    mSpeedTimer.mDuration = frames;
    if (frames == 0) {
        mSpeedTimer.mRate = 0.0f;
    } else {
        mSpeedTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mSpeedTimer.mTime = 0;
    unk4B4.mDuration = 0x3C;
    unk4B4.mRate = 0.016666668f;
    unk4B4.mTime = 0;
    mStartHeight = mPosition.y;
    mMoveStart = mPosition;
    if (!mHitsGanon) {
        s32 rallyMax = getGanonBallRallyMax(mLevel);
        if (rallyMax == mRallyNum) {
            u32 randomNum = sPadMgr->mRandom.getU32(0x64);
            if ((s32)randomNum < mHitChance) {
                hitsGanon = 1;
                goto LC9;
            }
        }
        hitsGanon = 0;
    LC9:;
        mHitsGanon = hitsGanon;
    }
    if (!mEffect.mEvent) {
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        if (!effectUser) {
            mEffect.mId = 0;
            return;
        }
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)vectors + 16), effectUser, "Ball");
        copy<2>(&mEffect, (void*)((s32)vectors + 16));
        if (!mEffect.mEvent) return;
    }
    f32 colorLevel = (f32)mColorLevel;
    f32 colorRate = colorLevel / (f32)getGanonBallRallyMax(mLevel);
    f32 clampedRate = colorRate;
    if (colorRate < 0.0f) {
        clampedRate = 0.0f;
    } else if (clampedRate > 1.0f) {
        clampedRate = 1.0f;
    }
    field<f32>(vectors, 0x38) = 0.8f;
    field<f32>(vectors, 0x3C) = 1.0f;
    field<f32>(vectors, 0x30) = 0.4f;
    field<f32>(vectors, 0x34) = 0.2f;
    field<f32>(vectors, 0x10) = 0.4f;
    field<f32>(vectors, 0x14) = 2.0f;
    field<f32>(vectors, 0x18) = 0.8f;
    field<f32>(vectors, 0x1C) = 1.0f;
    field<f32>(vectors, 0x40) = 1.2f;
    field<f32>(vectors, 0x4C) = 1.0f;
    field<f32>(vectors, 0x44) = 2.0f;
    field<f32>(vectors, 0x48) = 0.5f;
    if (!mHitsGanon) {
        if (clampedRate >= 0.5f) {
            mColor.setLerp(*(sead::Color4f*)((s32)vectors + 16), *(sead::Color4f*)((s32)vectors + 64), (clampedRate - 0.5f) * 2.0f);
        } else {
            mColor.setLerp(*(sead::Color4f*)((s32)vectors + 0x30), *(sead::Color4f*)((s32)vectors + 16), clampedRate * 2.0f);
        }
    } else {
        mColor.r = 1.8f;
        mColor.g = 2.0f;
        mColor.b = 0.8f;
        mColor.a = 1.0f;
    }
    xlink::EventELink* moveEvent = mEffect.mEvent;
    if (moveEvent && moveEvent->mId == mEffect.mId) {
        moveEvent->mColor[0] = mColor.r;
        moveEvent->mColor[1] = mColor.g;
        moveEvent->mColor[2] = mColor.b;
        moveEvent->mFlags |= 16;
    }
}

void ObjMediumGanonBall::enterReflectFail()
{
    sead::Vector3f direction;
    s32 b4c[8];
    s32* b48 = &b4c[1];
    s32* b40 = &b4c[3];
    mAcceleration = mVelocity;
    mAcceleration.setMul(mAcceleration, 0.1f);
    s32 rallyNum = mRallyNum;
    if (sActorMgr->mTable.findById(mParentId)) {
        f32 speed = calcGanonBallSpeed(rallyNum, mLevel);
        f32 level = (f32)mLevel;
        copy<4>(b40, (void*)sGanonBallEndSpeedRates);
        if (level > 3.0f) level = 3.0f;
        mSpeed = speed * field<f32>(b40, toInt(level) * 4);
        direction.setSub(mPosition, *Actor::getPlayerPosition());
        direction.y = 0.0f;
        setLength(&direction, 0.4f);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            makeVector((sead::Vector3f*)b4c, *sPlayerMgr2->mPlayerAngle, 0.5f);
            (f32&)b48[0] = 0.0f;
            direction.setAdd(direction, *(sead::Vector3f*)b4c);
        }
        Actor* ganon = sActorMgr->mTable.findById(mParentId);
        if (ganon) {
            s32 joint = field<s32>(ganon, 0xB88);
            s32 matrix = field<s32>(field<s32>(field<s32>(ganon, 0x40C), 0x24), 0x14) + joint * 0x30;
            field<s32>(b40, 0x0) = field<s32>(matrix, 0xC);
            field<s32>(b40, 0x4) = field<s32>(matrix, 0x1C);
            field<s32>(b40, 0x8) = field<s32>(matrix, 0x2C);
        }
        ((sead::Vector3f*)b4c)->setSub(*(sead::Vector3f*)b40, mPosition);
        (f32&)b48[0] = 0.0f;
        setLength((sead::Vector3f*)b4c, 0.1f);
        direction.setAdd(direction, direction);
        direction.normalize();
        direction.setMul(direction, mSpeed);
        mAngle = angleOf(direction);
        mVelocity = direction;
    }
    mStartHeight = mPosition.y;
    s32 frames1 = sGanonBallMoveFrames[1];
    s32 frames2 = sGanonBallMoveFrames[2];
    s32 frames3 = sGanonBallMoveFrames[3];
    s32 v12 = mLevel;
    b48[0] = sGanonBallMoveFrames[0];
    b48[1] = frames1;
    field<s32>(b40, 0x0) = frames2;
    field<s32>(b40, 0x4) = frames3;
    f32 frameLevel = (f32)v12;
    if (frameLevel > 3.0f) frameLevel = 3.0f;
    s32 frames = b48[toInt(frameLevel)];
    mSpeedTimer.mDuration = frames;
    if (frames == 0) {
        mSpeedTimer.mRate = 0.0f;
    } else {
        mSpeedTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mSpeedTimer.mTime = 0;
    unk4B4.mDuration = 0x3C;
    unk4B4.mRate = 0.016666668f;
    unk4B4.mTime = 0;
}

void ObjMediumGanonBall::enterMoveToPlayer()
{
    s32 vectors[22];
    Actor* ganon = NULL;
    if (!mEffect.mEvent) {
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        if (!effectUser) {
            mEffect.mId = (s32)ganon;
        } else {
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)vectors + 16), effectUser, "Ball");
            copy<2>(&mEffect, (void*)((s32)vectors + 16));
        }
        xlink::EventELink* newEvent = mEffect.mEvent;
        if (newEvent && newEvent->mId == mEffect.mId) {
            newEvent->mColor[0] = 0.4f;
            newEvent->mColor[1] = 0.2f;
            newEvent->mColor[2] = 0.8f;
            newEvent->mFlags |= 16;
        }
    } else {
        f32 colorLevel = (f32)mColorLevel;
        f32 colorRate = colorLevel / (f32)getGanonBallRallyMax(mLevel);
        if (0.0f > colorRate) {
            colorRate = 0.0f;
        } else if (colorRate > 1.0f) {
            colorRate = 1.0f;
        }
        field<f32>(vectors, 0x38) = 0.4f;
        field<f32>(vectors, 0x3C) = 0.2f;
        field<f32>(vectors, 0x40) = 0.8f;
        field<f32>(vectors, 0x44) = 1.0f;
        field<f32>(vectors, 0x10) = 0.4f;
        field<f32>(vectors, 0x14) = 2.0f;
        field<f32>(vectors, 0x18) = 0.8f;
        field<f32>(vectors, 0x1C) = 1.0f;
        field<f32>(vectors, 0x48) = 1.2f;
        field<f32>(vectors, 0x4C) = 2.0f;
        field<f32>(vectors, 0x50) = 0.5f;
        field<f32>(vectors, 0x54) = 1.0f;
        if (colorRate >= 0.5f) {
            mColor.setLerp(*(sead::Color4f*)((s32)vectors + 16), *(sead::Color4f*)((s32)vectors + 0x48), (colorRate - 0.5f) * 2.0f);
        } else {
            mColor.setLerp(*(sead::Color4f*)((s32)vectors + 0x38), *(sead::Color4f*)((s32)vectors + 16), colorRate * 2.0f);
        }
        xlink::EventELink* moveEvent = mEffect.mEvent;
        if (moveEvent && moveEvent->mId == mEffect.mId) {
            moveEvent->mColor[0] = mColor.r;
            moveEvent->mColor[1] = mColor.g;
            moveEvent->mColor[2] = mColor.b;
            moveEvent->mFlags |= 16;
        }
    }
    mMoveSoundTimer.mDuration = 0x14;
    mMoveSoundTimer.mRate = 0.05f;
    mMoveSoundTimer.mTime = 0;
    mSpeed = calcGanonBallSpeed(mRallyNum, mLevel);
    Actor* foundGanon = sActorMgr->mTable.findById(mParentId);
    if (foundGanon) ganon = foundGanon;
    if (mIsConstructing == 1) {
        ((sead::Vector3f*)vectors)->setSub(*Actor::getPlayerPosition(), mPosition);
        field<f32>(vectors, 0x4) = 0.0f;
        setLength((sead::Vector3f*)vectors, 1.6f);
    } else {
        ((sead::Vector3f*)vectors)->setSub(*Actor::getPlayerPosition(), mPosition);
        field<f32>(vectors, 0x4) = 0.0f;
        setLength((sead::Vector3f*)vectors, 1.6f);
        if (!mIsPair && ganon) {
            Actor* rootOwner = sActorMgr->mTable.findById(mParentId);
            if (rootOwner) {
                s32 joint = field<s32>(rootOwner, 0xB88);
                s32 matrix = field<s32>(field<s32>(field<s32>(rootOwner, 0x40C), 0x24), 0x14) + joint * 0x30;
                field<s32>(vectors, 0x30) = field<s32>(matrix, 0xC);
                field<s32>(vectors, 0x34) = field<s32>(matrix, 0x1C);
                field<s32>(vectors, 0x38) = field<s32>(matrix, 0x2C);
            }
            ((sead::Vector3f*)((s32)vectors + 0x24))->setSub(mPosition, *(sead::Vector3f*)((s32)vectors + 0x30));
            field<f32>(vectors, 0x28) = 0.0f;
            setLength((sead::Vector3f*)((s32)vectors + 0x24), 0.0f);
            ((sead::Vector3f*)vectors)->setAdd(*(sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0x24));
        }
    }
    ((sead::Vector3f*)vectors)->normalize();
    ((sead::Vector3f*)vectors)->setMul(*(sead::Vector3f*)vectors, mSpeed);
    s32 moveAngle = angleOf(*(sead::Vector3f*)vectors);
    mAngle = moveAngle;
    if (mIsPair) {
        s32 pairAngle = sGanonBallPairAngle;
        mAngle = (u16)mArgs[1] == 0 ? moveAngle + pairAngle : moveAngle - pairAngle;
    }
    copy<3>(&mVelocity, vectors);
    s32 v15 = mLevel;
    s32 frames0 = sGanonBallMoveFrames[0];
    s32 frames1 = sGanonBallMoveFrames[1];
    s32 frames2 = sGanonBallMoveFrames[2];
    field<s32>(vectors, 0x3C) = sGanonBallMoveFrames[3];
    field<s32>(vectors, 0x30) = frames0;
    field<s32>(vectors, 0x34) = frames1;
    field<s32>(vectors, 0x38) = frames2;
    f32 level = (f32)v15;
    if (level > 3.0f) level = 3.0f;
    s32 frames = field<s32>(vectors, toInt(level) * 4 + 0x30);
    mSpeedTimer.mDuration = frames;
    if (frames == 0) {
        mSpeedTimer.mRate = 0.0f;
    } else {
        mSpeedTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mSpeedTimer.mTime = 0;
    unk4B4.mDuration = 0x3C;
    unk4B4.mRate = 0.016666668f;
    unk4B4.mTime = 0;
    mStartHeight = mPosition.y;
    mMoveStart = mPosition;
    mCanReflect = true;
}
