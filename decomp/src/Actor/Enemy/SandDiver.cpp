#include "Actor/Enemy/SandDiverParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDeviland.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/SandDiver.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 data_006A6C98;
extern f32 data_006A6C9C;
extern s32 data_006A6CA0;
extern s32 data_006A6CA4;
extern s32 data_006A6CA8;
extern s32 data_006A6CAC;

// Says whether the pillar is up already.
bool ObjSandPillar::requestBreak()
{
    f32 x;
    s32 state = (u8)mStateMachine.mState;
    if (state != 0) {
        if (!mIsBreakRequested) {
            Actor* actor = sActorMgr->mTable.findById(mRodId);
            ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
            if (objSandRod) {
                if (!objSandRod->mIsDestroyRequested) objSandRod->mIsDestroyRequested = true;
                mIsBreakRequested = true;
                s32 isSquare = mSize.x == mSize.z ? 1 : 0;
                s32 mesh = mModel->findMesh(sSandPillarMeshNames[(isSquare ^ 1)]);
                mModel->setMeshVisible(false, mesh);
                mEventPlayer.setVariation(isSquare != 0 ? 2 : 3);
            }
        }
        state = 1;
    }
    return state;
}

void SandDiver::onRiseEnd()
{
    s32 v = data_007278F0;
    EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(mOwner);
    if (enemyBase) {
        s32 enemyFlags = enemyBase->mEnemyFlags;
        v = (unk75 != 0 ? enemyFlags & ~0x20000 : enemyFlags & ~0x60000) | 16;
        enemyBase->mEnemyFlags = v;
    }
}

void SandDiver::onDiveStart()
{
    s32 v = data_007278F0;
    EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(mOwner);
    if (enemyBase) {
        s32 enemyFlags = enemyBase->mEnemyFlags;
        v = (unk75 != 0 ? enemyFlags | 0x20000 : enemyFlags | 0x60000) & ~16;
        enemyBase->mEnemyFlags = v;
    }
}

void EnemyDeviland::enterStandby()
{
    mEnemyFlags &= ~0x84;
    playAnim(1, -1, 0);
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
}

void SandDiver::hide()
{
    if (mState != cSandDiverState_Above) return;
    mState = cSandDiverState_Under;
    sead::Vector3f* position = mPosition;
    position->y -= mMaxDepth;
    mDepth = mMaxDepth;
    onDiveStart();
}

void EnemyHockBock::exitStandby(s32 next)
{
    mEnemyFlags |= 0x8C;
    mSandDiver.useNormalContacts();
}

void SandDiver::useNormalContacts()
{
    s32 v = data_006A6CA8;
    s32 v2 = data_006A6CAC;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v;
    mOwnContactDelegate.mFunction[1] = v2;
}

void EnemyHockBock::enterStandby()
{
    mStaysInSand = true;
    mEnemyFlags &= ~0x8C;
    mSandDiver.useHiddenContacts();
}

void SandDiver::useHiddenContacts()
{
    s32 v = data_006A6CA0;
    s32 v2 = data_006A6CA4;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v;
    mOwnContactDelegate.mFunction[1] = v2;
}

// While hidden it passes through sand pillars.
bool SandDiver::onHiddenContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x7E0) == 0x1E0 && (attribute & 0x1F) == 6) unk72 = 1;
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjSandPillar) {
            bool breaksSandPillars = mBreaksSandPillars;
            mTouchesSandPillar = true;
            if (!breaksSandPillars) return false;
            ObjSandPillar* objSandPillar = sead::DynamicCast<ObjSandPillar>(actor);
            if (!objSandPillar) return false;
            objSandPillar->requestBreak();
            return false;
        }
        if (mIgnoredActorId == actorId) return false;
    }
    if (!(0.0f > contact->mNormal.y)) {
        if ((contact->mAttribute & 0x7E0) == 0xC0) mTouchesSand = true;
        return true;
    }
    return false;
}

void SandDiver::onSandPillarHold()
{

}

