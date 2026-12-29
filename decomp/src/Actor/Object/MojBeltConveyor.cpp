#include "Actor/Object/MojBeltConveyor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069C980;
extern s32 data_0069C984;
extern u8 data_0069C990[];

void MojBeltConveyor::createCollision()
{
    s32 ownerId;
    f32 x;
    if (mWidth >= 0) {
        mShape = (CollisionShapeOrientedBox*)createShape(0);
        mShape->mSize.z = (f32)mLength;
        mShape->mSize.x = (f32)mWidth;
        s32 lengthSteps = mLength - 1;
        s32 widthSteps = mWidth - 1;
        f32 angleSin = mAngleSin;
        f32 angleCos = mAngleCos;
        sead::Vector3f* shapePosition = &mShape->mPosition;
        f32 centerY = mPosition.y - 0.5f;
        f32 centerZ = angleCos * ((f32)lengthSteps * 0.5f) - angleSin * ((f32)widthSteps * 0.5f) + mPosition.z;
        f32 centerX = angleSin * ((f32)lengthSteps * 0.5f) + angleCos * ((f32)widthSteps * 0.5f) + mPosition.x;
        shapePosition->x = centerX;
        shapePosition->y = centerY;
        shapePosition->z = centerZ;
        mShapePosition.x = centerX;
        mShapePosition.y = centerY;
        mShapePosition.z = centerZ;
        mShape->update();
        CollisionBody* body = new CollisionBody();
        mCollisionBody = body;
        field<s32>(body, 0x18) = (s32)mShape;
        mCollisionBody->update();
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        mCollisionBody->mRoom = (u16)mRoom;
        s32 v11 = data_0069C980;
        s32 v12 = data_0069C984;
        mTouchDelegate.mOwner = this;
        mTouchDelegate.mFunction[0] = v11;
        mTouchDelegate.mFunction[1] = v12;
        mCollisionBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
        sCollisionMgr->addBody(mCollisionBody, 2);
    }
}

void MojBeltConveyor::enterBack()
{
    playAnim(1);
}

// Starts the mirrored frame, so that the belt's picture doesn't jump when its direction changes.
void MojBeltConveyor::playAnim(s32 anim)
{
    AnimRequest request;
    AnimTrack* tracks = mAnimator->mTracks;
    f32 frame = tracks->mFrame;
    f32 endFrame = tracks->mEndFrame;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mTrackBuffer[0].mAnim = anim;
    request.mBlendFrames = 0;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks2 = mAnimator->mTracks;
    if (tracks2->mFrame != endFrame - frame) {
        tracks2->mFrame = endFrame - frame;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = mAnimSpeed;
}

void MojBeltConveyor::initAnimator()
{
    AnimRequest request;
    ActorProfile* profile = mProfile;
    void* p = operator new(0xA8);
    if (!p) {
        mAnimator = (Animator*)p;
    } else {
        new (p) Animator(2, sEmptyString.cstr(), 1);
        mAnimator = (Animator*)p;
    }
    for (s32 v2 = 0; v2 < 2; v2++) {
        mAnimator->loadResource(v2, sMojBeltConveyorMaterialAnimNames[v2], profile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    s32 i = 0;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = i;
    request.mKeepsPrevMoving = i;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    if (mModels.mPtrNum > 0) {
        do {
            mAnimator->markAnimatedMaterials((u32)mModels.mPtrNum > (u32)i ? (ActorModel*)mModels.mPtrs[i] : NULL);
            i++;
        } while (mModels.mPtrNum > i);
    }
}

void MojBeltConveyor::postCalc(s32 result)
{
    mIsMoving = result == 0 && sEventMgr->mCurrent ? 0 : 1;
    Actor::postCalc(result);
}

void MojBeltConveyor::enterPlay()
{
    playAnim(0);
}

void MojBeltConveyor::onTouch(s32* actorId, bool isTouching)
{
    if (isPlayerId(actorId) && !Actor::isPlayerScaled()) mIsPlayerOn = true;
}

void MojBeltConveyor::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    for (s32 i = 0; mModels.mPtrNum > i; i++) {
        mAnimator->apply((u32)mModels.mPtrNum > (u32)i ? (ActorModel*)mModels.mPtrs[i] : NULL, 1);
    }
    movePlayer();
}

// Also shifts the collision box by half a unit every other frame while the player stands on the belt.
void MojBeltConveyor::movePlayer()
{
    sead::Vector3f move;
    s32 otherId;
    f32 x;
    f32 shapeX;
    f32 shapeZ;
    CollisionShapeOrientedBox* shape = mShape;
    if (shape) {
        if (!mIsPlayerOn) {
            if (mIsShapeShifted == 1) {
                shape->mPosition = mShapePosition;
                mShape->mSize.z = (f32)mLength;
                mIsShapeShifted = false;
                mShape->update();
                mCollisionBody->update();
            }
        } else {
            otherId = 0;
            f32 moveX = sead::Vector3f::zero.x;
            f32 y = sead::Vector3f::zero.y;
            f32 moveZ = sead::Vector3f::zero.z;
            if (mIsMoving) {
                f32 angleCos = mAngleCos;
                f32 angleSin = mAngleSin;
                f32 speed = mSpeed;
                if ((u8)mStateMachine.mState == cState_Back) {
                    moveX = -(speed * angleSin);
                    moveZ = -(speed * angleCos);
                } else {
                    moveX = speed * angleSin;
                    moveZ = speed * angleCos;
                }
            }
            move.x = moveX;
            move.y = y;
            move.z = moveZ;
            sPlayerMgr->addCarryMove(&move, &otherId);
            if (mIsShapeShifted == 1) {
                CollisionShapeOrientedBox* shape2 = mShape;
                shape2->mPosition = mShapePosition;
                mShape->mSize.z = (f32)mLength;
                mIsShapeShifted = false;
                mShape->update();
                mCollisionBody->update();
            } else {
                f32 y2 = mShapePosition.y;
                f32 startX = mShapePosition.x;
                f32 angleCos2 = mAngleCos;
                f32 angleSin2 = mAngleSin;
                f32 startZ = mShapePosition.z;
                sead::Vector3f* shapePosition = &mShape->mPosition;
                if ((u8)mStateMachine.mState == cState_Back) {
                    shapeX = startX - angleSin2 * 0.5f;
                    shapeZ = startZ - angleCos2 * 0.5f;
                } else {
                    shapeX = startX + angleSin2 * 0.5f;
                    shapeZ = startZ + angleCos2 * 0.5f;
                }
                shapePosition->x = shapeX;
                shapePosition->y = y2;
                shapePosition->z = shapeZ;
                mShape->mSize.z = (f32)(mLength + 1);
                mIsShapeShifted = true;
                mShape->update();
                mCollisionBody->update();
            }
        }
        mIsPlayerOn = false;
    }
}

void MojBeltConveyor::executeBack()
{
    if (!isFlagOn(0)) mStateMachine.change(cState_Play);
}

void MojBeltConveyor::executePlay()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Back);
}

