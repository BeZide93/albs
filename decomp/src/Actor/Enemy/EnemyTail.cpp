#include "Actor/Enemy/EnemyTail.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyTailTrailPoint.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069AA88;
extern s32 data_0069AA8C;
extern s32 data_0069AA90;
extern s32 data_0069AA94;

void EnemyTail::postCalc(s32 result)
{
    mLastPosition = mPosition;
    EnemyBase::postCalc(result);
}

void EnemyTail::exitDie(s32 next)
{

}

void EnemyTail::enterDie()
{
    die(-1);
    mVelocity.y = 0.0f;
}

void EnemyTail::createSegments()
{
    f32 shadowScale = 1.2f;
    Shadow* newHeadShadow = new Shadow(this, 0);
    mHeadShadow = newHeadShadow;
    field<f32>(newHeadShadow, 0x10) = 1.2f;
    field<f32>(newHeadShadow, 0x14) = 10.0f;
    field<f32>(newHeadShadow, 0x18) = 1.2f;
    (newHeadShadow)->updateScale2();
    Shadow* headShadow = mHeadShadow;
    headShadow->mOffset.x = 0.0f;
    headShadow->mOffset.y = 0.1f;
    headShadow->mOffset.z = 0.0f;
    mParts.addShadow(mHeadShadow);
    s32 i = 0;
    s32 segmentIndex = i;
    s32 v7 = i;
    do {
        EnemyTailSegment* enemyTailSegment = &mSegments[i];
        enemyTailSegment->mPosition = mPosition;
        enemyTailSegment->mAngle = mAngle;
        ActorModel* actorModel = createActorModel(mProfile, sEnemyTailParam.mModelFlags, sEnemyTailParam.mModelIndex, segmentIndex + 1, v7, v7);
        enemyTailSegment->mModel = actorModel;
        addModel(actorModel, 0xB, -1.0f);
        ActorModel* model = enemyTailSegment->mModel;
        ActorModel* model2 = mModel;
        model->mFlags |= 0x40000000;
        model->mScale = model2->mScale;
        Shadow* newShadow = new Shadow(this, 0);
        enemyTailSegment->mShadow = newShadow;
        mParts.addShadow(newShadow);
        Shadow* shadow13 = enemyTailSegment->mShadow;
        shadowScale = segmentIndex == 0 ? shadowScale * 0.8f : shadowScale * 0.6f;
        shadow13->mScale.x = shadowScale;
        shadow13->mScale.y = 10.0f;
        shadow13->mScale.z = shadowScale;
        shadow13->updateScale2();
        i++;
        sead::Vector3f* vector3f = &enemyTailSegment->mShadow->mOffset;
        segmentIndex++;
        vector3f->x = 0.0f;
        vector3f->y = 0.1f;
        vector3f->z = 0.0f;
    } while (i != 2);
    s32 j = 0;
    do {
        s32 v16 = j * 5;
        j++;
        s32 trailPoint = (s32)((u8*)this + v16 * 4 + 0x924);
        field<s32>(trailPoint, 0x0) = bits(mPosition.x);
        field<s32>(trailPoint, 0x4) = bits(mPosition.y);
        field<s32>(trailPoint, 0x8) = bits(mPosition.z);
        field<s32>(trailPoint, 0x10) = bits(mPosition.y);
        field<s32>(trailPoint, 0xC) = mAngle;
    } while (j != 16);
}

void EnemyTail::exitMove(s32 next)
{

}

void EnemyTail::enterMove()
{
    mEnemyFlags |= 128;
}

void EnemyTail::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Move) return;
    mStateMachine.change(mLife <= 0 ? 2 : 0);
}

void EnemyTail::init()
{
    EnemyBase::init();
    updateSegments(false);
}

