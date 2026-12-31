#include "Actor/Object/MojWaterFlow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojWaterMoveStatue.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_0069DDF4[];
extern s32 data_0069DDFC;
extern s32 data_0069DE00;

void MojWaterFlow::enterOff()
{
    AnimRequest animRequest;
    Animator* materialAnimator = mMaterialAnimator;
    mCollider.mIsEnabled = false;
    if (!materialAnimator) return;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&animRequest);
}

void MojWaterFlow::enterToOn()
{
    s16 delay = mArgs[2];
    mDelayTimer.mDuration = delay;
    if (delay == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)delay;
    }
    mDelayTimer.mTime = 0;
}

void MojWaterFlow::enterToOff()
{
    s16 delay = mArgs[2];
    mDelayTimer.mDuration = delay;
    if (delay == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)delay;
    }
    mDelayTimer.mTime = 0;
}

bool MojWaterFlow::onHit(ContactInfo* contact)
{
    s32 isStatue;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        MojWaterMoveStatue* statue = sead::DynamicCast<MojWaterMoveStatue>(actor);
        if (statue) {
            isStatue = 1;
            return isStatue;
        }
    }
    isStatue = 0;
    return isStatue;
}

bool MojWaterFlow::filterPlayer(ContactInfo* contact)
{
    bool isAccepted = isPlayerId(&contact->mOtherId);
    if (isAccepted) {
        if (Actor::isPlayerScaled()) {
            isAccepted = false;
        } else {
            isAccepted = true;
        }
    }
    return isAccepted;
}

void MojWaterFlow::executeOn()
{
    if (mFlagNums[0] != 0 && (mIsFlagInverted || !isFlagOn(0)) && (mIsFlagInverted != 1 || isFlagOn(0))) mStateMachine.change(cState_ToOff);
}