bool SandDiver::onContact(ContactInfo* contact)
{
    s32 result;
    s32 isSolid = 1;
    u16 attribute = contact->mAttribute;
    s32 v3 = attribute & 0x7E0;
    s32 v4 = 0x1E0;
    if (v3 == v4) {
        v3 = attribute & 0x1F;
        v4 = 6;
    }
    if (v3 == v4) unk72 = 1;
    s32 otherId = contact->mOtherId;
    Actor* actor = sActorMgr->mTable.findById(otherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjSandPillar) {
            if (!isGroundContact(&contact->mAttribute, &contact->mNormal, false)) {
                if (contact->mNormal.y < 0.0f) isSolid = 0;
            } else if (mSandPillarId == 0) {
                ObjSandPillar* objSandPillar = sead::DynamicCast<ObjSandPillar>(actor);
                if (objSandPillar && objSandPillar->requestBreak()) {
                    onSandPillarStart();
                    mSandPillarId = otherId;
                    if (mIsLiftedOnSandPillar) {
                        s32 liftDuration = mLiftDuration;
                        mLiftTimer.mDuration = liftDuration;
                        if (liftDuration == 0) {
                            mLiftTimer.mRate = 0.0f;
                        } else {
                            mLiftTimer.mRate = 1.0f / (f32)(u32)liftDuration;
                        }
                        mLiftTimer.mTime = 0;
                    }
                }
            }
        }
        if (mIgnoredActorId == actorId) {
            result = 0;
            return result;
        }
        if (isSolid == 0) goto L62;
    }
    if ((contact->mAttribute & 0x7E0) == 0xC0) mTouchesSand = true;
L62:;
    result = isSolid;
    return result;
}

void SandDiver::update()
{
    f32 depth2;
    u32 time2;
    u32 duration2;
    s32 isDiveDone;
    s32 diveFramesLeft;
    f32 diveDepth;
    sead::Vector3f* position3;
    u32 duration3;
    u32 time3;
    f32 depth3;
    u32 time4;
    s32 isRiseDone;
    s32 riseFramesLeft;
    f32 riseDepth;
    sead::Vector3f* position4;
    f32 x;
    s32 sandPillarId = mSandPillarId;
    if (sandPillarId != 0) {
        Actor* actor = sActorMgr->mTable.findById(sandPillarId);
        if (!actor) {
            SandDiverState state = mState;
            if (state != cSandDiverState_Under && state != cSandDiverState_Dive && state != cSandDiverState_Held) goto L1B;
        } else {
            SandDiverState state2 = mState;
            ObjSandPillar* objSandPillar = sead::DynamicCast<ObjSandPillar>(actor);
            if (objSandPillar) {
                if (state2 != cSandDiverState_Held && !objSandPillar->mHasBody) {
                    onSandPillarHold();
                    sead::Vector3f* position = mPosition;
                    mHeldPosition.x = position->x;
                    mHeldPosition.y = position->y;
                    f32 z = position->z;
                    mState = cSandDiverState_Held;
                    mHeldPosition.z = z;
                }
                if (objSandPillar->mIsBroken == 1) {
                    SandDiverState state3 = mState;
                    if (state3 == cSandDiverState_Under || state3 == cSandDiverState_Dive || state3 == cSandDiverState_Held) {
                        mState = cSandDiverState_Above;
                        onRiseEnd();
                        mDepth = 0.0f;
                    }
                    onSandPillarEnd();
                    mSandPillarId = 0;
                }
                if (!mIsLiftedOnSandPillar) goto L7B;
                f32 depth = mDepth;
                u32 time = mLiftTimer.mTime;
                u32 duration = mLiftTimer.mDuration;
                if (time < duration) {
                    time = (s32)time + 1;
                    mLiftTimer.mTime = time;
                }
                s32 liftFramesLeft = duration - time;
                if (liftFramesLeft <= 1) liftFramesLeft = 1;
                f32 liftDepth = depth + (0.0f - depth) * (1.0f / (f32)liftFramesLeft);
                mDepth = liftDepth;
                sead::Vector3f* position2 = mPosition;
                position2->y = position2->y - (liftDepth - depth);
                goto L7B;
            }
            if (state2 != cSandDiverState_Under && state2 != cSandDiverState_Dive && state2 != cSandDiverState_Held) goto L1B;
        }
        mState = cSandDiverState_Above;
        onRiseEnd();
        mDepth = 0.0f;
    L1B:;
        onSandPillarEnd();
        mSandPillarId = 0;
    }
L7B:;
    switch (mState) {
    case cSandDiverState_Dive:
        depth2 = mDepth;
        time2 = mTimer.mTime;
        duration2 = mTimer.mDuration;
        if (time2 < duration2) {
            time2 = (s32)time2 + 1;
            mTimer.mTime = time2;
            isDiveDone = 0;
        } else {
            isDiveDone = 1;
        }
        diveFramesLeft = duration2 - time2;
        if (diveFramesLeft <= 1) diveFramesLeft = 1;
        diveDepth = depth2 + (mMaxDepth - depth2) * (1.0f / (f32)diveFramesLeft);
        mDepth = diveDepth;
        position3 = mPosition;
        position3->y = position3->y - (diveDepth - depth2);
        if (isDiveDone != 0) mState = cSandDiverState_Under;
        break;
    case cSandDiverState_Rise:
        duration3 = mTimer.mDuration;
        time3 = mTimer.mTime;
        depth3 = mDepth;
        if (time3 < duration3) {
            time4 = (s32)time3 + 1;
            mTimer.mTime = time4;
            isRiseDone = 0;
        } else {
            time4 = mTimer.mTime;
            isRiseDone = 1;
        }
        riseFramesLeft = duration3 - time4;
        if (riseFramesLeft <= 1) riseFramesLeft = 1;
        riseDepth = depth3 + (0.0f - depth3) * (1.0f / (f32)riseFramesLeft);
        mDepth = riseDepth;
        position4 = mPosition;
        position4->y = position4->y - (riseDepth - depth3);
        if (isRiseDone != 0) {
            mState = cSandDiverState_Above;
            onRiseEnd();
        }
        break;
    case cSandDiverState_Under: default:
        break;
    }
    if (mIsOwnerEnemy) mOwner->mDropHeight = mDepth;
}

