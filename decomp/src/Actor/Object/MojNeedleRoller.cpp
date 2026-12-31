#include "Actor/Object/MojNeedleRoller.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Field/Course.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool MojNeedleRoller::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Ice) {
            mIsHitByIce = true;
        } else {
            if (hitKind != (HitKind)31) return false;
            mHasHitWall = true;
        }
        return true;
    }
    return false;
}

void MojNeedleRoller::enterIce()
{
    mIceTimer = getFreezeFrames();
    for (s32 i = 0; mModels.mPtrNum > i; i++) {
        setModelFrozen(mModels.at(i));
    }
    mIsHitByIce = false;
    mCollider.mIsEnabled = false;
    mCollisionBody->mIsEnabled = true;
}

void MojNeedleRoller::enterMove()
{

}

void MojNeedleRoller::enterWait()
{

}

void MojNeedleRoller::executeVibration()
{
    if (mIsHitByIce) {
        mStateMachine.change(cState_Ice);
        return;
    }
    s32 iceTimer = (s16)mIceTimer;
    if (iceTimer > 0) {
        mIceTimer = iceTimer - 1;
        s32 rollAngle = mRollAngle;
        mRollAngle = (iceTimer - 1 & 4) != 0 ? rollAngle + (s32)(s32)0xFC000000 : rollAngle + 0x4000000;
        return;
    }
    for (s32 i = 0; mModels.mPtrNum > i; i++) {
        resetModelFrozen(mModels.at(i));
    }
    mIsHitByIce = false;
    mStateMachine.change(cState_Move);
    mCollider.mIsEnabled = true;
    mCollisionBody->mIsEnabled = mIsSolid;
}

void MojNeedleRoller::checkWalls()
{
    sead::Vector3f vector;
    s32 query[15];
    s32 baseQuery[11];
    sead::Vector3f correction;
    s32 timer;
    s32 i;
    f32 x;
    if (mRestTimer <= 0) {
        s16 wallCheckTimer = mWallCheckTimer;
        if (wallCheckTimer <= 0) {
            field<s32>(baseQuery, 0x0) = 0;
            field<s32>(baseQuery, 0x14) = 0xFF;
            field<s32>(baseQuery, 0x4) = 0;
            field<s32>(baseQuery, 0x8) = 0;
            field<s32>(baseQuery, 0xC) = 0;
            field<s16>(baseQuery, 0x10) = -1;
            field<s32>(baseQuery, 0x18) = 0;
            field<s32>(baseQuery, 0x1C) = 0;
            field<s32>(baseQuery, 0x20) = 0;
            field<f32>(baseQuery, 0x24) = 0.0f;
            field<u8>(baseQuery, 0x28) = 0;
            field<u8>(baseQuery, 0x29) = 1;
            memcpy(query, baseQuery, 0x2A);
            field<f32>(query, 0x2C) = 0.0f;
            vector = *&sead::Vector3f::zero;
            correction = *&sead::Vector3f::zero;
            field<s32>(query, 0x4) = (s32)mContactDelegate;
            field<s32>(query, 0x0) = (s32)&correction;
            field<f32>(query, 0x2C) = 0.25f;
            field<s32>(query, 0x30) = bits(sead::Vector3f::zero.x);
            field<s32>(query, 0x34) = bits(sead::Vector3f::zero.y);
            field<s32>(query, 0x38) = bits(sead::Vector3f::zero.z);
            field<s32>(query, 0xC) = mId;
            field<s32>(query, 0x14) = 0xDDF;
            field<u16>(query, 0x10) = (u16)mRoom;
            s32 length = mLength;
            if (sStageMgr->mLocation.mCourse == cCourse_DungeonKame) {
                length = 1;
                i = 0;
            } else {
                i = 0;
                if (length <= 0) return;
            }
            do {
                field<s32>(query, 0x20) = (s32)&((u32)mSegments.mSize > (u32)i ? &mSegments.mBuffer[i] : mSegments.mBuffer)->mPrevPosition;
                field<s32>(query, 0x1C) = (s32)((u32)mSegments.mSize > (u32)i ? &mSegments.mBuffer[i] : mSegments.mBuffer);
                sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
                if (mHasHitWall) {
                    timer = 5;
                    goto L68;
                }
                i++;
            } while (i < length);
            return;
        }
        timer = wallCheckTimer - 1;
    L68:;
        mWallCheckTimer = timer;
    }
}