// The player is also pulled toward the middle line of the current.
void MojWaterFlow::calc()
{
    s32 bc0[35];
    f32 x27;
    f32 x28;
    f32 x29;
    f32 x37;
    f32 x38;
    f32 x39;
    f32 z;
    f32 x;
    f32 y;
    s32 m;
    s32 m2;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    f32 length = mLength;
    CollisionShape* shape = mShape;
    f32 x6 = field<f32>(shape, 0x58);
    f32 x7 = field<f32>(shape, 0x5C);
    field<f32>(bc0, 0x50) = 0.0f;
    field<f32>(bc0, 0x54) = 0.0f;
    field<f32>(bc0, 0x58) = length * 0.5f;
    transformVector((sead::Vector3f*)((s32)bc0 + 0x50), &mRotation, (sead::Vector3f*)((s32)bc0 + 0x50));
    ((sead::Vector3f*)((s32)bc0 + 0x1C))->setAdd(mPosition, *(sead::Vector3f*)((s32)bc0 + 0x50));
    copy<3>(bc0, (void*)((s32)bc0 + 0x1C));
    switch (shape->mType) {
    case cCollisionShapeType_Point:
        shape->mPosition.x = field<f32>(bc0, 0x0);
        shape->mPosition.y = field<f32>(bc0, 0x4);
        shape->mPosition.z = field<f32>(bc0, 0x8);
        break;
    case cCollisionShapeType_Plane:
        m = bits(mRotation.m[1][1]);
        m2 = bits(mRotation.m[2][1]);
        field<s32>(shape, 0x58) = bits(mRotation.m[0][1]);
        field<s32>(shape, 0x5C) = m;
        field<s32>(shape, 0x60) = m2;
        break;
    case cCollisionShapeType_Sphere:
        shape->mPosition.x = field<f32>(bc0, 0x0);
        shape->mPosition.y = field<f32>(bc0, 0x4);
        shape->mPosition.z = field<f32>(bc0, 0x8);
        field<f32>(shape, 0x58) = x6 * 0.5f;
        break;
    case cCollisionShapeType_Cylinder:
        shape->mPosition.x = field<f32>(bc0, 0x0);
        shape->mPosition.y = field<f32>(bc0, 0x4);
        shape->mPosition.z = field<f32>(bc0, 0x8);
        field<f32>(shape, 0x58) = x6;
        field<f32>(shape, 0x5C) = x7;
        field<f32>(shape, 0x60) = length;
        break;
    case cCollisionShapeType_Box:
        shape->mPosition.x = field<f32>(bc0, 0x0);
        shape->mPosition.y = field<f32>(bc0, 0x4);
        shape->mPosition.z = field<f32>(bc0, 0x8);
        copyMatrix((sead::Matrix33f*)((u8*)shape + 0x64), &mRotation);
        field<f32>(shape, 0x58) = x6;
        field<f32>(shape, 0x5C) = x7;
        field<f32>(shape, 0x60) = length;
        break;
    case cCollisionShapeType_Capsule:
        field<s32>(bc0, 0x5C) = bits(mRotation.m[0][1]);
        field<s32>(bc0, 0x60) = bits(mRotation.m[1][1]);
        field<s32>(bc0, 0x64) = bits(mRotation.m[2][1]);
        ((sead::Vector3f*)((s32)bc0 + 0x6C))->setMul(*(sead::Vector3f*)((s32)bc0 + 0x5C), x7);
        copy<3>((void*)((s32)bc0 + 0x28), (void*)((s32)bc0 + 0x6C));
        ((sead::Vector3f*)((s32)bc0 + 0x6C))->setAdd(*(sead::Vector3f*)bc0, *(sead::Vector3f*)((s32)bc0 + 0x28));
        x27 = field<f32>(bc0, 0x6C);
        x28 = field<f32>(bc0, 0x70);
        x29 = field<f32>(bc0, 0x74);
        ((sead::Vector3f*)((s32)bc0 + 0x6C))->setMul(*(sead::Vector3f*)((s32)bc0 + 0x5C), x7);
        copy<3>((void*)((s32)bc0 + 0x18), (void*)((s32)bc0 + 0x6C));
        ((sead::Vector3f*)((s32)bc0 + 0x6C))->setSub(*(sead::Vector3f*)bc0, *(sead::Vector3f*)((s32)bc0 + 0x18));
        x37 = field<f32>(bc0, 0x6C);
        x38 = field<f32>(bc0, 0x70);
        x39 = field<f32>(bc0, 0x74);
        field<f32>(shape, 0x58) = x27;
        field<f32>(shape, 0x5C) = x28;
        field<f32>(shape, 0x60) = x29;
        field<f32>(shape, 0x64) = x37;
        field<f32>(shape, 0x68) = x38;
        field<f32>(shape, 0x6C) = x39;
        field<f32>(shape, 0x70) = x6 * 0.5f;
        break;
    case 0: case 2: case 3: case 4: default:
        break;
    }
    shape->update();
    ActorModel* model = mModel;
    if (model && model->mIsVisible) {
        ActorModel* model2 = mModel;
        z = mStartScale.z;
        model2->mFlags |= 0x40000000;
        model2->mScale.x = 1.0f;
        model2->mScale.y = 1.0f;
        model2->mScale.z = z;
        makeMatrix((sead::Matrix34f*)((s32)bc0 + 16), &mRotation, &mPosition);
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        copyMatrix(&model3->mMatrix, (sead::Matrix34f*)((s32)bc0 + 16));
        mModel->updateMatrix();
    }
    s8 state = mStateMachine.mState;
    MojWaterFlow* sPlayerMgr2 = this;
    if (state != 0 && state != 1) {
        field<s32>(bc0, 0x0) = 0;
        field<s32>(bc0, 0x4) = 0;
        sPlayerMgr2 = (MojWaterFlow*)sPlayerMgr2->checkHitInRoom(sPlayerMgr2->mShape, (ContactDelegate*)&sPlayerMgr2->mPlayerFilter, 0x100, (ContactDelegate*)field<s32>(bc0, 0x0), (HitAttr*)field<s32>(bc0, 0x4));
        if (sPlayerMgr2) {
            sPlayerMgr2 = (MojWaterFlow*)sPlayerMgr;
            if (sPlayerMgr2) {
                copy<3>((void*)((s32)bc0 + 32), &mFlowVelocity);
                s32 length2 = bits(mLength);
                field<f32>(bc0, 0x4C) = 0.0f;
                field<f32>(bc0, 0x50) = 0.0f;
                field<s32>(bc0, 0x54) = length2;
                CollisionShape* shape2 = mShape;
                field<f32>(bc0, 0x50) = 0.0f + field<f32>(shape2, 0x5C);
                transformVector((sead::Vector3f*)((s32)bc0 + 0x4C), (sead::Matrix33f*)((u8*)shape2 + 0x64), (sead::Vector3f*)((s32)bc0 + 0x4C));
                ((sead::Vector3f*)((s32)bc0 + 0x4C))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x4C), mPosition);
                copy<3>((void*)((s32)bc0 + 0x64), sPlayerMgr->mPlayerPosition);
                field<f32>(bc0, 0x2C) = 0.0f;
                field<f32>(bc0, 0x58) = 0.0f;
                field<f32>(bc0, 0x5C) = 0.0f;
                field<f32>(bc0, 0x60) = 0.0f;
                field<f32>(bc0, 0x5C) = 0.0f + field<f32>(shape2, 0x5C);
                transformVector((sead::Vector3f*)((s32)bc0 + 0x58), (sead::Matrix33f*)((u8*)shape2 + 0x64), (sead::Vector3f*)((s32)bc0 + 0x58));
                ((sead::Vector3f*)((s32)bc0 + 0x58))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x58), mPosition);
                copy<3>((void*)((s32)bc0 + 0x30), (void*)((s32)bc0 + 0x58));
                copy<3>((void*)((s32)bc0 + 0x3C), (void*)((s32)bc0 + 0x4C));
                calcSegmentDistanceSq((sead::Vector3f*)((s32)bc0 + 0x64), (Segment3f*)((s32)bc0 + 0x30), (f32*)((s32)bc0 + 0x2C));
                f32 x80 = mPosition.x;
                f32 x81 = field<f32>(bc0, 0x2C);
                field<f32>(bc0, 0x70) = x80 + (field<f32>(bc0, 0x4C) - x80) * x81;
                y = mPosition.y;
                field<f32>(bc0, 0x74) = y + (field<f32>(bc0, 0x50) - y) * x81;
                f32 z2 = mPosition.z;
                field<f32>(bc0, 0x78) = z2 + (field<f32>(bc0, 0x54) - z2) * x81;
                ((sead::Vector3f*)((s32)bc0 + 0x7C))->setSub(*(sead::Vector3f*)((s32)bc0 + 0x70), *(sead::Vector3f*)((s32)bc0 + 0x64));
                copy<3>((void*)((s32)bc0 + 0x14), (void*)((s32)bc0 + 0x7C));
                ((sead::Vector3f*)((s32)bc0 + 0x7C))->setDiv(*(sead::Vector3f*)((s32)bc0 + 0x14), 32.0f);
                copy<3>((void*)((s32)bc0 + 8), (void*)((s32)bc0 + 0x7C));
                ((sead::Vector3f*)((s32)bc0 + 32))->setAdd(*(sead::Vector3f*)((s32)bc0 + 32), *(sead::Vector3f*)((s32)bc0 + 8));
                field<f32>(bc0, 0x24) += 0.025f;
                ((sead::Vector3f*)((s32)bc0 + 32))->setSub(*(sead::Vector3f*)((s32)bc0 + 32), *sPlayerMgr->mPlayerVelocity);
                sPlayerMgr->startSwimFlowing((sead::Vector3f*)((s32)bc0 + 32));
            }
        }
    }
}

