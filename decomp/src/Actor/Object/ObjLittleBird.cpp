#include "Actor/Object/ObjLittleBird.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/LittleBirdAnim.hpp"
#include "Actor/Object/LittleBirdKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjLittleBird::updateEscape()
{
    f32 y;
    f32 x;
    s32 flyStep = mFlyStep;
    if (flyStep == 0) {
        y = mVelocity.y;
        if (y < 0.1f) {
            y += 0.01f;
            mVelocity.y = y;
        }
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
            mVelocity.y = y * 5.01f;
        } else if (mStartPosition.y + 4.0f <= mPosition.y) {
            playAnim(cLittleBirdAnim_Glide, 0.0f, 1.0f);
            mFlyStep = 1;
        }
    } else if (flyStep == 1) {
        f32 y2 = mVelocity.y;
        if (y2 > -0.1f) mVelocity.y = y2 - 0.01f;
        if (mPosition.y <= mStartPosition.y + 2.0f) {
            playAnim(cLittleBirdAnim_Fly, 0.0f, 1.0f);
            mFlyStep = 0;
        }
    }
    if (!isSphereInView(sWorldRenderer, &mPosition, 2.0f)) {
        if ((u16)mArgs[3] == 0) {
            mIsDead = true;
        } else {
            AnimTrack* tracks = mAnimator->mTracks;
            f32 endFrame = tracks->mEndFrame;
            f32 frame = tracks->mFrame;
            f32 prevFrame = tracks->mPrevFrame;
            if (!(prevFrame <= frame)) {
                if (!(endFrame <= prevFrame)) {
                    if ((!(endFrame > prevFrame) || !(endFrame <= endFrame)) && (!(endFrame >= 0.0f) || !(endFrame <= frame))) return;
                } else if (!(endFrame >= 0.0f) || !(endFrame <= frame)) {
                    return;
                }
            } else if (!(prevFrame < endFrame) || !(frame >= endFrame)) {
                return;
            }
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStateMachine.change(cState_OutScreen);
        }
    }
}

void ObjLittleBird::executeReturn()
{
    f32 y;
    f32 deltaX = mReturnStart.x - mPosition.x;
    s32 step = mStep;
    f32 deltaZ = mReturnStart.z - mPosition.z;
    f32 x3 = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ);
    if (step == 0) {
        y = mStartPosition.y;
        if (mPosition.y <= y) {
            mPosition.y = y;
            mVelocity.y = 0.0f;
        }
        if (x3 + 3.0f >= mReturnDistance) {
            playAnim(cLittleBirdAnim_Landing, 0.0f, 1.0f);
            mStep = 1;
        }
    } else if (step == 1 && mReturnDistance <= x3) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mStateMachine.change(mKind != cLittleBirdKind_Perched ? 0 : 3);
    }
}

void ObjLittleBird::postCalc(s32 result)
{
    if (!mIsDead && mKind == cLittleBirdKind_Perched && mPerchActorId == -1 && !findPerch()) {
        mModel->setVisible(false);
        mShadow->setVisible(false);
        mIsDead = true;
    }
    Actor::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) {
            Animator* materialAnimator = mMaterialAnimator;
            if (materialAnimator) {
                materialAnimator->update();
                mMaterialAnimator->apply(mModel, 1);
            }
        }
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

void ObjLittleBird::enterFly()
{
    s32 angle;
    playAnim(cLittleBirdAnim_Landing, 0.0f, 1.0f);
    if (mKind == cLittleBirdKind_FlyLeft) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        s32 sLittleBirdFlyTilt2 = sLittleBirdFlyTilt;
        angle = playerPosition->z <= mPosition.z ? (s32)(s32)0xC0000000 - sLittleBirdFlyTilt2 : sLittleBirdFlyTilt2 + (s32)(s32)0xC0000000;
    } else {
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        s32 sLittleBirdFlyTilt3 = sLittleBirdFlyTilt;
        angle = playerPosition2->z <= mPosition.z ? sLittleBirdFlyTilt3 + 0x40000000 : 0x40000000 - sLittleBirdFlyTilt3;
    }
    mAngle = angle;
    mStep = 0;
}