void MojNeedleRoller::updateSegments()
{
    sead::Vector3f modelPosition;
    MojNeedleRollerSegment* buffer;
    MojNeedleRollerSegment* current;
    f32 x;
    MojNeedleRollerSegment* buffer3;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    s32 i = 0;
    modelPosition.x = mPosition.x;
    modelPosition.y = y;
    modelPosition.z = z;
    modelPosition.y = y + 0.25f;
    if (mModels.mPtrNum > 0) {
        do {
            if ((u32)mSegments.mSize > (u32)i) {
                buffer = &mSegments.mBuffer[i];
                current = &mSegments.mBuffer[i];
            } else {
                buffer = mSegments.mBuffer;
                current = mSegments.mBuffer;
            }
            buffer->mPrevPosition = current->mPosition;
            ActorModel* model = mModels.at(i);
            model->mFlags |= 0x40000000;
            makeMatrix(&model->mMatrix, mRollAngle, mAngle, &modelPosition);
            model->updateMatrix();
            s32 size = mSegments.mSize;
            s32 v4 = size;
            s32 v5 = i;
            if ((u32)v4 > (u32)v5) {
                buffer3 = mSegments.mBuffer;
                size = i * 3;
            }
            i++;
            s32 v6 = (s32)((u32)v4 > (u32)v5 ? (u8*)buffer3 + size * 8 : (u8*)mSegments.mBuffer);
            field<s32>(v6, 0x0) = bits(modelPosition.x);
            field<s32>(v6, 0x4) = bits(modelPosition.y);
            field<s32>(v6, 0x8) = bits(modelPosition.z);
            modelPosition.x = modelPosition.x + mAngleCos * 0.5f;
            modelPosition.z = modelPosition.z - mAngleSin * 0.5f;
        } while (mModels.mPtrNum > i);
    }
    f32 y2 = mPosition.y;
    f32 centerY = y2;
    f32 z2 = mPosition.z;
    centerY = y2 + 0.45f;
    f32 centerZ = z2;
    s32 lengthSteps = mLength - 1;
    f32 centerX = mPosition.x + mAngleCos * ((f32)lengthSteps * 0.25f);
    centerZ = z2 - mAngleSin * ((f32)lengthSteps * 0.25f);
    sead::Vector3f* vector3f = &mShape->mPosition;
    vector3f->x = centerX;
    vector3f->y = centerY;
    vector3f->z = centerZ;
    mShape->update();
    CollisionShapeOrientedBox* attackShape = mAttackShape;
    attackShape->mPosition.x = centerX;
    attackShape->mPosition.y = centerY;
    attackShape->mPosition.z = centerZ;
    mAttackShape->update();
    mCollisionBody->update();
}

void MojNeedleRoller::enterVibration()
{
    mIceTimer = 0x28;
}

MojNeedleRollerSegment::MojNeedleRollerSegment()
{

}

