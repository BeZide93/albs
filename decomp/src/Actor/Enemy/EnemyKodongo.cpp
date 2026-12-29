#include "Actor/Enemy/EnemyKodongo.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/CastLine.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_00697634[];
extern s32 data_0069763C;
extern s32 data_00697640;
extern s32 data_0070ABF4;
extern f32 sEnemyKodongoWallCos;
extern s32 data_0070ABFC;
extern s32 sEnemyKodongoHalfSightAngle;

bool EnemyKodongo::isWallAhead()
{
    s32 query[11];
    sead::Vector3f start;
    sead::Vector3f end;
    start = mPosition;
    makeVector(&end, mAngle, 1.0f);
    end.y = 0.0f;
    end.setAdd(end, start);
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&start;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x1C) = (s32)&end;
    field<s32>(query, 0xC) = mId;
    field<u16>(query, 0x10) = (u16)mRoom;
    field<s32>(query, 0x14) = 0x78;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
}

void EnemyKodongo::chooseDirection()
{
    s32 newDirection;
    s32 excluded = -1;
    if (mHasFired) {
        s8 direction = mDirection;
        if ((u32)direction < 4) excluded = direction + 2 & 3;
        if ((u32)direction >= 4) excluded = -1;
        mHasFired = false;
    }
    do {
        newDirection = (s8)sPadMgr->mRandom.getU32(4);
    } while (mDirection == newDirection || newDirection == excluded);
    s8 direction2 = mDirection;
    s32 opposite = (u32)direction2 < 4 ? direction2 + 2 & 3 : -1;
    if (opposite == newDirection) {
        mTurnBackTimer.mDuration = 0x14;
        mTurnBackTimer.mRate = 0.05f;
        mTurnBackTimer.mTime = 0;
    }
    mDirection = newDirection;
    s32 frames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x3C;
    mTurnTimer.mDuration = frames;
    if (frames == 0) {
        mTurnTimer.mRate = 0.0f;
    } else {
        mTurnTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTurnTimer.mTime = 0;
}

void EnemyKodongo::executeFireEd()
{
    applyGravity(&mVelocity.y, true, getGravity());
    updateFireShape(true);
    if (mFireLength == 0.0f) mFireCollider->mIsEnabled = false;
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyKodongo::executeFireSt()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (isAnimEnd()) mStateMachine.change(cState_Fire);
}

void EnemyKodongo::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

// Grows the fire's collider to its reach, or shrinks it from the mouth outward at the end.
f32 EnemyKodongo::updateFireShape(bool isEnding)
{
    f32 sin;
    sead::Vector3f offset;
    s32 cos[5];
    sead::Vector3f mouthPosition;
    f32 newLength;
    f32 targetLength = sEnemyKodongoFireLength;
    f32 fireReach = mFireReach;
    f32 reachLength = targetLength * fireReach;
    if (isEnding) targetLength = 0.0f;
    f32 step = fireReach * 0.35f;
    f32 fireLength = mFireLength;
    if (!isEnding) targetLength = reachLength;
    f32 x3 = targetLength;
    if (!(fireLength < x3)) {
        if (!(fireLength > x3)) goto L2A;
        newLength = fireLength - step;
        if (!(newLength <= targetLength) && !(newLength > fireLength)) goto L29;
    } else {
        newLength = fireLength + step;
        if (!(targetLength <= newLength) && !(fireLength > newLength)) goto L29;
    }
    mFireLength = targetLength;
    goto L2A;
L29:;
    mFireLength = newLength;
L2A:;
    CollisionShape* fireShape = mFireShape;
    if (!mAimsAtPlayer) {
        sinCos(&sin, (f32*)cos, mAngle);
        f32 sin2 = sin;
        f32 x9 = field<f32>(cos, 0x0);
        field<f32>(fireShape, 0x74) = 1.0f;
        field<f32>(fireShape, 0x80) = 0.0f;
        field<f32>(fireShape, 0x70) = 0.0f;
        field<f32>(fireShape, 0x78) = 0.0f;
        field<f32>(fireShape, 0x68) = 0.0f;
        field<f32>(fireShape, 0x64) = x9;
        field<f32>(fireShape, 0x6C) = sin2;
        field<f32>(fireShape, 0x7C) = -sin2;
        field<f32>(fireShape, 0x84) = x9;
    } else {
        makeRotationZXY((sead::Matrix33f*)((u8*)fireShape + 0x64), mFirePitch, mAngle, 0);
    }
    f32 x14 = mFireLength * 1.1f;
    f32 x15 = sEnemyKodongoFireHeight * 1.1f;
    field<f32>(fireShape, 0x58) = sEnemyKodongoFireWidth * 1.1f;
    field<f32>(fireShape, 0x5C) = x15;
    field<f32>(fireShape, 0x60) = x14;
    if (isEnding) x15 = reachLength;
    bool aimsAtPlayer = mAimsAtPlayer;
    f32 centerDistance = isEnding ? x15 - mFireLength * 0.5f : mFireLength * 0.5f;
    if (!aimsAtPlayer) {
        makeVector(&offset, mAngle, centerDistance);
        offset.y = 0.0f;
    } else {
        makeVector(&offset, mFirePitch, mAngle, centerDistance);
    }
    s32 mouthJoint = mMouthJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[mouthJoint];
    mouthPosition.x = matrix34f->m[0][3];
    mouthPosition.y = matrix34f->m[1][3];
    mouthPosition.z = matrix34f->m[2][3];
    offset.setAdd(offset, mouthPosition);
    fireShape->mPosition = offset;
    fireShape->update();
    return mFireLength;
}

void EnemyKodongo::enterReaction()
{

}

void EnemyKodongo::enterToPlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    f32 z;
    mVelocity.z = 0.0f;
    mAimsAtPlayer = true;
    mVelocity.x = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    toPlayer.setSub(*playerPosition, mPosition);
    f32 x5 = toPlayer.x;
    z = toPlayer.z;
    mFirePitch = -getAngle(toPlayer.y, __builtin_sqrtf(x5 * x5 + z * z));
    toPlayer.setSub(*playerPosition, mPosition);
    mTargetAngle = getAngle(toPlayer.x, toPlayer.z);
    playAnim(2, -1, 0);
}