void ObjLittleBird::enterWait()
{
    if (mKind == cLittleBirdKind_Wait) {
        playAnim(cLittleBirdAnim_Wait, 0.0f, 1.0f);
        return;
    }
    playAnim(cLittleBirdAnim_Grooming, 0.0f, 1.0f);
}

void ObjLittleBird::executeRailMove()
{
    s32 nextStep;
    f32 x;
    f32 y;
    s32 step = mStep;
    if (step == 0) {
        if (!isFlagOn(0)) return;
        setVelocity(mAngle, 0.07f);
        mVelocity.y = -4.0f / (mRailLength * 14.285714f);
        playAnim(cLittleBirdAnim_Fly, 0.0f, 1.0f);
        mModel->setVisible(true);
        mShadow->setVisible(true);
        nextStep = 1;
    } else {
        if (step != 1) {
            if (step == 2) {
                AnimTrack* tracks = mAnimator->mTracks;
                f32 endFrame = tracks->mEndFrame;
                f32 frame = tracks->mFrame;
                f32 prevFrame = tracks->mPrevFrame;
                if (!(prevFrame <= frame)) {
                    if (!(endFrame <= prevFrame)) {
                        if ((!(endFrame > prevFrame) || !(endFrame <= endFrame)) && (!(endFrame >= 0.0f) || !(endFrame <= frame))) return;
                    } else if (!(endFrame >= 0.0f) || !(endFrame <= frame)) {
                        return;
                    }
                } else if (!(prevFrame < endFrame) || !(frame >= endFrame)) {
                    return;
                }
                playAnim(cLittleBirdAnim_Wait, 0.0f, 1.0f);
                mStep = 3;
                return;
            }
            if (step != 3) return;
            AnimTrack* tracks2 = mAnimator->mTracks;
            f32 endFrame2 = tracks2->mEndFrame;
            f32 frame2 = tracks2->mFrame;
            f32 prevFrame2 = tracks2->mPrevFrame;
            if (!(prevFrame2 <= frame2)) {
                if (!(endFrame2 <= prevFrame2)) {
                    if ((!(endFrame2 > prevFrame2) || !(endFrame2 <= endFrame2)) && (!(endFrame2 >= 0.0f) || !(endFrame2 <= frame2))) return;
                } else if (!(endFrame2 >= 0.0f) || !(endFrame2 <= frame2)) {
                    return;
                }
            } else if (!(prevFrame2 < endFrame2) || !(frame2 >= endFrame2)) {
                return;
            }
            if (sPadMgr->mRandom.getU32(0x64) >= 0x32) {
                playAnim(cLittleBirdAnim_Grooming, 0.0f, 1.0f);
                return;
            }
            playAnim(cLittleBirdAnim_Wait, 0.0f, 1.0f);
            return;
        }
        y = mRailStart.y;
        if (mPosition.y <= y) {
            mPosition.y = y;
            mVelocity.y = 0.0f;
        }
        f32 deltaX = mRailStart.x - mPosition.x;
        f32 deltaZ = mRailStart.z - mPosition.z;
        if (!(mRailLength <= __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ))) return;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        playAnim(cLittleBirdAnim_Landing, 0.0f, 1.0f);
        nextStep = 2;
    }
    mStep = nextStep;
}

void ObjLittleBird::executeOutScreen()
{
    u32 time = mOutScreenTimer.mTime;
    if (mOutScreenTimer.mDuration > time) {
        mOutScreenTimer.mTime = (s32)time + 1;
    } else {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x = mStartPosition.x - playerPosition->x;
        f32 x2 = mStartPosition.z - playerPosition->z;
        if (!isSphereInView(sWorldRenderer, &mPosition, 2.0f) && __builtin_sqrtf(x * x + x2 * x2) >= 4.0f) mStateMachine.change(cState_Return);
    }
}

