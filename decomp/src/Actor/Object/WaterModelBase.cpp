#include "Actor/Object/WaterModelBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void WaterModelBase::executeClose()
{
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) mStateMachine.change(cState_WaitToOpen);
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel6) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel7) return;
        }
    }
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (currentRoom == mRoom) playSENum("SE_Water_FALL", &mPosition, 0, NULL);
}

void WaterModelBase::executeToOpen()
{
    s32 effect[2];
    xlink::UserInstanceELink* effects;
    const char* p2;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel2) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel3) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_MojWaterModel4) {
                    s32 actorId5 = getActorId();
                    if (actorId5 != cActorId_MojWaterModel8) goto L88;
                    f32* p = &mSwitchAnimator->mTracks->mFrame;
                    if (!AnimTrack::isFramePassed(35.0f, *p, p[1], p[3]) || mSplashEffect.mEvent) goto L88;
                    effects = mEventPlayer.mEffects;
                    p2 = "Splash";
                    if (!effects) goto L87;
                } else {
                    f32* p3 = &mSwitchAnimator->mTracks->mFrame;
                    if (!AnimTrack::isFramePassed(35.0f, *p3, p3[1], p3[3]) || mSplashEffect.mEvent) goto L88;
                    effects = mEventPlayer.mEffects;
                    p2 = "Splash";
                    if (!effects) goto L87;
                }
            } else {
                f32* p4 = &mSwitchAnimator->mTracks->mFrame;
                if (!AnimTrack::isFramePassed(190.0f, *p4, p4[1], p4[3]) || mSplashEffect.mEvent) goto L88;
                effects = mEventPlayer.mEffects;
                p2 = "Splash2";
                if (!effects) goto L87;
            }
        } else {
            f32* p5 = &mSwitchAnimator->mTracks->mFrame;
            if (!AnimTrack::isFramePassed(180.0f, *p5, p5[1], p5[3]) || mSplashEffect.mEvent) goto L88;
            effects = mEventPlayer.mEffects;
            p2 = "Splash2";
            if (!effects) goto L87;
        }
    } else {
        f32* p6 = &mSwitchAnimator->mTracks->mFrame;
        if (!AnimTrack::isFramePassed(210.0f, *p6, p6[1], p6[3]) || mSplashEffect.mEvent) goto L88;
        effects = mEventPlayer.mEffects;
        p2 = "Splash2";
        if (!effects) goto L87;
    }
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, p2);
    mSplashEffect = (*(xlink::HandleELink*)effect);
    goto L88;
L87:;
    mSplashEffect.mId = 0;
L88:;
    s32 actorId6 = getActorId();
    if (actorId6 == cActorId_MojWaterModel1) {
        f32* p7 = &mSwitchAnimator->mTracks->mFrame;
        if (AnimTrack::isFramePassed(120.0f, *p7, p7[1], p7[3])) {
            s32 v3 = mModel->findMesh("WaterFall2");
            mModel->setMeshVisible(true, v3);
        }
        Animator* fordAnimator = mFordAnimator;
        f32 frame = fordAnimator->mTracks->mFrame;
        if (frame >= 60.0f) {
            if (frame >= 90.0f) {
                fordAnimator->mTracks->mSpeed = 0.5f;
                playSE2(sead::SafeString("SE_Water_FALL_START_AFTER_STOP"), NULL);
            } else {
                fordAnimator->mTracks->mSpeed = 2.0f - frame * 0.016666668f;
            }
        } else {
            fordAnimator->mTracks->mSpeed = 1.0f;
        }
    }
    AnimTrack* tracks = mSwitchAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto LFF;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto LFF;
        }
        mStateMachine.change(cState_Open);
    }
LFF:;
    s32 actorId7 = getActorId();
    if (actorId7 != cActorId_MojWaterModel1) {
        s32 actorId8 = getActorId();
        if (actorId8 != cActorId_MojWaterModel6) {
            s32 actorId9 = getActorId();
            if (actorId9 != cActorId_MojWaterModel7) {
                playSE2(sead::SafeString("SE_Water_FALL_START"), NULL);
                if (mSplashEffect.mEvent) {
                    s32 currentRoom = sMapMgr->getCurrentRoom();
                    if (currentRoom == mRoom) playSENum("SE_Water_FALL", &mSplashPosition, 1, NULL);
                }
            }
        }
    }
}

void WaterModelBase::executeToClose()
{
    AnimTrack* tracks = mSwitchAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        xlink::EventELink* event = mSplashEffect.mEvent;
        if (event && event->mId == mSplashEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mStateMachine.change(cState_Close);
    }
}