void MojNeedleRoller::calc()
{
    s32 playerAngle;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateSegments();
    mHasHitWall = false;
    checkWalls();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1004, NULL, NULL);
    if (mHasHitWall == 1 && (u8)mStateMachine.mState == cState_Move) {
        mIsReversed = !mIsReversed ? 1 : 0;
        playSEAt("SE_NeedleRoller_HIT", &mShape->mPosition, NULL);
        mRestTimer = mRestFrames;
    }
    s32 angleToPlayer = getAngleToPlayer();
    playerAngle = angleToPlayer - mAngle;
    mCollider.mAttr.mAttackDirection.y = 0.0f;
    s32 angleDiff = absAngle(&playerAngle);
    if ((u32)angleDiff >= 0x40000000) {
        f32 x22 = -mAngleCos;
        mCollider.mAttr.mAttackDirection.x = -mAngleSin;
        mCollider.mAttr.mAttackDirection.z = x22;
        return;
    }
    f32 angleCos = mAngleCos;
    mCollider.mAttr.mAttackDirection.x = mAngleSin;
    mCollider.mAttr.mAttackDirection.z = angleCos;
}

void MojNeedleRoller::executeIce()
{
    s32 v;
    if (mIsHitByIce) {
        v = 2;
    } else {
        s32 iceTimer = (s16)mIceTimer;
        if (iceTimer > 0) {
            mIceTimer = iceTimer - 1;
            return;
        }
        v = 3;
    }
    mStateMachine.change(v);
}

// Only a steep surface that faces the direction it moves in counts as a wall.
bool MojNeedleRoller::onWallContact(ContactInfo* contact)
{
    s32 wallAngle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        f32 normalZ = contact->mNormal.z;
        f32 normalX = contact->mNormal.x;
        if (normalZ == 0.0f && normalX == 0.0f) {
            wallAngle = 0;
        } else if (!(normalZ >= 0.0f)) {
            if (!(normalX >= 0.0f)) {
                if (!(normalZ <= normalX)) {
                    wallAngle = (s32)(s32)0xC0000000 - atanTable(normalZ / normalX);
                } else {
                    wallAngle = atanTable(normalX / normalZ) + (s32)(s32)0x80000000;
                }
            } else if (!(-normalZ >= normalX)) {
                wallAngle = atanTable(-normalZ / normalX) + 0x40000000;
            } else {
                wallAngle = (s32)(s32)0x80000000 - atanTable(normalX / -normalZ);
            }
        } else if (!(normalX >= 0.0f)) {
            if (!(normalZ >= -normalX)) {
                wallAngle = atanTable(normalZ / -normalX) + (s32)(s32)0xC0000000;
            } else {
                wallAngle = -atanTable(-normalX / normalZ);
            }
        } else if (!(normalZ >= normalX)) {
            wallAngle = 0x40000000 - atanTable(normalZ / normalX);
        } else {
            wallAngle = atanTable(normalX / normalZ);
        }
        s32 angle = mAngle;
        if (!mIsReversed) angle += (s32)(s32)0x80000000;
        f32 angleDiff = (f32)(s16)((angle >> 16) - (wallAngle >> 16));
        if (!(angleDiff > 0.0f)) angleDiff = -angleDiff;
        if (toInt(angleDiff) << 16 < 0x20000000) mHasHitWall = true;
    }
    return false;
}

void MojNeedleRoller::executeMove()
{
    f32 x;
    if (!mIsHitByIce) {
        s16 restTimer = mRestTimer;
        if (restTimer <= 0) {
            s32 rollAngle = mRollAngle;
            if (!mIsReversed) {
                mRollAngle = rollAngle + 0x4000000;
                f32 speed = mSpeed;
                mPosition.x = mPosition.x + mAngleSin * speed;
                x = mPosition.z + mAngleCos * speed;
            } else {
                mRollAngle = rollAngle + (s32)(s32)0xFC000000;
                f32 speed2 = mSpeed;
                mPosition.x = mPosition.x - mAngleSin * speed2;
                x = mPosition.z - mAngleCos * speed2;
            }
            mPosition.z = x;
            return;
        }
        mRestTimer = restTimer - 1;
    } else {
        mStateMachine.change(cState_Ice);
    }
}

void MojNeedleRoller::executeWait()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Move);
}