void ObjLittleBird::enterEscape()
{
    playAnim(cLittleBirdAnim_Fly, 0.0f, 1.0f);
    s32 angle = mStartAngleY + (s32)(s32)0x80000000;
    mAngle = angle;
    setVelocity(angle, 0.09f);
    mFlyStep = 0;
}

void ObjLittleBird::enterReturn()
{
    f32 x;
    playAnim(cLittleBirdAnim_Fly, 0.0f, 1.0f);
    mPosition.y = mStartPosition.y + 9.0f;
    mReturnStart.x = mPosition.x;
    mReturnStart.y = mPosition.y;
    f32 z = mPosition.z;
    mReturnStart.z = z;
    f32 deltaX = mReturnStart.x - mStartPosition.x;
    f32 deltaZ = z - mStartPosition.z;
    mReturnDistance = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ);
    s32 startAngleY = mStartAngleY;
    mAngle = startAngleY;
    setVelocity(startAngleY, 0.07f);
    mVelocity.y = -9.0f / (mReturnDistance * 14.285714f);
    mModel->setVisible(true);
    mShadow->setVisible(true);
    mStep = 0;
}

void ObjLittleBird::enterRailMove()
{
    playAnim(cLittleBirdAnim_Wait, 0.0f, 1.0f);
    f32 y = mPosition.y;
    mStep = 0;
    mPosition.y = y + 4.0f;
    mModel->setVisible(false);
    mShadow->setVisible(false);
}

void ObjLittleBird::enterOutScreen()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    s32 duration = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x78;
    mOutScreenTimer.mDuration = duration;
    if (duration == 0) {
        mOutScreenTimer.mRate = 0.0f;
    } else {
        mOutScreenTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mOutScreenTimer.mTime = 0;
    playAnim(cLittleBirdAnim_Landing, 0.0f, 1.0f);
}

void ObjLittleBird::playMaterialAnim(s32 anim, f32 frame, f32 speed)
{
    AnimRequest animRequest;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = anim;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&animRequest);
    AnimTrack* tracks = mMaterialAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = speed;
}

void ObjLittleBird::playAnim(LittleBirdAnim anim, f32 frame, f32 speed)
{
    AnimRequest animRequest;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = anim;
    animRequest.mBlendFrames = 0xA;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = speed;
}

// Looks for a bridge man or a scarecrow that it can sit on.
bool ObjLittleBird::findPerch()
{
    s32 perchActorId;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    if (actors != end) {
        for (;;) {
            ActorBase* actors2 = *actors;
            if (actors2) {
                perchActorId = ((Actor*)actors2)->getActorId();
                if (perchActorId == cActorId_NpcBridgeMan || perchActorId == cActorId_ObjScarecrow) {
                    sead::Vector3f* perchPosition = &(*actors)->mStartPosition;
                    f32 deltaX = mPosition.x - perchPosition->x;
                    f32 deltaZ = mPosition.z - perchPosition->z;
                    if (__builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ) <= 2.0f) break;
                }
            }
            actors = &actors[1];
            if (actors == end) return false;
        }
        s32 actorId = ((Actor*)*actors)->getActorId();
        if (actorId == cActorId_NpcBridgeMan) {
            ActorBase* actors3 = *actors;
            NpcBase* npcBase = sead::DynamicCast<NpcBase>(actors3);
            if (npcBase) mAngle = npcBase->mAngle + npcBase->mHeadYaw + npcBase->mSpineYaw;
        }
        mPerchActorId = perchActorId;
        mPerchOffsetZ = mStartPosition.z - (*actors)->mStartPosition.z;
        return true;
    }
    return false;
}