// Pushes the hidden enemy out of walls and the ground at the depth where it is; true when it was pushed.
bool SandDiver::collide(sead::Vector3f* velocity)
{
    s32 query[15];
    s32 b1058[3];
    s32 b104c[3];
    sead::Vector3f correction;
    s32 wallQuery[15];
    sead::Vector3f wallEnd;
    sead::Vector3f wallCorrection;
    sead::Vector3f wallStart;
    s32 b64[11];
    s32 x;
    s32 y;
    SandDiverState state = mState;
    if (state == cSandDiverState_Held) {
        sead::Vector3f* position = mPosition;
        position->x = mHeldPosition.x;
        position->y = mHeldPosition.y;
        position->z = mHeldPosition.z;
        if (velocity) {
            velocity->x = 0.0f;
            velocity->y = 0.0f;
            velocity->z = 0.0f;
        }
    } else if (state < cSandDiverState_Above || state == (SandDiverState)5) {
        f32 wallRadius = mWallRadius;
        mTouchesSandPillar = false;
        mTouchesSand = false;
        unk72 = 0;
        EnemyBase* owner = mOwner;
        s32 isMoved = 0;
        if (wallRadius > 0.0f) {
            field<s32>(b64, 0x10) = (u16)-1 | state & (-0x10000);
            field<s32>(b64, 0x0) = 0;
            field<s32>(b64, 0x4) = 0;
            field<s32>(b64, 0x8) = 0;
            field<s32>(b64, 0xC) = 0;
            field<s32>(b64, 0x14) = 0xFF;
            field<s32>(b64, 0x18) = 0;
            field<s32>(b64, 0x1C) = 0;
            field<s32>(b64, 0x20) = 0;
            field<f32>(b64, 0x24) = 0.0f;
            field<u8>(b64, 0x28) = 0;
            field<u8>(b64, 0x29) = 1;
            memcpy(wallQuery, b64, 0x2A);
            field<f32>(wallQuery, 0x2C) = 0.0f;
            x = bits(sead::Vector3f::zero.x);
            y = bits(sead::Vector3f::zero.y);
            field<s32>(wallQuery, 0x38) = bits(sead::Vector3f::zero.z);
            field<s32>(wallQuery, 0x30) = x;
            field<s32>(wallQuery, 0x34) = y;
            wallCorrection.x = 0.0f;
            wallCorrection.y = 0.0f;
            wallCorrection.z = 0.0f;
            sead::Vector3f* position2 = mPosition;
            f32 x2 = position2->x;
            f32 y2 = position2->y;
            wallEnd.z = position2->z;
            wallEnd.x = x2;
            wallEnd.y = y2;
            wallEnd.y = y2 + mDepth;
            wallEnd.setAdd(wallEnd, mWallOffset);
            EnemyBase* owner2 = mOwner;
            f32 x7 = owner2->mPrevPosition.x;
            f32 y3 = owner2->mPrevPosition.y;
            wallStart.z = owner2->mPrevPosition.z;
            wallStart.x = x7;
            wallStart.y = y3;
            wallStart.y = y3 + mDepth;
            wallStart.setAdd(wallStart, mWallOffset);
            field<s32>(wallQuery, 0x4) = (s32)mContactDelegate;
            field<s32>(wallQuery, 0x20) = (s32)&wallStart;
            field<s32>(wallQuery, 0x1C) = (s32)&wallEnd;
            field<s32>(wallQuery, 0x0) = (s32)&wallCorrection;
            field<s32>(wallQuery, 0x2C) = bits(mWallRadius);
            s32 wallRadius2 = bits(mWallRadius);
            field<f32>(wallQuery, 0x30) = 0.0f;
            field<s32>(wallQuery, 0x34) = wallRadius2;
            field<f32>(wallQuery, 0x38) = 0.0f;
            s32 id = owner->mId;
            field<s32>(wallQuery, 0x14) = 0xDDF;
            field<s32>(wallQuery, 0xC) = id;
            field<u16>(wallQuery, 0x10) = (u16)owner->mRoom;
            if (sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)wallQuery, 0xFF, 2.0f, 4.0f)) {
                wallCorrection.y = 0.0f;
                if (wallCorrection.x != 0.0f || wallCorrection.z != 0.0f) {
                    sead::Vector3f* position3 = mPosition;
                    position3->setAdd(*position3, wallCorrection);
                    isMoved = 1;
                }
            }
        }
        field<s32>(wallQuery, 0x0) = 0;
        field<s32>(wallQuery, 0x4) = 0;
        field<s32>(wallQuery, 0x8) = 0;
        field<s16>(wallQuery, 0x10) = -1;
        field<s32>(wallQuery, 0xC) = 0;
        field<s32>(wallQuery, 0x14) = 0xFF;
        field<s32>(wallQuery, 0x18) = 0;
        field<s32>(wallQuery, 0x1C) = 0;
        field<s32>(wallQuery, 0x20) = 0;
        field<f32>(wallQuery, 0x24) = 0.0f;
        field<u8>(wallQuery, 0x28) = 0;
        field<u8>(wallQuery, 0x29) = 1;
        memcpy(query, wallQuery, 0x2A);
        field<f32>(query, 0x2C) = 0.0f;
        s32 x20 = bits(sead::Vector3f::zero.x);
        s32 y4 = bits(sead::Vector3f::zero.y);
        field<s32>(query, 0x38) = bits(sead::Vector3f::zero.z);
        field<s32>(query, 0x30) = x20;
        field<s32>(query, 0x34) = y4;
        correction.x = 0.0f;
        correction.y = 0.0f;
        correction.z = 0.0f;
        sead::Vector3f* position4 = mPosition;
        s32 x21 = bits(position4->x);
        s32 y5 = bits(position4->y);
        field<s32>(b1058, 0x8) = bits(position4->z);
        field<s32>(b1058, 0x0) = x21;
        field<s32>(b1058, 0x4) = y5;
        field<f32>(b1058, 0x4) = flt(y5) + mDepth;
        EnemyBase* owner3 = mOwner;
        s32 x22 = bits(owner3->mPrevPosition.x);
        s32 y6 = bits(owner3->mPrevPosition.y);
        field<s32>(b104c, 0x8) = bits(owner3->mPrevPosition.z);
        field<s32>(b104c, 0x0) = x22;
        field<s32>(b104c, 0x4) = y6;
        field<f32>(b104c, 0x4) = flt(y6) + mDepth;
        field<s32>(query, 0x4) = (s32)mContactDelegate;
        field<s32>(query, 0x20) = (s32)b104c;
        field<s32>(query, 0x1C) = (s32)b1058;
        field<s32>(query, 0x0) = (s32)&correction;
        field<s32>(query, 0x2C) = bits(mRadius);
        s32 radius = bits(mRadius);
        field<f32>(query, 0x30) = 0.0f;
        field<s32>(query, 0x34) = radius;
        field<f32>(query, 0x38) = 0.0f;
        s32 id2 = owner->mId;
        field<s32>(query, 0x14) = 0xDDF;
        field<s32>(query, 0xC) = id2;
        field<u16>(query, 0x10) = (u16)owner->mRoom;
        if (sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f)) {
            sead::Vector3f* position5 = mPosition;
            position5->setAdd(*position5, correction);
            if (velocity) velocity->y = getGroundVelocityY();
            isMoved = 1;
        }
        return isMoved;
    }
    return false;
}