void EnemyKodongo::enterToPlayerEd()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    playAnim(3, 0, 0);
}

void EnemyKodongo::updateFireEffect(xlink::HandleELink* effect)
{
    s32 bb0[34];
    s32 mouthJoint = mMouthJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[mouthJoint];
    f32 mouthX = matrix34f->m[0][3];
    f32 mouthY = matrix34f->m[1][3];
    f32 mouthZ = matrix34f->m[2][3];
    if (!mAimsAtPlayer) {
        makeVector((sead::Vector3f*)bb0, mAngle, 1.0f);
        field<f32>(bb0, 0x4) = 0.0f;
    } else {
        makeVector((sead::Vector3f*)bb0, mFirePitch, mAngle, 1.0f);
    }
    xlink::EventELink* event = effect->mEvent;
    if (event && event->mId == effect->mId) {
        field<f32>(bb0, 0x70) = 0.0f;
        field<f32>(bb0, 0x74) = 1.0f;
        field<f32>(bb0, 0x78) = 0.0f;
        f32 x9 = field<f32>(bb0, 0x0) * 0.0f + field<f32>(bb0, 0x4) * 1.0f + field<f32>(bb0, 0x8) * 0.0f;
        if (!(x9 > 0.0f)) x9 = -x9;
        if (x9 > 0.999f) {
            field<f32>(bb0, 0x70) = 1.0f;
            field<f32>(bb0, 0x74) = 0.0f;
        }
        crossProduct((sead::Vector3f*)((s32)bb0 + 0x7C), (sead::Vector3f*)((s32)bb0 + 0x70), (sead::Vector3f*)bb0);
        f32 x14 = field<f32>(bb0, 0x80);
        f32 x15 = field<f32>(bb0, 0x84);
        field<f32>(bb0, 0x5C) = field<f32>(bb0, 0x7C);
        field<f32>(bb0, 0x60) = x14;
        field<f32>(bb0, 0x64) = x15;
        ((sead::Vector3f*)((s32)bb0 + 0x5C))->normalize();
        crossProduct((sead::Vector3f*)((s32)bb0 + 0x7C), (sead::Vector3f*)bb0, (sead::Vector3f*)((s32)bb0 + 0x5C));
        f32 x24 = field<f32>(bb0, 0x80);
        f32 x25 = field<f32>(bb0, 0x84);
        field<f32>(bb0, 0x50) = field<f32>(bb0, 0x7C);
        field<f32>(bb0, 0x54) = x24;
        field<f32>(bb0, 0x58) = x25;
        ((sead::Vector3f*)((s32)bb0 + 0x50))->normalize();
        field<s32>(bb0, 0x10) = field<s32>(bb0, 0x5C);
        field<s32>(bb0, 0x20) = field<s32>(bb0, 0x60);
        field<s32>(bb0, 0x30) = field<s32>(bb0, 0x64);
        field<s32>(bb0, 0x14) = field<s32>(bb0, 0x50);
        field<s32>(bb0, 0x24) = field<s32>(bb0, 0x54);
        field<s32>(bb0, 0x34) = field<s32>(bb0, 0x58);
        field<s32>(bb0, 0x18) = field<s32>(bb0, 0x0);
        field<s32>(bb0, 0x28) = field<s32>(bb0, 0x4);
        field<s32>(bb0, 0x38) = field<s32>(bb0, 0x8);
        field<f32>(bb0, 0x1C) = mouthX;
        field<f32>(bb0, 0x2C) = mouthY;
        field<f32>(bb0, 0x3C) = mouthZ;
        effect->mEvent->setMatrix((sead::Matrix34f*)((s32)bb0 + 16), 1.0f);
    }
    xlink::EventELink* event2 = effect->mEvent;
    nw::eft::EmitterSet* emitterSet = NULL;
    if (event2 && event2->mId == effect->mId) {
        s32 flags = event2->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
            if (!emitterSet2 || event2->mEffect.mCreateId != emitterSet2->mCreateId) goto L7C;
            if (emitterSet2->mEmitterNum <= 0) return;
        }
        emitterSet = event2->mEffect.mEmitterSet;
    }