void ObjLittleBird::executeOnNpcBridgeMan()
{
    f32 offsetRate = (1.0f - sEnemyMgr->mCameraTilt) * 4.0f;
    if (offsetRate > 1.0f) offsetRate = 1.0f;
    mPosition.z = mStartPosition.z - mPerchOffsetZ * offsetRate;
    if (mPerchActorId != cActorId_NpcBridgeMan) {
        if (mFlagNums[0] == 0 || !isFlagOn(0)) return;
        mModel->mTiltBackRate = 0.5f;
    } else if (getPlayerDistanceSq() >= 9.0f) {
        return;
    }
    mStateMachine.change(cState_Escape);
}

bool ObjLittleBird::isInRange()
{
    bool v = Actor::isInRange();
    if (!v) {
        s8 state = mStateMachine.mState;
        if (state == 1) {
            if (mStep != 1) return v;
        } else if (state != 2) {
            return v;
        }
        v = true;
    }
    return v;
}

void ObjLittleBird::enterOnNpcBridgeMan()
{
    playAnim(cLittleBirdAnim_Wait, 0.0f, 1.0f);
}

void ObjLittleBird::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mPosition.setAdd(mPosition, mVelocity);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* materialAnimator = mMaterialAnimator;
    if (!materialAnimator) return;
    materialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
}

void ObjLittleBird::executeFly()
{
    s32 step = mStep;
    if (step == 0) {
        if (isSphereInView(sWorldRenderer, &mPosition, 0.0f)) {
            playAnim(cLittleBirdAnim_Fly, 0.0f, 1.0f);
            setVelocity(mAngle, 0.07f);
            mStep = 1;
            mFlyStep = 0;
        }
    } else if (step == 1) {
        updateEscape();
    }
}

void ObjLittleBird::executeWait()
{
    if (mFlagNums[0] == 0) {
        if (getPlayerDistanceSq() >= 9.0f) return;
    } else {
        if (!isFlagOn(0)) return;
        mModel->mTiltBackRate = 0.5f;
    }
    mStateMachine.change(cState_Escape);
}