void WaterModelBase::enterOpen()
{
    Animator* switchAnimator = mSwitchAnimator;
    if (switchAnimator) {
        AnimTrack* tracks = switchAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mSwitchAnimator->mTracks->mSpeed = 0.0f;
    }
    s32 actorId = getActorId();
    if (actorId == cActorId_MojWaterModel1) {
        s32 v = mModel->findMesh("WaterFall2");
        mModel->setMeshVisible(true, v);
    }
    CollisionBody* closedBody = mClosedBody;
    if (closedBody) closedBody->mIsEnabled = false;
    CollisionBody* openBody = mOpenBody;
    if (openBody) openBody->mIsEnabled = true;
    Animator* fordAnimator = mFordAnimator;
    if (fordAnimator) fordAnimator->mTracks->mSpeed = 0.5f;
}

void WaterModelBase::enterClose()
{
    Animator* switchAnimator = mSwitchAnimator;
    if (switchAnimator) {
        AnimTrack* tracks = switchAnimator->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        mSwitchAnimator->mTracks->mSpeed = 0.0f;
    }
    s32 actorId = getActorId();
    if (actorId == cActorId_MojWaterModel1 && mModel) {
        s32 v = mModel->findMesh("WaterFall2");
        mModel->setMeshVisible(false, v);
    }
    CollisionBody* closedBody = mClosedBody;
    if (closedBody) closedBody->mIsEnabled = true;
    CollisionBody* openBody = mOpenBody;
    if (openBody) openBody->mIsEnabled = false;
    Animator* fordAnimator = mFordAnimator;
    if (fordAnimator) fordAnimator->mTracks->mSpeed = 1.0f;
}

void WaterModelBase::enterToOpen()
{
    Animator* switchAnimator = mSwitchAnimator;
    if (switchAnimator) switchAnimator->mTracks->mSpeed = 1.0f;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel6) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel7) return;
        }
        playSE(sead::SafeString("SE_Water_FALL_STOP"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Water_FALL_STOP_BEFORE_START"), NULL);
}

void WaterModelBase::executeWaitToOpen()
{
    u32 time2;
    u32 time = mWaitTimer.mTime;
    u32 duration = mWaitTimer.mDuration;
    if (time < duration) {
        time2 = (s32)time + 1;
        mWaitTimer.mTime = time2;
    } else {
        time2 = mWaitTimer.mTime;
    }
    if (time2 >= duration) mStateMachine.change(cState_ToOpen);
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel6) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel7) return;
        }
    }
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (currentRoom == mRoom) playSENum("SE_Water_FALL", &mPosition, 0, NULL);
}

void WaterModelBase::enterToClose()
{
    Animator* switchAnimator = mSwitchAnimator;
    if (switchAnimator) switchAnimator->mTracks->mSpeed = -1.0f;
}

void WaterModelBase::executeWaitToClose()
{
    u32 duration = mWaitTimer.mDuration;
    u32 time = mWaitTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mWaitTimer.mTime = time;
    }
    if (time < duration) return;
    mStateMachine.change(cState_ToClose);
}

// The splash goes to where the water hits something below.
void WaterModelBase::updateSplash()
{
    s32 ba4[3];
    s32 b98[11];
    s32 b68[3];
    s32 b5c[3];
    s32 b50[4];
    sead::Matrix34f matrix;
    f32 x;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel2) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel3) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_MojWaterModel4) {
                    s32 actorId5 = getActorId();
                    if (actorId5 != cActorId_MojWaterModel8) return;
                    mSplashPosition = sMojWaterModel8SplashOffset;
                } else {
                    mSplashPosition = sMojWaterModel4SplashOffset;
                }
            } else {
                mSplashPosition = sMojWaterModel3SplashOffset;
            }
        } else {
            mSplashPosition = sMojWaterModel2SplashOffset;
        }
    } else {
        mSplashPosition = sMojWaterModel1SplashOffset;
    }
    rotateY(&mSplashPosition, mAngle);
    mSplashPosition.setAdd(mSplashPosition, mPosition);
    s32 y = bits(mSplashPosition.y);
    s32 z = bits(mSplashPosition.z);
    field<s32>(b5c, 0x0) = bits(mSplashPosition.x);
    field<s32>(b5c, 0x4) = y;
    field<s32>(b5c, 0x8) = z;
    field<f32>(b5c, 0x4) = flt(y) - 1.0f;
    s32 y2 = bits(mSplashPosition.y);
    s32 z2 = bits(mSplashPosition.z);
    field<s32>(b68, 0x0) = bits(mSplashPosition.x);
    field<s32>(b68, 0x4) = y2;
    field<s32>(b68, 0x8) = z2;
    field<f32>(b68, 0x4) = flt(y2) - 30.0f;
    s32 x9 = bits(sead::Vector3f::zero.x);
    s32 y3 = bits(sead::Vector3f::zero.y);
    field<s32>(ba4, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(ba4, 0x0) = x9;
    field<s32>(ba4, 0x4) = y3;
    field<s32>(b98, 0x4) = 0;
    field<s32>(b98, 0x8) = 0;
    field<s32>(b98, 0xC) = 0;
    field<s16>(b98, 0x10) = -1;
    field<s32>(b98, 0x18) = 0;
    field<f32>(b98, 0x24) = 0.0f;
    field<u8>(b98, 0x28) = 0;
    field<s32>(b98, 0x20) = (s32)b5c;
    field<s32>(b98, 0x1C) = (s32)b68;
    field<u8>(b98, 0x29) = 1;
    field<s32>(b98, 0x14) = 0x82;
    field<s32>(b98, 0x0) = (s32)ba4;
    if (sCollisionMgr->checkLine((SweepQuery*)b98, 0xFF)) mSplashPosition.y = field<f32>(b68, 0x4) + field<f32>(ba4, 0x4) + 0.01f;
    f32 angle = flt(mAngle);
    b50[0] = 0;
    (f32&)b50[1] = angle;
    b50[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)b50, &mSplashPosition);
    xlink::EventELink* event = mSplashEffect.mEvent;
    if (event && event->mId == mSplashEffect.mId) event->setMatrix(&matrix);
}