L7C:;
    if (emitterSet) emitterSet->mDirectionSpeedRatio = mFireReach * 1.1f;
}

EnemyReactionKind EnemyKodongo::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (damage->mDamage != 0) {
        s32 v = (s8)damage->unk26;
        if (v == 9 || v == 0xA || v == 0xC) {
            s8 kind = damage->mKind;
            if (kind == 0 || kind == 5 || kind == 6 || kind == 7 || kind == 8 || kind == 9 || kind == 0xA || kind == 0xD || kind == 0xE || kind == 0xF) mFiresAfterReaction = true;
        }
    }
    mStatus |= 128;
    return reaction;
}

void EnemyKodongo::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 7 && state != 8 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    u32 time = mAttackWaitTimer.mTime;
    if (time < mAttackWaitTimer.mDuration) mAttackWaitTimer.mTime = (s32)time + 1;
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    move();
    mWasTouchingWall = mIsTouchingWall;
    mIsTouchingWall = false;
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyKodongo::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyKodongo::onCollide(ContactInfo* contact)
{
    sead::Vector3f forward;
    if ((lsl(1, contact->mAttribute & 0x1F) & 0x58) != 0) {
        f32 x = sead::Vector3f::ez.x;
        f32 y = sead::Vector3f::ez.y;
        forward.z = sead::Vector3f::ez.z;
        forward.x = x;
        forward.y = y;
        rotateY(&forward, mAngle);
        if ((data_0070ABF4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070ABF4) != 0) {
            s32 angle = (s32)(s32)0x80000000 - mTurnSpeed;
            f32* p = &sSinCosTable[((u32)angle >> 0x18) * 4];
            sEnemyKodongoWallCos = p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
        }
        if (contact->mNormal.x * forward.x + contact->mNormal.y * forward.y + contact->mNormal.z * forward.z < sEnemyKodongoWallCos) mIsTouchingWall = true;
    }
    return EnemyBase::onCollide(contact);
}

