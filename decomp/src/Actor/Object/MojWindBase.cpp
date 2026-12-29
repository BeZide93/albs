#include "Actor/Object/MojWindBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcFollowerStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069DF3C[];
extern u8 data_0069DF44[];

void MojWindBase::enterOff()
{
    mCollider.mIsEnabled = false;
}

void MojWindBase::enterToOn()
{
    s16 args = mArgs[2];
    mDelayTimer.mDuration = args;
    if (args == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mDelayTimer.mTime = 0;
}

void MojWindBase::enterToOff()
{
    s16 args = mArgs[2];
    mDelayTimer.mDuration = args;
    if (args == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mDelayTimer.mTime = 0;
}

// Carries along the one who follows the player.
bool MojWindBase::onHit(ContactInfo* contact)
{
    sead::Vector3f pull2;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f end;
    f32 rate;
    Segment3f segment3f;
    sead::Vector3f followerPosition;
    sead::Vector3f nearest;
    sead::Vector3f velocity;
    sead::Vector3f pull;
    f32 x;
    f32 y;
    f32 z;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        NpcFollower* follower = sead::DynamicCast<NpcFollower>(actor);
        if (follower) {
            velocity = mWindVelocity;
            f32 length = mLength;
            end.x = 0.0f;
            end.y = length;
            end.z = 0.0f;
            transformVector(&end, &mRotation, &end);
            end.setAdd(end, mPosition);
            followerPosition = follower->mPosition;
            rate = 0.0f;
            segment3f.mStart = mPosition;
            segment3f.mEnd = end;
            calcSegmentDistanceSq(&followerPosition, &segment3f, &rate);
            f32 x13 = mPosition.x;
            f32 rate2 = rate;
            nearest.x = x13 + (end.x - x13) * rate2;
            y = mPosition.y;
            nearest.y = y + (end.y - y) * rate2;
            z = mPosition.z;
            nearest.z = z + (end.z - z) * rate2;
            pull.setSub(nearest, followerPosition);
            vector = pull;
            pull2.setDiv(vector, 32.0f);
            vector2 = pull2;
            velocity.setAdd(velocity, vector2);
            follower->startWinded(&velocity);
            return true;
        }
    }
    return false;
}

bool MojWindBase::filterPlayer(ContactInfo* contact)
{
    bool v = isPlayerId(&contact->mOtherId);
    if (v) {
        if (Actor::isPlayerScaled()) {
            v = false;
        } else {
            v = true;
        }
    }
    return v;
}

void MojWindBase::executeOn()
{
    f32 alpha = mAlpha;
    if (alpha < 1.0f) {
        f32 x = alpha + 0.02f;
        mAlpha = x;
        if (x > 1.0f) x = 1.0f;
        mAlpha = x;
    }
    if (mFlagNums[0] != 0 && (mIsFlagInverted || !isFlagOn(0)) && (mIsFlagInverted != 1 || isFlagOn(0))) {
        mStateMachine.change(cState_ToOff);
        return;
    }
    if (!mIsLarge) {
        playSE2(sead::SafeString("SE_FanS_MOVE"), NULL);
        return;
    }
    playSE2(sead::SafeString("SE_FanL_MOVE"), NULL);
}

void MojWindBase::calc()
{
    s32 b3088[1];
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f end;
    sead::Vector3f vector;
    sead::Vector3f velocity;
    sead::Vector3f nearest;
    s32 rate[2];
    Segment3f segment3f;
    sead::Vector3f playerPosition;
    f32 x;
    bool isInside;
    f32 y;
    f32 z;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    bool isChangingRoom = sPlayerMgr->isChangingRoom();
    if (!isChangingRoom) {
        if ((u8)mStateMachine.mState == cState_Off) {
            isInside = false;
        } else {
            isInside = checkHitInRoom(mShape, (ContactDelegate*)&mPlayerFilter, 0x100, NULL, NULL);
        }
        mIsPlayerInside = isInside;
    }
    if (mIsPlayerInside && sPlayerMgr) {
        velocity = mWindVelocity;
        f32 length = mLength;
        end.x = 0.0f;
        end.y = length;
        end.z = 0.0f;
        transformVector(&end, &mRotation, &end);
        end.setAdd(end, mPosition);
        playerPosition = *sPlayerMgr->mPlayerPosition;
        field<f32>(rate, 0x0) = 0.0f;
        segment3f.mStart = mPosition;
        segment3f.mEnd = end;
        calcSegmentDistanceSq(&playerPosition, &segment3f, (f32*)rate);
        f32 x22 = mPosition.x;
        f32 x23 = field<f32>(rate, 0x0);
        nearest.x = x22 + (end.x - x22) * x23;
        y = mPosition.y;
        nearest.y = y + (end.y - y) * x23;
        z = mPosition.z;
        nearest.z = z + (end.z - z) * x23;
        if (mIsLarge == 1) {
            vector.setSub(nearest, playerPosition);
            vector2 = vector;
            vector4.setDiv(vector2, 64.0f);
            vector3 = vector4;
            velocity.setAdd(velocity, vector3);
        } else {
            vector5.setSub(nearest, playerPosition);
            vector7 = vector5;
            vector8.setDiv(vector7, 32.0f);
            vector6 = vector8;
            velocity.setAdd(velocity, vector6);
        }
        velocity.y += 0.025f;
        sPlayerMgr->startWinded(&velocity, mIsLarge == 1 ? 1 : 0);
    }
    if (mModel) {
        Animator* animator = mAnimator;
        if (animator) {
            animator->update();
            mAnimator->apply(mModel, 0);
        }
        Animator* currentAnimator = mCurrentAnimator;
        if (currentAnimator) {
            currentAnimator->update();
            mCurrentAnimator->apply(mModel, 0);
        }
        mModel->updateMatrix();
        ActorModel* model = mModel;
        if (model) {
            f32 alpha = mAlpha;
            if (!(alpha > 0.0f)) {
                model->setVisible(false);
                return;
            }
            model->setVisible(true);
            s32 i = 0;
            for (;;) {
                ActorModel* model2 = mModel;
                if (model2->mMaterialStates->mNum <= i) break;
                u32* constantColor = model2->getConstantColor(i, 1);
                field<s32>(b3088, 0x0) = *constantColor;
                field<u8>(b3088, 0x3) = alpha >= 1.0f ? 0xFF : (u8)toUInt(alpha * 255.0f);
                mModel->setConstantColor(i, 1, (u32*)b3088);
                i++;
            }
        }
    }
}

void MojWindBase::executeOff()
{
    f32 x = 0.0f;
    f32 alpha = mAlpha;
    if (alpha > x) {
        f32 x2 = alpha - 0.02f;
        mAlpha = x2;
        if (x2 > x) x = x2;
        mAlpha = x;
    }
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) mStateMachine.change(cState_ToOn);
}