SandDiver::SandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius)
{
    mOwner = owner;
    mPosition = position;
    f32 x = data_006A6C98;
    f32 x2 = data_006A6C9C;
    mOwnContactDelegate.mOwner = this;
    (f32&)mOwnContactDelegate.mFunction[0] = x;
    (f32&)mOwnContactDelegate.mFunction[1] = x2;
    mContactDelegate = (ContactDelegate*)&mOwnContactDelegate;
    mSandPillarId = 0;
    mState = cSandDiverState_Above;
    mLiftDuration = 0x3C;
    mIgnoredActorId = -1;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mLiftTimer.mTime = 0;
    mLiftTimer.mDuration = 0;
    mLiftTimer.mRate = 1.0f;
    mMaxDepth = depth;
    mDepth = 0.0f;
    mRadius = radius;
    f32 x3 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mWallOffset.z = sead::Vector3f::zero.z;
    mWallOffset.x = x3;
    mWallOffset.y = y;
    mWallRadius = 0.0f;
    mTouchesSandPillar = false;
    mTouchesSand = false;
    unk72 = 0;
    mIsOwnerEnemy = false;
    unk75 = a3;
    mIsLiftedOnSandPillar = false;
    mBreaksSandPillars = false;
    mIsOwnerEnemy = sead::IsDerivedFrom<EnemyBase>(owner) ? 1 : 0;
}