void WaterModelBase::enterWaitToOpen()
{
    s16 args = mArgs[2];
    mWaitTimer.mDuration = args;
    if (args == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mWaitTimer.mTime = 0;
}

void WaterModelBase::enterWaitToClose()
{
    s16 args = mArgs[2];
    mWaitTimer.mDuration = args;
    if (args == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mWaitTimer.mTime = 0;
}

void WaterModelBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    Animator* flowAnimator = mFlowAnimator;
    if (flowAnimator) {
        flowAnimator->update();
        mFlowAnimator->apply(mModel, 0);
    }
    Animator* fordAnimator = mFordAnimator;
    if (fordAnimator) {
        fordAnimator->update();
        mFordAnimator->apply(mModel, 0);
    }
    Animator* switchAnimator = mSwitchAnimator;
    if (switchAnimator) {
        switchAnimator->update();
        mSwitchAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    if (!mSplashEffect.mEvent) return;
    updateSplash();
}

void WaterModelBase::executeOpen()
{
    s32 effect[2];
    xlink::UserInstanceELink* effects;
    const char* p;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWaterModel1) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojWaterModel2) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MojWaterModel3) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_MojWaterModel4) {
                    s32 actorId5 = getActorId();
                    if (actorId5 != cActorId_MojWaterModel8) goto L38;
                }
                if (mSplashEffect.mEvent) goto L38;
                effects = mEventPlayer.mEffects;
                p = "Splash";
                if (!effects) goto L37;
                goto L32;
            }
        }
    }
    if (mSplashEffect.mEvent) goto L38;
    effects = mEventPlayer.mEffects;
    p = "Splash2";
    if (!effects) goto L37;
L32:;
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, p);
    mSplashEffect = (*(xlink::HandleELink*)effect);
    goto L38;
L37:;
    mSplashEffect.mId = 0;
L38:;
    if (mFlagNums[0] != 0 && (mIsFlagInverted || !isFlagOn(0)) && (mIsFlagInverted != 1 || isFlagOn(0)) && mSwitchAnimator) mStateMachine.change(cState_WaitToClose);
    s32 actorId6 = getActorId();
    if (actorId6 != cActorId_MojWaterModel6) {
        s32 actorId7 = getActorId();
        if (actorId7 != cActorId_MojWaterModel7) {
            s32 currentRoom = sMapMgr->getCurrentRoom();
            if (currentRoom == mRoom) {
                playSENum("SE_Water_FALL", &mPosition, 0, NULL);
                if (mSplashEffect.mEvent) playSENum("SE_Water_FALL", &mSplashPosition, 1, NULL);
            }
        }
    }
}

// As AnimRequest's constructor does it for the first animation, with ten frames of blending.
static void playFirst(Animator* animator)
{
    AnimRequest request;
    request.mTrackNumMax = 3;
    request.mTracks = request.mTrackBuffer;
    request.mBlendFrames = 10;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    AnimRequestTrack& track = request.mTracks[0];
    track.mAnim = 0;
    track.mStartFrame = 0.0f;
    track.mSpeed = 1.0f;
    track.mEndFrame = -1.0f;
    track.mWeight = 1.0f;
    track.mLoops = -1;
    animator->play(&request);
}