void EnemyKodongo::executeFire()
{
    s32 pitch[2];
    applyGravity(&mVelocity.y, true, getGravity());
    updateFireEffect(&mBreathEffect);
    updateFireShape(false);
    s32 aimsAtPlayer = mAimsAtPlayer;
    if (aimsAtPlayer != 0) aimsAtPlayer = mFirePitch;
    field<s32>(pitch, 0x0) = aimsAtPlayer;
    mFireReach = checkFireReach(NULL, NULL, (s32*)pitch);
    if ((s32)mStateMachine.mTimer > mFireFrames || !mFireCollider->mIsEnabled) mStateMachine.change(cState_FireEd);
    playSE2(sead::SafeString("SE_Kodongo_FRAME"), NULL);
}

void EnemyKodongo::executeMove()
{
    s32 pitch;
    s32 isTimeUp;
    s32 turnSpeed = mTurnSpeed;
    s32 targetAngle = (u8)mDirection << 0x1E;
    if ((u16)mArgs[1] == 1) targetAngle += 0x20000000;
    s32 hasTurned = chase(&mAngle, targetAngle, turnSpeed);
    setVelocity(mAngle, 0.05f);
    applyGravity(&mVelocity.y, true, getGravity());
    if (hasTurned != 0) {
        u32 time = mTurnBackTimer.mTime;
        if (mTurnBackTimer.mDuration > time) mTurnBackTimer.mTime = (s32)time + 1;
    }
    u32 time2 = mTurnTimer.mTime;
    if (time2 < mTurnTimer.mDuration) {
        mTurnTimer.mTime = (s32)time2 + 1;
        if (!mIsTouchingWall || mWasTouchingWall) goto L2A;
    }
    chooseDirection();
L2A:;
    if (mAttackWaitTimer.mDuration > mAttackWaitTimer.mTime || !canFireAtPlayer()) {
        u32 time3 = mStateTimer.mTime;
        u32 duration = mStateTimer.mDuration;
        u32 v9 = duration;
        if (time3 < v9) {
            duration = (s32)time3 + 1;
            isTimeUp = 0;
        } else {
            isTimeUp = 1;
        }
        s32 canStop = isTimeUp & hasTurned;
        if ((time3 >= v9) == 0) mStateTimer.mTime = duration;
        if (canStop != 0) {
            if (checkChance(0x46) && mTurnBackTimer.mDuration <= mTurnBackTimer.mTime && !isWallAhead()) {
                pitch = 0;
                f32 reach = checkFireReach(NULL, NULL, &pitch);
                mFireReach = reach;
                if (reach * sEnemyKodongoFireLength * 1.1f > 2.0f) {
                    mStateMachine.change(cState_FireSt);
                    return;
                }
            }
            mStateMachine.change(cState_Wait);
        }
    } else {
        mStateMachine.change(cState_ToPlayer);
    }
}

void EnemyKodongo::executeWait()
{
    applyGravity(&mVelocity.y, true, getGravity());
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
}