void EnemyTail::updateSegments(bool isStill)
{
    s32 movement[4];
    f32 x;
    f32 delay;
    s32 isReacting;
    s32 movesRigidly;
    mHeadShadow->followActor();
    if (!isStill) {
        s32 state = (u8)mReaction->mStateMachine.mState;
        if (state == 0x13 || state == 5 || state == 6 || state == 2 || state == 0xB) {
            isReacting = 1;
        } else {
            isReacting = 0;
            if (!mWasKnockedBack) {
                movesRigidly = 0;
                goto L44;
            }
        }
        movesRigidly = 1;
    L44:;
        s32 v5 = mTrailHeightIndex + 1;
        mTrailHeightIndex = v5;
        if ((u32)v5 >= 16) mTrailHeightIndex = 0;
        if (movesRigidly == 0) {
            s32 v6 = mTrailIndex + 1;
            mTrailIndex = v6;
            if ((u32)v6 >= 16) mTrailIndex = 0;
            s32 trailIndex = mTrailIndex;
            EnemyTailTrailPoint* enemyTailTrailPoint = &mTrail[safeIndex(trailIndex, 16)];
            enemyTailTrailPoint->mPosition = mPosition;
            s32 trailIndex2 = mTrailIndex;
            mTrail[safeIndex(trailIndex2, 16)].mAngle = mAngle;
        }
        s32 trailHeightIndex = mTrailHeightIndex;
        mTrail[safeIndex(trailHeightIndex, 16)].mHeight = mPosition.y;
        s32 hasMoved = mPosition.x == mLastPosition.x && mPosition.z == mLastPosition.z ? 0 : 1;
        s32 trailHeightIndex2 = (s32)movement;
        ((sead::Vector3f*)trailHeightIndex2)->setSub(mPosition, mLastPosition);
        f32 moveX = field<f32>(movement, 0x0);
        f32 moveZ = field<f32>(movement, 0x8);
        if ((movesRigidly & hasMoved) != 0) {
            s32 i = 0;
            trailHeightIndex2 = i;
            do {
                EnemyTailTrailPoint* enemyTailTrailPoint2 = &mTrail[trailHeightIndex2];
                if (mTrailIndex != i) enemyTailTrailPoint2->mPosition = mPosition;
                trailHeightIndex2++;
                i++;
            } while (trailHeightIndex2 != 16);
        }
        s32 v8 = movesRigidly;
        if (v8 != 0) trailHeightIndex2 = mTrailHeightIndex;
        if (v8 == 0) {
            trailHeightIndex2 = mTrailIndex;
            delay = 5.5f;
        } else {
            delay = 3.0f;
        }
        s32 pointIndex = trailHeightIndex2 & 0xF;
        for (s32 j = 0; j != 2; j++) {
            s32 delayFrames = toInt(delay);
            for (s32 k = 0; k < delayFrames; k++) {
                pointIndex--;
                if (pointIndex < 0) pointIndex = 0xF;
            }
            delay *= 0.8f;
            EnemyTailTrailPoint* enemyTailTrailPoint3 = &mTrail[safeIndex(pointIndex, 16)];
            EnemyTailSegment* enemyTailSegment = &mSegments[j];
            if (movesRigidly == 0) {
                enemyTailSegment->mPosition = enemyTailTrailPoint3->mPosition;
                enemyTailSegment->mAngle = enemyTailTrailPoint3->mAngle;
            } else {
                enemyTailSegment->mPosition.y = enemyTailTrailPoint3->mHeight;
                if (hasMoved != 0) {
                    f32 newZ = enemyTailSegment->mPosition.z + moveZ;
                    enemyTailSegment->mPosition.x += moveX;
                    enemyTailSegment->mPosition.z = newZ;
                }
            }
        }
        mWasKnockedBack = isReacting;
    } else {
        for (s32 m = 0; m != 2; m++) {
            EnemyTailSegment* enemyTailSegment2 = &mSegments[m];
            enemyTailSegment2->mPosition.y = mPosition.y;
            ActorModel* model = enemyTailSegment2->mModel;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, enemyTailSegment2->mAngle, &enemyTailSegment2->mPosition);
            ActorModel* model2 = enemyTailSegment2->mModel;
            ActorModel* model3 = mModel;
            model2->mFlags |= 0x40000000;
            model2->mScale = model3->mScale;
            enemyTailSegment2->mModel->updateMatrix();
            enemyTailSegment2->mShadow->setPosition(&enemyTailSegment2->mPosition);
        }
    }
    f32 segmentScale = 1.2f;
    s32 n = 0;
    s32 segmentIndex = n;
    do {
        ActorModel* model4 = mModel;
        EnemyTailSegment* enemyTailSegment3 = &mSegments[n];
        ActorModel* model5 = enemyTailSegment3->mModel;
        model5->mFlags |= 0x40000000;
        segmentScale = segmentIndex == 0 ? segmentScale * 0.8f : segmentScale * 0.6f;
        model5->mScale = model4->mScale;
        ActorModel* model6 = mModel;
        Shadow* shadow = enemyTailSegment3->mShadow;
        f32 scaleZ = model6->mScale.z * segmentScale;
        shadow->mScale.x = model6->mScale.x * segmentScale;
        shadow->mScale.y = 10.0f;
        shadow->mScale.z = scaleZ;
        shadow->updateScale2();
        ActorModel* model7 = enemyTailSegment3->mModel;
        model7->mFlags |= 0x40000000;
        makeMatrixY(&model7->mMatrix, enemyTailSegment3->mAngle, &enemyTailSegment3->mPosition);
        enemyTailSegment3->mModel->updateMatrix();
        enemyTailSegment3->mShadow->setPosition(&enemyTailSegment3->mPosition);
        n++;
        segmentIndex++;
    } while (n != 2);
}

void EnemyTail::exitReaction(s32 next)
{

}

void EnemyTail::enterReaction()
{
    mVelocity.y = 0.0f;
}

EnemyTailSegment::EnemyTailSegment()
{
    mAngle = 0;
}

void EnemyTail::calc()
{
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        move();
        mWallAngleSum = 0;
        mWallContactNum = 0;
        updateCollision();
        updateModel(NULL, 0);
    }
    updateSegments(false);
}