void MojWindBase::executeToOn()
{
    u32 time = mDelayTimer.mTime;
    if (mDelayTimer.mDuration > time) {
        mDelayTimer.mTime = (s32)time + 1;
    } else {
        if (!mIsLarge) {
            playSE(sead::SafeString("SE_FanS_MOVE_START"), NULL);
        } else {
            playSE(sead::SafeString("SE_FanL_MOVE_START"), NULL);
        }
        mStateMachine.change(cState_On);
    }
}

MojWindBase::MojWindBase(ActorParam* param)
    : Actor(param), mShape(createShape(0))
{
    sead::Vector3f vector10;
    sead::Matrix34f matrix;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    s32 b10d0[1];
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    AnimRequest animRequest;
    s32 b64;
    s32 string2[2];
    s32 string[2];
    f32 x;
    f32 y;
    f32 z;
    sead::Vector3f* vector3f;
    f32 z2;
    s32 m;
    f32 y2;
    f32 z3;
    f32 x86;
    f32 y3;
    f32 z4;
    f32 y4;
    f32 z5;
    f32 x94;
    f32 y5;
    f32 z6;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mCurrentAnimator = NULL;
    mDelayTimer.mTime = 0;
    mDelayTimer.mDuration = 0;
    mDelayTimer.mRate = 1.0f;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mIsFlagInverted = args;
    mAlpha = 0.0f;
    mIsPlayerInside = false;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DF3C);
    mHitDelegate.mOwner = this;
    copy<2>((void*)mPlayerFilter.mFunction, (void*)data_0069DF44);
    mPlayerFilter.mOwner = this;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWindS) {
        mIsLarge = true;
        mLength = param->mScale.y * 3.0f;
        mModel = NULL;
    } else {
        mIsLarge = false;
        mLength = param->mScale.y * 2.0f;
        mModel = createModel(1, 0, 0, true, 0, 0);
    }
    makeRotationXYZ(&mRotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    f32 length = mLength;
    mLength = length > 1.0f ? length : 1.0f;
    ActorModel* model = mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    }
    if (!mIsLarge) {
        mAnimator = new Animator(1, sEmptyString, 1);
        ModelResource* modelResources = mProfile->mModelResources[0];
        new (((sead::SafeString*)string2)) sead::SafeString("AirCurrent");
        mAnimator->loadResource(0, (*(sead::SafeString*)string2), modelResources);
        mAnimator->createBuffers(-1, -1, NULL);
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        animRequest.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&animRequest);
        mAnimator->mTracks->mSpeed = 0.0f;
        Animator* p2 = new Animator(1, sEmptyString, 1);
        bool isLarge = mIsLarge;
        mCurrentAnimator = p2;
        ModelResource* modelResources2 = mProfile->mModelResources[0];
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_006F5988;
        if (!isLarge) {
            ((sead::SafeString*)string)->mStringTop = "AirCurrent1";
            mCurrentAnimator->loadResource(0, (*(sead::SafeString*)string), modelResources2);
        } else {
            ((sead::SafeString*)string)->mStringTop = "AirCurrentL";
            mCurrentAnimator->loadResource(0, (*(sead::SafeString*)string), modelResources2);
        }
        mCurrentAnimator->createBuffers(-1, -1, NULL);
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        animRequest.mTrackBuffer[0].mLoops = -1;
        mCurrentAnimator->play(&animRequest);
    }
    if (mModel) {
        s32 i = 0;
        for (;;) {
            H3dMaterialStates* materialStates = mModel->mMaterialStates;
            if (materialStates->mNum <= i) break;
            H3dMaterialState* states = materialStates->mStates;
            s32 v23 = i * 0x11;
            s32 v24 = v23 * 5;
            s32 v25 = (s32)((u8*)states + v24 * 4);
            if ((s32)((u8*)states + v24 * 4) != 0) field<u16>(v25, 0x0) |= 0x400;
            i++;
        }
    }
    mFlags |= 2;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Off, "cState_Off", &MojWindBase::enterOff, &MojWindBase::executeOff, NULL);
    mStateMachine.registerState(cState_ToOn, "cState_ToOn", &MojWindBase::enterToOn, &MojWindBase::executeToOn, NULL);
    mStateMachine.registerState(cState_On, "cState_On", &MojWindBase::enterOn, &MojWindBase::executeOn, NULL);
    mStateMachine.registerState(cState_ToOff, "cState_ToOff", &MojWindBase::enterToOff, &MojWindBase::executeToOff, NULL);
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) {
        mAlpha = 1.0f;
        mStateMachine.change(cState_On);
    } else {
        mAlpha = 0.0f;
        mStateMachine.change(cState_Off);
    }
    Animator* animator13 = mAnimator;
    if (animator13) {
        AnimTrack* tracks = animator13->mTracks;
        f32 x61 = tracks->mEndFrame * mLength * 0.05f;
        if (tracks->mFrame != x61) {
            tracks->mFrame = x61;
            tracks->mIsFrameSet = true;
        }
    }
    mWindVelocity.x = 0.0f;
    mWindVelocity.y = 0.02f;
    mWindVelocity.z = 0.0f;
    transformVector(&mWindVelocity, &mRotation, &mWindVelocity);
    f32 length2 = mLength;
    CollisionShape* shape = mShape;
    s32 v30 = field<s32>(shape, 0x60);
    f32 x66 = field<f32>(shape, 0x58);
    vector3.x = 0.0f;
    vector3.y = length2 * 0.5f;
    vector3.z = 0.0f;
    transformVector(&vector3, &mRotation, &vector3);
    vector5.setAdd(mPosition, vector3);
    y = vector5.y;
    z = vector5.z;
    vector6.x = vector5.x;
    vector6.y = y;
    vector6.z = z;
    switch (shape->mType) {
    case cCollisionShapeType_Point:
        vector3f = &shape->mPosition;
        shape->mPosition.x = vector6.x;
        shape->mPosition.y = vector6.y;
        z2 = vector6.z;
        break;
    case cCollisionShapeType_Plane:
        m = bits(mRotation.m[0][1]);
        z2 = mRotation.m[2][1];
        field<s32>(shape, 0x5C) = bits(mRotation.m[1][1]);
        vector3f = (sead::Vector3f*)((u8*)shape + 0x58);
        field<s32>(shape, 0x58) = m;
        break;
    case cCollisionShapeType_Sphere:
        shape->mPosition = vector6;
        field<f32>(shape, 0x58) = x66 * 0.5f;
        goto L2EB;
    case cCollisionShapeType_Cylinder:
        shape->mPosition = vector6;
        field<f32>(shape, 0x58) = x66;
        field<f32>(shape, 0x5C) = length2;
        field<s32>(shape, 0x60) = v30;
        goto L2EB;
    case cCollisionShapeType_Box:
        shape->mPosition = vector6;
        copyMatrix((sead::Matrix33f*)((u8*)shape + 0x64), &mRotation);
        field<f32>(shape, 0x58) = x66;
        field<f32>(shape, 0x5C) = length2;
        field<s32>(shape, 0x60) = v30;
        goto L2EB;
    case cCollisionShapeType_Capsule:
        vector2.x = mRotation.m[0][1];
        vector2.y = mRotation.m[1][1];
        vector2.z = mRotation.m[2][1];
        vector.setMul(vector2, length2);
        y2 = vector.y;
        z3 = vector.z;
        vector8.x = vector.x;
        vector8.y = y2;
        vector8.z = z3;
        vector7.setAdd(vector6, vector8);
        x86 = vector7.x;
        y3 = vector7.y;
        z4 = vector7.z;
        vector9.setMul(vector2, length2);
        y4 = vector9.y;
        z5 = vector9.z;
        vector4.x = vector9.x;
        vector4.y = y4;
        vector4.z = z5;
        vector10.setSub(vector6, vector4);
        x94 = vector10.x;
        y5 = vector10.y;
        z6 = vector10.z;
        field<f32>(shape, 0x58) = x86;
        field<f32>(shape, 0x5C) = y3;
        field<f32>(shape, 0x60) = z4;
        field<f32>(shape, 0x64) = x94;
        field<f32>(shape, 0x68) = y5;
        field<f32>(shape, 0x6C) = z6;
        field<f32>(shape, 0x70) = x66 * 0.5f;
        goto L2EB;
    case 0: case 2: case 3: case 4: default:
        goto L2EB;
    }
    vector3f->z = z2;