void MojWaterFlow::executeOff()
{
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) mStateMachine.change(cState_ToOn);
}

void MojWaterFlow::executeToOn()
{
    u32 time = mDelayTimer.mTime;
    if (time < mDelayTimer.mDuration) {
        mDelayTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_On);
}

MojWaterFlow::MojWaterFlow(ActorParam* param)
    : Actor(param), mShape(createShape(0))
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Matrix34f matrix;
    sead::Vector3f center;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b88;
    sead::Vector3f centerOffset;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    f32 z;
    s32 m;
    s32 m2;
    f32 x43;
    f32 y2;
    f32 z2;
    f32 x51;
    f32 y3;
    f32 z3;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    unk434 = 0;
    mMaterialAnimator = NULL;
    mDelayTimer.mTime = 0;
    mDelayTimer.mDuration = 0;
    mDelayTimer.mRate = 1.0f;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mIsFlagInverted = args;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DDF4);
    mHitDelegate.mOwner = this;
    s32 v2 = data_0069DDFC;
    mPlayerFilter.mFunction[1] = data_0069DE00;
    mPlayerFilter.mFunction[0] = v2;
    mPlayerFilter.mOwner = this;
    f32 scaledLength = param->mScale.z * 3.0f;
    mLength = scaledLength;
    if (scaledLength <= 1.0f) scaledLength = 1.0f;
    mLength = scaledLength;
    mFlags |= 2;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Off, "cState_Off", &MojWaterFlow::enterOff, &MojWaterFlow::executeOff, NULL);
    mStateMachine.registerState(cState_ToOn, "cState_ToOn", &MojWaterFlow::enterToOn, &MojWaterFlow::executeToOn, NULL);
    mStateMachine.registerState(cState_On, "cState_On", &MojWaterFlow::enterOn, &MojWaterFlow::executeOn, NULL);
    mStateMachine.registerState(cState_ToOff, "cState_ToOff", &MojWaterFlow::enterToOff, &MojWaterFlow::executeToOff, NULL);
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) {
        mStateMachine.change(cState_On);
    } else {
        mStateMachine.change(cState_Off);
    }
    Animator* materialAnimator = mMaterialAnimator;
    if (materialAnimator) {
        AnimTrack* tracks = materialAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
    }
    makeRotationXYZ(&mRotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    mFlowVelocity.x = 0.0f;
    mFlowVelocity.y = 0.0f;
    mFlowVelocity.z = 0.16f;
    transformVector(&mFlowVelocity, &mRotation, &mFlowVelocity);
    f32 length = mLength;
    CollisionShape* shape = mShape;
    f32 sizeX = field<f32>(shape, 0x58);
    f32 sizeY = field<f32>(shape, 0x5C);
    centerOffset.x = 0.0f;
    centerOffset.y = 0.0f;
    centerOffset.z = length * 0.5f;
    transformVector(&centerOffset, &mRotation, &centerOffset);
    vector3.setAdd(mPosition, centerOffset);
    y = vector3.y;
    z = vector3.z;
    center.x = vector3.x;
    center.y = y;
    center.z = z;
    switch (shape->mType) {
    case cCollisionShapeType_Point:
        shape->mPosition = center;
        break;
    case cCollisionShapeType_Plane:
        m = bits(mRotation.m[1][1]);
        m2 = bits(mRotation.m[2][1]);
        field<s32>(shape, 0x58) = bits(mRotation.m[0][1]);
        field<s32>(shape, 0x5C) = m;
        field<s32>(shape, 0x60) = m2;
        break;
    case cCollisionShapeType_Sphere:
        shape->mPosition = center;
        field<f32>(shape, 0x58) = sizeX * 0.5f;
        break;
    case cCollisionShapeType_Cylinder:
        shape->mPosition = center;
        field<f32>(shape, 0x58) = sizeX;
        field<f32>(shape, 0x5C) = sizeY;
        field<f32>(shape, 0x60) = length;
        break;
    case cCollisionShapeType_Box:
        shape->mPosition = center;
        copyMatrix((sead::Matrix33f*)((u8*)shape + 0x64), &mRotation);
        field<f32>(shape, 0x58) = sizeX;
        field<f32>(shape, 0x5C) = sizeY;
        field<f32>(shape, 0x60) = length;
        break;
    case cCollisionShapeType_Capsule:
        vector.x = mRotation.m[0][1];
        vector.y = mRotation.m[1][1];
        vector.z = mRotation.m[2][1];
        vector2.setMul(vector, sizeY);
        vector4 = vector2;
        vector5.setAdd(center, vector4);
        x43 = vector5.x;
        y2 = vector5.y;
        z2 = vector5.z;
        vector7.setMul(vector, sizeY);
        vector6 = vector7;
        vector8.setSub(center, vector6);
        x51 = vector8.x;
        y3 = vector8.y;
        z3 = vector8.z;
        field<f32>(shape, 0x58) = x43;
        field<f32>(shape, 0x5C) = y2;
        field<f32>(shape, 0x60) = z2;
        field<f32>(shape, 0x64) = x51;
        field<f32>(shape, 0x68) = y3;
        field<f32>(shape, 0x6C) = z3;
        field<f32>(shape, 0x70) = sizeX * 0.5f;
        break;
    case 0: case 2: case 3: case 4: default:
        break;
    }
    shape->update();
    ActorModel* model = mModel;
    if (model && model->mIsVisible) {
        ActorModel* model2 = mModel;
        f32 z4 = mStartScale.z;
        model2->mFlags |= 0x40000000;
        model2->mScale.x = 1.0f;
        model2->mScale.y = 1.0f;
        model2->mScale.z = z4;
        makeMatrix(&matrix, &mRotation, &mPosition);
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        copyMatrix(&model3->mMatrix, &matrix);
        mModel->updateMatrix();
    }
    b88 = mId;
    if (initCollider(&mCollider, mShape, mHitAttr, &b88, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF)) mCollider.mAttr.mAttackDirection = mFlowVelocity;
}

MojWaterFlow::~MojWaterFlow()
{

}

bool PlayerMgr::startSwimFlowing(sead::Vector3f* velocity)
{
    return mStateMgr->startSwimFlowing(velocity);
}