static void setFrame(Animator* animator, f32 frame)
{
    AnimTrack* track = animator->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
}

static void placeBody(CollisionBody* body, ActorParam* param, sead::Vector3f* position, s32 ownerId, s32 room)
{
    sead::Matrix33f rotation;
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    body->mModel->setRotation(&rotation);
    body->mModel->setPosition(position);
    body->mModel->setScale(&param->mScale);
    body->setOwner(&ownerId);
    body->mRoom = room;
    body->update();
    sCollisionMgr->addStaticBody(body, 2);
}

WaterModelBase::WaterModelBase(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mFlowAnimator(NULL),
      mFordAnimator(NULL),
      mSwitchAnimator(NULL),
      mClosedBody(NULL),
      mOpenBody(NULL),
      mFixedBody(NULL),
      mSplashPosition(param->mPosition),
      mWaitTimer(0xFFFF)
{
    mIsFlagInverted = param->mArgs[1] != 0;
    mFlags |= 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;

    mModel = createModel(1, 0, 0, true, 0, 0);
    mModel->setPriority(0x24);
    mFlowAnimator = new Animator(1, sEmptyString, 1);
    mFlowAnimator->loadResource(0, "WaterFlow", mProfile->mModelResources[0]);
    mFlowAnimator->createBuffers(-1, -1, NULL);
    playFirst(mFlowAnimator);
    if (getActorId() == cActorId_MojWaterModel1) {
        mFordAnimator = new Animator(1, sEmptyString, 1);
        mFordAnimator->loadResource(0, "dgn_WaterFordB1Nd", mProfile->mModelResources[0]);
        mFordAnimator->createBuffers(-1, -1, NULL);
        playFirst(mFordAnimator);
    }
    mSwitchAnimator = new Animator(1, sEmptyString, 1);
    mSwitchAnimator->loadResource(0, "switch", mProfile->mModelResources[0]);
    mSwitchAnimator->createBuffers(-1, -1, NULL);
    playFirst(mSwitchAnimator);
    mEventPlayer.mAnimator = mSwitchAnimator;
    mEventPlayer.unk34 = 1;

    if (getActorId() == cActorId_MojWaterModel1) {
        mClosedBody = new CollisionBody();
        mOpenBody = new CollisionBody();
        mFixedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_1.kcl"));
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_2.kcl"));
        mFixedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_3.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel2) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Ne.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel3) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nf.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel4) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowF1Sa.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel5) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Sa.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel6) {
        mClosedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Ea.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel7) {
        mClosedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Eb.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel8) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowF1Sb.kcl"));
    }
    if (mClosedBody != NULL) placeBody(mClosedBody, param, &mPosition, mId, mRoom);
    if (mOpenBody != NULL) placeBody(mOpenBody, param, &mPosition, mId, mRoom);
    if (mFixedBody != NULL) placeBody(mFixedBody, param, &mPosition, mId, mRoom);

    mStateMachine.initialize(this, 6);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.registerState(cState_Close, "cState_Close", &WaterModelBase::enterClose, &WaterModelBase::executeClose, NULL);
    mStateMachine.registerState(cState_WaitToOpen, "cState_WaitToOpen", &WaterModelBase::enterWaitToOpen, &WaterModelBase::executeWaitToOpen, NULL);
    mStateMachine.registerState(cState_ToOpen, "cState_ToOpen", &WaterModelBase::enterToOpen, &WaterModelBase::executeToOpen, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &WaterModelBase::enterOpen, &WaterModelBase::executeOpen, NULL);
    mStateMachine.registerState(cState_WaitToClose, "cState_WaitToClose", &WaterModelBase::enterWaitToClose, &WaterModelBase::executeWaitToClose, NULL);
    mStateMachine.registerState(cState_ToClose, "cState_ToClose", &WaterModelBase::enterToClose, &WaterModelBase::executeToClose, NULL);
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted && !isFlagOn(0)) || mSwitchAnimator == NULL) {
        mStateMachine.change(cState_Open);
        if (mSwitchAnimator != NULL) setFrame(mSwitchAnimator, mSwitchAnimator->mTracks->mEndFrame);
    } else {
        mStateMachine.change(cState_Close);
        if (mSwitchAnimator != NULL) setFrame(mSwitchAnimator, 0.0f);
    }

    if (mFlowAnimator != NULL) {
        mFlowAnimator->update();
        mFlowAnimator->apply(mModel, 0);
    }
    if (mFordAnimator != NULL) {
        mFordAnimator->update();
        mFordAnimator->apply(mModel, 0);
    }
    if (mSwitchAnimator != NULL) {
        mSwitchAnimator->update();
        mSwitchAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}