MojBeltConveyor::MojBeltConveyor(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f modelPosition;
    s32* p3;
    f32 x;
    mModels.mPtrNum = 0;
    mModels.mPtrNumMax = 0;
    mModels.mPtrs = NULL;
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069C990);
    mStateMachine.mOwner = NULL;
    mShape = NULL;
    mCollisionBody = NULL;
    mShapePosition = *&sead::Vector3f::zero;
    mLength = 0;
    mAngleCos = 1.0f;
    mAngleSin = 0.0f;
    mSpeed = 0.02f;
    mAnimSpeed = 1.0f;
    mIsPlayerOn = false;
    mIsShapeShifted = false;
    mIsMoving = true;
    s32 length2 = param->mArgs[0] + 2;
    mLength = length2;
    if (length2 > 0x18) length2 = 0x18;
    mLength = length2;
    s16 width = param->mArgs[2];
    mWidth = width;
    if (width == 0) mWidth = 1;
    sinCos(&mAngleSin, &mAngleCos, mAngle);
    sead::allocatePtrArrayBuffer(&mModels, mLength, NULL, 4);
    s32 i = 0;
    if (mLength > 0) {
        for (;;) {
            s32 animIndex = 1;
            for (;;) {
                ActorModel* model = createModel(1, 0, animIndex, true, 0, 0);
                model->setPriority(0x24);
                s32 ptrNum = mModels.mPtrNum;
                if (ptrNum < mModels.mPtrNumMax) {
                    mModels.mPtrs[ptrNum] = model;
                    mModels.mPtrNum++;
                }
                s32 length = mLength;
                i++;
                if (length <= i) goto L6E;
                animIndex = 0;
                if (i == 0) break;
                if (length - 1 == i) animIndex = 2;
            }
        }
    }
L6E:;
    s32 j = 0;
    modelPosition = mPosition;
    if (mModels.mPtrNum > 0) {
        do {
            void* beltModel = (u32)mModels.mPtrNum > (u32)j ? mModels.mPtrs[j] : NULL;
            field<s32>(beltModel, 0x164) |= 0x40000000;
            makeMatrixY((sead::Matrix34f*)((u8*)beltModel + 0x80), mAngle, &modelPosition);
            ((ActorModel*)beltModel)->updateMatrix();
            j++;
            modelPosition.x += mAngleSin;
            modelPosition.z += mAngleCos;
        } while (mModels.mPtrNum > j);
    }
    createCollision();
    initAnimator();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Play, "cState_Play", &MojBeltConveyor::enterPlay, &MojBeltConveyor::executePlay, NULL);
    mStateMachine.registerState(cState_Back, "cState_Back", &MojBeltConveyor::enterBack, &MojBeltConveyor::executeBack, NULL);
    bool isBackward = isFlagOn(0);
    if (!isBackward) {
        mStateMachine.change(cState_Play);
    } else {
        mStateMachine.change(cState_Back);
    }
    s16 speedKind = param->mArgs[1];
    if (speedKind == 1) {
        p3 = &mSoundSources.mCount;
        mSpeed = 0.08f;
        mAnimSpeed = 4.0f;
    } else if (speedKind == 2) {
        p3 = &mSoundSources.mCount;
        (f32&)p3[29] = 0.02f;
        (f32&)p3[30] = 1.0f;
    } else if (speedKind == 3) {
        p3 = &mSoundSources.mCount;
        mSpeed = 0.12f;
        mAnimSpeed = 6.0f;
    } else {
        p3 = &mSoundSources.mCount;
        mSpeed = 0.04f;
        mAnimSpeed = 2.0f;
    }
    mAnimator->mTracks->mSpeed = flt(p3[30]);
    mFlags |= 4;
}

MojBeltConveyor::~MojBeltConveyor()
{

}