// The two ends of the roller have models of their own.
static s32 getSegmentModelIndex(s32 segment, s32 length)
{
    if (segment == 0) return 2;
    return segment == length - 1 ? 1 : 0;
}

MojNeedleRoller::MojNeedleRoller(ActorParam* param)
    : Actor(param),
      mAngleCos(1.0f),
      mAngleSin(0.0f),
      mRollAngle(0),
      mShape((CollisionShapeOrientedBox*)createShape(0)),
      mAttackShape((CollisionShapeOrientedBox*)createShape(0)),
      mCollisionBody(new CollisionBody()),
      mWallDelegate(this, &MojNeedleRoller::onWallContact),
      mLength(0),
      mSpeed(0.03f),
      mIceTimer(0),
      mWallCheckTimer(0),
      mRestTimer(0),
      mRestFrames(0),
      mIsReversed(false),
      mHasHitWall(false),
      mIsHitByIce(false),
      mIsSolid(false),
      mHitDelegate(this, &MojNeedleRoller::onHit)
{
    mModels.mPtrNum = 0;
    mModels.mPtrNumMax = 0;
    mModels.mPtrs = NULL;
    mContactDelegate = (ContactDelegate*)&mWallDelegate;

    mLength = param->mArgs[0];
    if (mLength <= 0) mLength = 5;
    switch (param->mArgs[1]) {
    case 1:
        mSpeed = 0.08f;
        break;
    case 2:
        mSpeed = 0.03f;
        break;
    default:
        mSpeed = 0.05f;
        break;
    }
    if (param->mArgs[2] == 1) mIsSolid = true;
    mRestFrames = param->mArgs[3];

    sead::allocatePtrArrayBuffer(&mModels, mLength, NULL, 4);
    mSegments.allocBuffer(mLength);

    // The first ten models lie in the roller's own heap.
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mModelHeap.create(false);
    sead::Heap* modelHeap = mModelHeap.mHeap;
    sead::Heap* previousHeap = modelHeap != NULL ? sHeapMgr->setCurrentHeap(modelHeap) : cUnchanged;
    s32 segment = 0;
    for (; segment < 10 && segment < mLength; segment++) {
        mModels.pushBack(createModel(1, 0, getSegmentModelIndex(segment, mLength), true, 0, 0));
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    for (; segment < mLength; segment++) {
        mModels.pushBack(createModel(1, 0, getSegmentModelIndex(segment, mLength), true, 0, 0));
    }

    sinCos(&mAngleSin, &mAngleCos, mAngle);
    mShape->mSize.x = mLength * 0.5f;
    mShape->mSize.z = 0.4f;
    mAttackShape->mSize.x = mShape->mSize.x;
    mAttackShape->mSize.z = 0.6f;

    mCollisionBody->mShape = mShape;
    mCollisionBody->update();
    s32 bodyOwnerId = mId;
    mCollisionBody->setOwner(&bodyOwnerId);
    mCollisionBody->mRoom = mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
    mCollisionBody->mIsEnabled = mIsSolid;
    updateSegments();

    s32 ownerId = mId;
    initCollider(&mCollider, mAttackShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    mShape->mFlags |= 8;
    mShape->mFlags |= 0x100000;
    mAttackShape->mFlags |= 8;
    mAttackShape->mFlags |= 0x100000;

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojNeedleRoller::enterWait, &MojNeedleRoller::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojNeedleRoller::enterMove, &MojNeedleRoller::executeMove, NULL);
    mStateMachine.registerState(cState_Ice, "cState_Ice", &MojNeedleRoller::enterIce, &MojNeedleRoller::executeIce, NULL);
    mStateMachine.registerState(cState_Vibration, "cState_Vibration", &MojNeedleRoller::enterVibration, &MojNeedleRoller::executeVibration, NULL);
    if (param->mFlagNums[0] != 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Move);
    }
}

MojNeedleRoller::~MojNeedleRoller()
{

}