void EnemyTail::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyTail::onCollide(ContactInfo* contact)
{
    s32 wallAngle;
    u16 attribute = contact->mAttribute;
    if (passesWhenSmall(attribute & 0x1F, (u32)(attribute & 0x7E0) >> 5)) return false;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        f32 z = contact->mNormal.z;
        f32 x = contact->mNormal.x;
        if (z == 0.0f && x == 0.0f) {
            wallAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    wallAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    wallAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                wallAngle = atanTable(-z / x) + 0x40000000;
            } else {
                wallAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                wallAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                wallAngle = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            wallAngle = 0x40000000 - atanTable(z / x);
        } else {
            wallAngle = atanTable(x / z);
        }
        f32 angleDifference = (f32)(s16)((mAngle + (s32)(s32)0x80000000 >> 16) - (wallAngle >> 16));
        if (!(angleDifference > 0.0f)) angleDifference = -angleDifference;
        if (toInt(angleDifference) << 16 < 0x60000000) {
            mWallAngleSum = mWallAngleSum + ((u32)wallAngle >> 16);
            mWallContactNum++;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyTail::executeMove()
{
    f32 x;
    s32 newTurnSpeed2;
    s32 angle;
    s32 newAngle = mTurnSpeed + mAngle;
    mAngle = newAngle;
    f32* sinCos = &sSinCosTable[((u32)newAngle >> 0x18) * 4];
    mPosition.x = mPosition.x + (*sinCos + sinCos[1] * ((f32)(u32)(newAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.12f;
    mPosition.z = mPosition.z + (sinCos[2] + sinCos[3] * ((f32)(u32)(newAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.12f;
    s32 turnFrames = mTurnFrames;
    if (turnFrames != 0) {
        mTurnFrames = turnFrames - 1;
        if (turnFrames != 1) {
            if (mWallContactNum == 0) goto L7D;
            mTurnFrames = toUInt(20.0f + getRandom()->getF32() * 1.0f * 35.0f);
            s32 wallAngle = mWallAngleSum / mWallContactNum << 16;
            bool turnsAlongWall = checkChance(0x32);
            if (!turnsAlongWall) {
                mAngle = wallAngle;
            } else {
                s32 angle2 = mAngle;
                f32 difference = (f32)(s16)((angle2 + 0x40000000 >> 16) - (wallAngle >> 16));
                if (!(difference > 0.0f)) difference = -difference;
                s32 v6 = toInt(difference) << 16;
                f32 difference2 = (f32)(s16)((angle2 + (s32)(s32)0xC0000000 >> 16) - (wallAngle >> 16));
                if (!(difference2 > 0.0f)) difference2 = -difference2;
                mAngle = v6 < toInt(difference2) << 16 ? angle2 + 0x40000000 : angle2 + (s32)(s32)0xC0000000;
            }
            f32 random = getRandom()->getF32();
            if (random * 1.0f >= 0.5f) goto L7D;
            f32 x5 = (f32)mTurnSpeed * -1.0f;
            s32 newTurnSpeed = toInt(x5);
            if ((f32)newTurnSpeed != x5 && !(0.0f <= x5)) newTurnSpeed--;
            mTurnSpeed = newTurnSpeed;
            goto L7D;
        }
    }
    mTurnFrames = toUInt(30.0f + getRandom()->getF32() * 1.0f * 140.0f);
    x = (f32)mTurnSpeed * -1.0f;
    newTurnSpeed2 = toInt(x);
    if ((f32)newTurnSpeed2 != x && !(0.0f <= x)) newTurnSpeed2--;
    mTurnSpeed = newTurnSpeed2;
    angle = mAngle;
    mAngle = newTurnSpeed2 > 0 ? angle + 0x40000000 : angle + (s32)(s32)0xC0000000;
L7D:;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
}

EnemyTail::EnemyTail(ActorParam* param)
    : EnemyBase(param, &sEnemyTailParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_0069AA88;
    s32 v2 = data_0069AA8C;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mHeadShadow = NULL;
    mWallAngleSum = 0;
    mWallContactNum = 0;
    mTrailIndex = 0;
    mTrailHeightIndex = 0;
    mWasKnockedBack = false;
    mLastPosition = mPosition;
    mTurnFrames = 0xB4;
    mTurnSpeed = 0x1000000;
    s32 v5 = data_0069AA90;
    s32 v6 = data_0069AA94;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v5;
    mCollideDelegate.mFunction[1] = v6;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createSegments();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyTail::enterMove, &EnemyTail::executeMove, &EnemyTail::exitMove);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyTail::enterReaction, &EnemyTail::executeReaction, &EnemyTail::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTail::enterDie, &EnemyTail::executeDie, &EnemyTail::exitDie);
    mStateMachine.change(cState_Move);
    mEnemyFlags = (mEnemyFlags & ~0x800 | 0x8000) & ~0x10000;
}

EnemyTail::~EnemyTail()
{

}