L2EB:;
    shape->update();
    ActorModel* model2 = mModel;
    if (model2 && model2->mIsVisible) {
        ActorModel* model3 = mModel;
        f32 y6 = mStartScale.y;
        f32 z7 = mStartScale.z;
        u32 flags = model3->mFlags;
        model3->mScale.x = mStartScale.x;
        model3->mFlags = flags | 0x40000000;
        model3->mScale.y = y6;
        model3->mScale.z = z7;
        makeMatrix(&matrix, &mRotation, &mPosition);
        ActorModel* model4 = mModel;
        model4->mFlags |= 0x40000000;
        copyMatrix(&model4->mMatrix, &matrix);
        mModel->updateMatrix();
    }
    if (mModel) {
        Animator* animator14 = mAnimator;
        if (animator14) {
            animator14->update();
            mAnimator->apply(mModel, 0);
        }
        Animator* currentAnimator = mCurrentAnimator;
        if (currentAnimator) {
            currentAnimator->update();
            mCurrentAnimator->apply(mModel, 0);
        }
        mModel->updateMatrix();
        ActorModel* model5 = mModel;
        if (model5) {
            f32 alpha = mAlpha;
            if (!(alpha > 0.0f)) {
                model5->setVisible(false);
            } else {
                model5->setVisible(true);
                s32 j = 0;
                for (;;) {
                    ActorModel* model6 = mModel;
                    if (model6->mMaterialStates->mNum <= j) break;
                    u32* constantColor = model6->getConstantColor(j, 1);
                    field<s32>(b10d0, 0x0) = *constantColor;
                    field<u8>(b10d0, 0x3) = alpha >= 1.0f ? 0xFF : (u8)toUInt(alpha * 255.0f);
                    mModel->setConstantColor(j, 1, (u32*)b10d0);
                    j++;
                }
            }
        }
    }
    b64 = mId;
    bool v51 = initCollider(&mCollider, mShape, mHitAttr, &b64, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    if (v51) mCollider.mAttr.mAttackDirection = mWindVelocity;
}

void NpcFollower::startWinded(sead::Vector3f* velocity)
{
    if (mRideWindWaitTimer.mDuration <= mRideWindWaitTimer.mTime) {
        if ((u8)mStateMachine.mState != cState_RideWind) ((StateMachine<NpcFollowerStateBase>*)&mStateMachine)->change(8);
        mWindVelocity = *velocity;
    }
}

void PlayerMgr::startWinded(sead::Vector3f* velocity, bool isFallKept)
{
    mStateMgr->startWinded(velocity, isFallKept);
}