EnemyKodongo::EnemyKodongo(ActorParam* param)
    : EnemyBase(param, &sEnemyKodongoParam)
{
    s32 ownerId;
    mStateMachine.mOwner = NULL;
    mFireShape = createShape(1);
    mFireCollider = new Collider();
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mTurnTimer.mTime = 0;
    mTurnTimer.mDuration = 0;
    mTurnTimer.mRate = 1.0f;
    mTurnBackTimer.mTime = 0;
    mTurnBackTimer.mDuration = 0;
    mTurnBackTimer.mRate = 1.0f;
    mAttackWaitTimer.mTime = 0;
    mAttackWaitTimer.mDuration = 0;
    mAttackWaitTimer.mRate = 1.0f;
    mTurnSpeed = 0x8000000;
    mFirePitch = 0;
    mTargetAngle = 0;
    mDirection = (u32)(mAngle + 0x20000000) >> 0x1E;
    mFireLength = 0.0f;
    mMouthJoint = -1;
    mFireFrames = 0;
    mIsTouchingWall = false;
    mWasTouchingWall = false;
    mHasFired = false;
    mAimsAtPlayer = false;
    mHasFireHit = false;
    mFiresAfterReaction = false;
    copy<2>((void*)mOwnCollisionDelegate.mFunction, (void*)data_00697634);
    mOwnCollisionDelegate.mOwner = this;
    s32 v3 = data_0069763C;
    mFireDelegate.mFunction[1] = data_00697640;
    mFireDelegate.mFunction[0] = v3;
    mFireDelegate.mOwner = this;
    mFireReach = 1.0f;
    mBreathEffect.mEvent = NULL;
    mBreathEndEffect.mEvent = NULL;
    createAnim(0xD);
    for (s32 i = 0; i < 0xD; i++) {
        addAnim(i, sEnemyKodongoAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, "Kodongo");
    startMaterialAnim();
    mEnemyFlags &= ~0x200;
    setMaterialAnimFrame((u16)mArgs[2] == 0 ? 0.0f : 1.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    updateModel(NULL, 0);
    mFireCollider->mIsEnabled = false;
    mFireShape->mAttribute = 0x1A0;
    HitAttr* hitAttr2 = getHitAttr(1);
    ownerId = mId;
    initCollider(mFireCollider, mFireShape, hitAttr2, &ownerId, param->mRoom, (ContactDelegate*)&mFireDelegate, 0xFFFF);
    CollisionShape* fireShape = mFireShape;
    s32 v26 = fireShape->mFlags & ~8;
    fireShape->mFlags = v26;
    mFireShape->mFlags = v26 | 0x20000;
    mFireShape->mFlags = v26 | 0x60000;
    mFireShape->update();
    sead::Vector3f* vector3f = &mFireCollider->mAttr.mAttackDirection;
    makeVector(vector3f, param->mAngleY, 1.0f);
    vector3f->y = 0.0f;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mMouthJoint = mModel->findJoint("mouth");
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyKodongo::enterWait, &EnemyKodongo::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyKodongo::enterMove, &EnemyKodongo::executeMove, &EnemyKodongo::exitMove);
    mStateMachine.registerState(cState_ToPlayer, "cState_ToPlayer", &EnemyKodongo::enterToPlayer, &EnemyKodongo::executeToPlayer, NULL);
    mStateMachine.registerState(cState_ToPlayerEd, "cState_ToPlayerEd", &EnemyKodongo::enterToPlayerEd, &EnemyKodongo::executeToPlayerEd, NULL);
    mStateMachine.registerState(cState_FireSt, "cState_FireSt", &EnemyKodongo::enterFireSt, &EnemyKodongo::executeFireSt, NULL);
    mStateMachine.registerState(cState_Fire, "cState_Fire", &EnemyKodongo::enterFire, &EnemyKodongo::executeFire, &EnemyKodongo::exitFire);
    mStateMachine.registerState(cState_FireEd, "cState_FireEd", &EnemyKodongo::enterFireEd, &EnemyKodongo::executeFireEd, &EnemyKodongo::exitFireEd);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKodongo::enterReaction, &EnemyKodongo::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKodongo::enterDie, &EnemyKodongo::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mEnemyFlags |= 0x8000;
    setFallAnim(0xC);
    setLaunchAnim(0xC, -1);
    mStunAnim = 0xB;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setKnockBackAnim(7, -1, 0x7FFF);
    setDieKnockBack(9, 0xA, -1, 0.23f, 0.02f, 32, false, 0x7FFF);
}

EnemyKodongo::~EnemyKodongo()
{

}

bool EnemyKodongo::canFireAtPlayer()
{
    f32 work[7];
    if (getPlayerDistanceSq() < 16.0f) {
        if ((u16)mArgs[2] != 0) {
            if ((data_0070ABFC & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070ABFC) != 0) {
                f32 halfAngle = (f32)sEnemyKodongoSightAngle * 0.5f;
                s32 v2 = toInt(halfAngle);
                if ((f32)v2 != halfAngle && !(0.0f <= halfAngle)) v2--;
                sEnemyKodongoHalfSightAngle = v2;
            }
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            ((sead::Vector3f*)&work[4])->setSub(*playerPosition, mPosition);
            f32 work2 = work[4];
            f32 work3 = work[6];
            work[1] = flt(-getAngle(work[5], __builtin_sqrtf(work2 * work2 + work3 * work3)));
            ((sead::Vector3f*)&work[4])->setSub(*playerPosition, mPosition);
            s32 playerAngle = getAngle(work[4], work[6]);
            work[3] = flt(playerAngle);
            work[2] = flt(mAngle - playerAngle);
            s32 absDifference = absAngle((s32*)&work[2]);
            if ((u32)absDifference >= (u32)sEnemyKodongoHalfSightAngle) return false;
            s32 absPitch = absAngle((s32*)&work[1]);
            if ((u32)absPitch >= (u32)sEnemyKodongoPitchMax) return false;
            f32 reach = checkFireReach((f32*)work, (s32*)&work[3], (s32*)&work[1]);
            if (!(reach > work[0])) return false;
        }
        return true;
    }
    return false;
}

// The distance from the mouth to the position, as a part of the fire's full length.
f32 EnemyKodongo::getFireReach(sead::Vector3f* position, bool isPitched)
{
    f32 reach;
    s32 mouthJoint = mMouthJoint;
    H3dSkeletonState* skeletonState = mModel->mSkeletonState;
    f32 mouthY = skeletonState->mMatrices[mouthJoint].m[1][3];
    sead::Matrix34f* mouthMatrix = &skeletonState->mMatrices[mouthJoint];
    f32 deltaX = mouthMatrix->m[0][3] - position->x;
    f32 fullLength = sEnemyKodongoFireLength * 1.1f;
    f32 deltaZ = mouthMatrix->m[2][3] - position->z;
    if (!isPitched) {
        reach = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ) / fullLength;
        if (!(reach > 1.0f)) return reach;
    } else {
        f32 deltaY = mouthY - position->y;
        reach = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ) / fullLength;
        if (!(reach > 1.0f)) return reach;
    }
    reach = 1.0f;
    return reach;
}