ObjLittleBird::ObjLittleBird(ActorParam* param)
    : Actor(param), mShadow(createShadow(0))
{
    f32 x;
    f32 y;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mKind = cLittleBirdKind_Wait;
    mStep = 0;
    mFlyStep = 0;
    mScale.x = 2.0f;
    mScale.y = 2.0f;
    mScale.z = 2.0f;
    mOutScreenTimer.mTime = 0;
    mOutScreenTimer.mDuration = 0;
    mOutScreenTimer.mRate = 1.0f;
    mRailStart = *&sead::Vector3f::zero;
    mRailLength = 0.0f;
    mPerchActorId = -1;
    mPerchOffsetZ = 0.0f;
    f32 x5 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    void* rail = NULL;
    mReturnStart.z = sead::Vector3f::zero.z;
    mReturnStart.x = x5;
    mReturnStart.y = y;
    mReturnDistance = 0.0f;
    if (param->mRailCount != 0) {
        s32 rails = param->mRails[0];
        if (rails >= 0 && param->mRails[1] >= 0) {
            MapMgr* sMapMgr2 = sMapMgr;
            if ((sMapMgr2->hasRails() ^ 1) == 0) {
                sead::PtrArrayImpl* rails2 = sMapMgr2->getRails();
                if ((u32)rails2->mPtrNum > (u32)rails) {
                    rail = rails2->mPtrs[rails];
                    if (rail) {
                        s32 points = field<s32>(rail, 0x28);
                        if (points != 0 && field<s32>(rail, 0x20) != 0) {
                            s32 firstPoint = field<s32>(points, 0x0);
                            if (firstPoint != 0) {
                                mRailStart.x = field<f32>(firstPoint, 0x18);
                                mRailStart.y = field<f32>(firstPoint, 0x1C);
                                mRailStart.z = field<f32>(firstPoint, 0x20);
                                s32 v4 = field<s32>(rail, 0x28);
                                if (v4 != 0) {
                                    s32 pointNum = field<s32>(rail, 0x20);
                                    if ((u32)pointNum > (u32)(pointNum - 1)) {
                                        s32 lastPoint = field<s32>(v4, pointNum * 4 - 0x4);
                                        if (lastPoint != 0) {
                                            f32 x6 = field<f32>(firstPoint, 0x20);
                                            copy<2>(&mPosition, (void*)(firstPoint + 0x18));
                                            mPosition.z = x6;
                                            f32 deltaX = mPosition.x - field<f32>(lastPoint, 0x18);
                                            f32 deltaZ = x6 - field<f32>(lastPoint, 0x20);
                                            mRailLength = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ);
                                            mAngle = getAngleTo(&mPosition, (sead::Vector3f*)(lastPoint + 0x18), 0);
                                            goto L7E;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        mIsDead = true;
        return;
    }
L7E:;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(6, true);
    ModelResource* modelResources = mProfile->mModelResources[0];
    for (s32 i = 0; i < 6; i++) {
        mAnimator->loadResource_00169688(i, sObjLittleBirdAnimNames[i], modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    Animator* p = new Animator(1, sEmptyString, 1);
    mMaterialAnimator = p;
    (p)->loadResource(0, sObjLittleBirdMaterialAnimNames[0], mProfile->mModelResources[0]);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    f32 materialFrame = (f32)mArgs[1];
    if (materialFrame < 0.0f || materialFrame > 2.0f) materialFrame = 0.0f;
    playMaterialAnim(0, materialFrame, 0.0f);
    s32 kindArg = (u8)(u16)mArgs[2];
    mKind = (LittleBirdKind)kindArg;
    if ((u32)kindArg >= 5) mKind = cLittleBirdKind_Wait;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjLittleBird::enterWait, &ObjLittleBird::executeWait, NULL);
    mStateMachine.registerState(cState_Fly, "cState_Fly", &ObjLittleBird::enterFly, &ObjLittleBird::executeFly, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &ObjLittleBird::enterEscape, &ObjLittleBird::executeEscape, NULL);
    mStateMachine.registerState(cState_OnNpcBridgeMan, "cState_OnNpcBridgeMan", &ObjLittleBird::enterOnNpcBridgeMan, &ObjLittleBird::executeOnNpcBridgeMan, NULL);
    mStateMachine.registerState(cState_OutScreen, "cState_OutScreen", &ObjLittleBird::enterOutScreen, &ObjLittleBird::executeOutScreen, NULL);
    mStateMachine.registerState(cState_RailMove, "cState_RailMove", &ObjLittleBird::enterRailMove, &ObjLittleBird::executeRailMove, NULL);
    mStateMachine.registerState(cState_Return, "cState_Return", &ObjLittleBird::enterReturn, &ObjLittleBird::executeReturn, NULL);
    if (!rail) {
        LittleBirdKind kind = mKind;
        if (kind == cLittleBirdKind_Wait || kind == cLittleBirdKind_Grooming) {
            mStateMachine.change(cState_Wait);
        } else if (kind == cLittleBirdKind_FlyLeft || kind == cLittleBirdKind_FlyRight) {
            mStateMachine.change(cState_Fly);
        } else {
            mStateMachine.change(cState_OnNpcBridgeMan);
        }
    } else {
        mStateMachine.change(cState_RailMove);
    }
    Animator* animator7 = mAnimator;
    if (animator7) {
        animator7->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* materialAnimator = mMaterialAnimator;
    if (materialAnimator) {
        materialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
    }
    mFlags |= 2;
    if (mFlagNums[0] != 0) mModel->mTiltBackRate = 1.0f;
}

ObjLittleBird::~ObjLittleBird()
{

}

f32 Actor::getPlayerDistanceSq()
{
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x = playerPosition->x - mPosition.x;
    f32 x2 = playerPosition->z - mPosition.z;
    return x * x + x2 * x2;
}