// The reach up to the first obstacle; playerReach gets the part needed to reach the player.
f32 EnemyKodongo::checkFireReach(f32* playerReach, s32* angleY, s32* angleX)
{
    sead::Vector3f target;
    sead::Vector3f mouthPosition;
    sead::Vector3f end;
    sead::Vector3f direction;
    f32 x;
    f32 reach;
    s32 mouthJoint = mMouthJoint;
    sead::Matrix34f* mouthMatrix = &mModel->mSkeletonState->mMatrices[mouthJoint];
    mouthPosition.x = mouthMatrix->m[0][3];
    mouthPosition.y = mouthMatrix->m[1][3];
    mouthPosition.z = mouthMatrix->m[2][3];
    makeVector(&direction, *angleX, angleY ? *angleY : mAngle, sEnemyKodongoFireLength * 1.1f);
    target.setAdd(mouthPosition, direction);
    end = target;
    if (playerReach) *playerReach = getFireReach(Actor::getPlayerPosition(), *angleX != 0 ? 1 : 0);
    LineHit hit;
    bool isBlocked = castLine(this, &mouthPosition, &end, &hit, 1, 0, 0xF);
    if (!isBlocked) {
        reach = 1.0f;
    } else {
        reach = getFireReach((sead::Vector3f*)&hit, *angleX != 0 ? 1 : 0);
    }
    return reach;
}
