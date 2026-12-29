#include "Actor/TagCameraFocus.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Actor/TagLightFocus.hpp"
#include "Camera/CameraFocusEvent.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

void TagLightFocus::setPlace(sead::Vector3f* position, s32 angle)
{
    sead::Matrix34f matrix;
    sead::Vector3f offset;
    sead::Quatf rotation;
    makeQuat(&rotation, &sead::Vector3f::ey, angle);
    makeRotation(&matrix, &rotation);
    offset = *&sTagLightFocusOffset;
    transformPoint(&offset, &matrix, &offset);
    mLightPosition.setAdd(*position, offset);
}

void TagCameraFocus::onEventCalc(Event* event)
{
    sead::Vector3f focusPosition;
    sead::Vector3f targetPosition;
    s32 angleY;
    if (mIsRequested) {
        Actor* actor = sActorMgr->mTable.findById(mTargetId);
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        bool hasTarget = mHasTarget;
        if (actor2) {
            if (hasTarget) mEvent->mActiveActorId = mTargetId;
            s16 args = mArgs[0];
            MainCamera* camera = sCameraMgr->mCamera;
            targetPosition.setAdd(actor2->mPosition, mTargetOffset);
            focusPosition = targetPosition;
            if (args == 0) {
                camera->getParam(&mCameraParam);
                focusPosition = camera->mAt;
            } else {
                CameraParam* cameraParam = &sCameraParams[(u8)args];
                mCameraParam.mFovy = cameraParam->mFovy;
                mCameraParam.mAngleX = cameraParam->mAngleX;
                mCameraParam.mAngleY = cameraParam->mAngleY;
                mCameraParam.mDistance = cameraParam->mDistance;
                mCameraParam.mStereoParam = cameraParam->mStereoParam;
                mCameraParam.mAtOffset = cameraParam->mAtOffset;
                mCameraParam.mStartFrames = cameraParam->mStartFrames;
                mCameraParam.mEndFrames = cameraParam->mEndFrames;
                focusPosition.y += mCameraParam.mAtOffset.y;
            }
            if (!sCameraMgr->hasDistance()) {
                angleY = camera->mAngleY;
            } else {
                if (!sCameraMgr->mIsNextFocusWaiting) mCameraParam.mStartFrames = 0;
                ActorMgr* sActorMgr2 = sActorMgr;
                u8 flagKinds = mFlagKinds[0];
                s32 startFlagNum = (u8)mFlagNums[0];
                ActorBase** focusTag = sActorMgr2->findNextActor(cActorId_TagCameraFocus, sActorMgr2->mTable.mActors);
                s32 isAfterThis = 0;
                ActorBase** end = sActorMgr->mTable.mEnd;
                if (focusTag != end) {
                    for (;;) {
                        ActorBase* focusTagActor = *focusTag;
                        if (focusTagActor->mFlagKinds[0] == flagKinds && focusTagActor->mFlagNums[0] == startFlagNum) {
                            if (focusTagActor == this) {
                                isAfterThis = 1;
                            } else {
                                if (isAfterThis != 0) break;
                                s32 actorId = getActorId();
                                if (actorId != cActorId_TagCameraFocus) break;
                            }
                        }
                        ActorBase** nextFocusTag = sActorMgr->findNextActor(cActorId_TagCameraFocus, &focusTag[1]);
                        focusTag = nextFocusTag;
                        if (nextFocusTag == end) goto LA7;
                    }
                    mCameraParam.mEndFrames = 1;
                    sCameraMgr->mIsNextFocusWaiting = true;
                    goto LA9;
                }
            LA7:;
                mCameraParam.mEndFrames = 0;
            LA9:;
                angleY = 0;
            }
            mCameraParam.mAngleY = angleY;
            CameraFocusEvent* event2 = mEvent;
            if (event2->requestWithCamera(&focusPosition, &mCameraParam, false)) mIsEventStarting = true;
            u16 startFrames = mCameraParam.mStartFrames;
            mOpenDelay = startFrames;
            if (startFrames < 5) mOpenDelay = 5;
            s32 args2 = (u16)mArgs[3];
            s16 args3 = mArgs[1];
            s32 lightFocusId = mLightFocusId;
            if (args2 != 0) args2 = 2;
            mFramesLeft = args2 + args3;
            if (lightFocusId != 0) {
                Actor* actor3 = sActorMgr->mTable.findById(lightFocusId);
                TagLightFocus* tagLightFocus = sead::DynamicCast<TagLightFocus>(actor3);
                if (tagLightFocus) {
                    tagLightFocus->setPlace(&actor2->mPosition, actor2->mAngle);
                    tagLightFocus->mIsOn = true;
                }
            }
            mIsRequested = false;
            return;
        }
        if (hasTarget) {
            mIsRequested = false;
            mIsDead = true;
        }
    }
}

bool TagCameraFocus::isInRange()
{
    return true;
}

void TagCameraFocus::initialize()
{
    if (mIsInitialized) return;
    mTargetPlacementId = mLinks[0];
    mIsInitialized = true;
    mWasStartFlagOn = 1;
    mWasEndFlagOn = 0;
    s32 startAngleX = mStartAngleX;
    f32 offsetX = (f32)(u32)startAngleX * 8.381903e-8f;
    if (startAngleX < 0) offsetX -= 360.0f;
    mTargetOffset.x = offsetX;
    s32 startAngleY = mStartAngleY;
    f32 x2 = (f32)(u32)startAngleY * 8.381903e-8f;
    if (startAngleY < 0) x2 -= 360.0f;
    mTargetOffset.y = x2;
    s32 startAngleZ = mStartAngleZ;
    f32 offsetZ = (f32)(u32)startAngleZ * 8.381903e-8f;
    if (startAngleZ < 0) offsetZ -= 360.0f;
    mTargetOffset.z = offsetZ;
}

void TagCameraFocus::calc()
{
    sead::Vector3f targetPosition;
    f32 x;
    sead::ListNode* next2;
    Actor* actor5;
    initialize();
    if (mIsEventStarting) {
        CameraFocusEvent* event = mEvent;
        Event* current = sEventMgr->mCurrent;
        if (current && current == event) {
            s32 v3 = toInt(mFloatArg) & 4;
            if ((s32)((u32)v3 >> 2) != 0) event->stopPlayer();
            s32 fadesFog = toInt(mFloatArg) & 8;
            if ((s32)((u32)fadesFog >> 3) != 0) sFogMgr->fadeOut();
            mIsEventStarting = false;
        }
    }
    if (!mHasTarget) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mTargetPlacementId, 0);
        if (!actorBase) return;
        mTargetId = actorBase->mId;
        mHasTarget = true;
    }
    s8 wasStartFlagOn = mWasStartFlagOn;
    mWasStartFlagOn = isFlagOn(0);
    s8 wasEndFlagOn = mWasEndFlagOn;
    s32 hasEndFlag = mFlagNums[1] != 0 ? 1 : 0;
    bool isEndFlagOn = isFlagOn(1);
    mWasEndFlagOn = isEndFlagOn;
    s32 v12 = bits(mStartScale.x);
    s32 v13 = 0x3F800000;
    if (v12 != v13) {
        v12 = mIsDone;
        v13 = 0;
    }
    bool isStartFlagTurnedOn = mIsStartFlagTurnedOn;
    if (v12 == v13) {
        if (isStartFlagTurnedOn || mIsEndFlagTurnedOff) goto L62;
    } else {
        if (isStartFlagTurnedOn) {
            mIsStartFlagTurnedOn = false;
            mIsDone = false;
        }
        if (mIsEndFlagTurnedOff) {
            mIsEndFlagTurnedOff = false;
            mIsDone = false;
        }
    }
    if (wasStartFlagOn == 0 && (u8)mWasStartFlagOn != 0) mIsStartFlagTurnedOn = true;
    if (hasEndFlag != 0 && wasEndFlagOn != 0 && !isEndFlagOn) mIsEndFlagTurnedOff = true;
    if (!mIsStartFlagTurnedOn && !mIsEndFlagTurnedOff) return;
L62:;
    mIsDone = false;
    s32 framesLeft = mFramesLeft;
    if (framesLeft == 0) {
        if ((wasStartFlagOn & ~wasEndFlagOn) == 0) {
            s32 endsWhenRidden = toInt(mFloatArg) & 2;
            if ((s32)((u32)endsWhenRidden >> 1) != 0) {
                Actor* actor = sActorMgr->mTable.findById(mTargetId);
                Actor* actor2 = sead::DynamicCast<Actor>(actor);
                if (actor2) {
                    s32 actorId = actor2->getActorId();
                    if (actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove) {
                        s32 groundActorId = sPlayerMgr->getGroundActorId();
                        if (groundActorId == mTargetId) {
                            mIsDead = true;
                            return;
                        }
                    }
                }
            }
            s32 args = (u16)mArgs[2];
            CameraFocusEvent* event2 = mEvent;
            mIsRequested = true;
            event2->mIsTargetMoving = args != 0 ? 1 : 0;
            CameraFocusEvent* event3 = mEvent;
            sead::ListNode* next = event3->mActiveActors.mStartEnd.mNext;
            if ((s32)next != (s32)&event3->mActiveActors) {
                do {
                    next2 = next->mNext;
                    next->erase();
                    event3->mActiveActors.mCount--;
                    field<s32>(next, -0x4) = (s32)event3->mFreeNode;
                    event3->mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
                    next = next2;
                } while ((s32)next2 != (s32)&event3->mActiveActors);
            }
            u8 linkCount = mLinkCount;
            for (s32 i = 1; i < linkCount; i++) {
                s16 links = mLinks[i * 3];
                if (links > 0) {
                    ActorBase* actorBase2 = sActorMgr->mTable.findByPlacementId(links, 0);
                    if (actorBase2) {
                        mEvent->addActiveActor(actorBase2->mId);
                        s32 actorId2 = ((Actor*)actorBase2)->getActorId();
                        if (actorId2 == cActorId_TagLightFocus) mLightFocusId = actorBase2->mId;
                    }
                }
            }
        }
    } else if (framesLeft >= 0) {
        if (framesLeft == 2) {
            s16 args2 = mArgs[3];
            if (args2 != 0) {
                if (args2 == 1) {
                    sSoundMgr->playRiddleSound(0);
                } else if (args2 == 2) {
                    sSoundMgr->playRiddleSound(1);
                }
            }
        }
        if ((u16)mArgs[2] != 0) {
            Actor* actor3 = sActorMgr->mTable.findById(mTargetId);
            Actor* actor4 = sead::DynamicCast<Actor>(actor3);
            if (actor4) {
                targetPosition.setAdd(actor4->mPosition, mTargetOffset);
                f32 z = targetPosition.z;
                CameraFocusEvent* event4 = mEvent;
                f32 targetY = targetPosition.y + mCameraParam.mAtOffset.y;
                event4->mTarget.x = targetPosition.x;
                event4->mTarget.y = targetY;
                event4->mTarget.z = z;
            }
        }
        s32 nextFramesLeft = mFramesLeft - 1;
        mFramesLeft = nextFramesLeft;
        if (nextFramesLeft == 0) {
            if ((u16)mArgs[3] == 0) {
                bool isEnded = mEvent->requestEnd(mCameraParam.mEndFrames);
                if (isEnded) {
                    s32 v24 = toInt(mFloatArg) & 4;
                    if ((s32)((u32)v24 >> 2) != 0) mEvent->releasePlayer();
                    s32 fadesFog2 = toInt(mFloatArg) & 8;
                    if ((s32)((u32)fadesFog2 >> 3) != 0) sFogMgr->fadeIn();
                }
                if (bits(mStartScale.x) == 0x3F800000) {
                    mIsDead = true;
                } else {
                    mIsDone = true;
                    mFramesLeft = 0;
                    mOpenDelay = 0;
                    mHasTarget = false;
                    mWasStartFlagOn = 1;
                }
                s32 lightFocusId = mLightFocusId;
                if (lightFocusId == 0) goto L1C3;
                actor5 = sActorMgr->mTable.findById(lightFocusId);
                actor5 = sead::DynamicCast<TagLightFocus>(actor5);
                if (!actor5) goto L1C3;
            } else {
                bool isReadingRiddle = sSoundMgr->isReadingRiddle();
                if (isReadingRiddle) {
                    mFramesLeft++;
                    goto L1C3;
                }
                bool isEnded2 = mEvent->requestEnd(mCameraParam.mEndFrames);
                if (isEnded2) {
                    s32 v32 = toInt(mFloatArg) & 4;
                    if ((s32)((u32)v32 >> 2) != 0) mEvent->releasePlayer();
                    s32 fadesFog3 = toInt(mFloatArg) & 8;
                    if ((s32)((u32)fadesFog3 >> 3) != 0) sFogMgr->fadeIn();
                }
                if (bits(mStartScale.x) == 0x3F800000) {
                    mIsDead = true;
                } else {
                    mIsDone = true;
                    mFramesLeft = 0;
                    mOpenDelay = 0;
                    mHasTarget = false;
                    mWasStartFlagOn = 1;
                }
                s32 lightFocusId2 = mLightFocusId;
                if (lightFocusId2 == 0) goto L1C3;
                actor5 = sActorMgr->mTable.findById(lightFocusId2);
                actor5 = sead::DynamicCast<TagLightFocus>(actor5);
                if (!actor5) goto L1C3;
            }
            field<u8>(actor5, 0x418) = 0;
        }
    L1C3:;
        s32 openDelay = mOpenDelay;
        if (openDelay > 0) {
            mOpenDelay = openDelay - 1;
            if (openDelay == 1) {
                Actor* actor6 = sActorMgr->mTable.findById(mTargetId);
                SwitchDoorBase* switchDoorBase = sead::DynamicCast<SwitchDoorBase>(actor6);
                if (switchDoorBase) switchDoorBase->requestOpen();
            }
        }
    }
}

TagCameraFocus::TagCameraFocus(ActorParam* param)
    : Actor(param)
{
    mIsInitialized = false;
    mIsRequested = false;
    mIsStartFlagTurnedOn = false;
    mIsEndFlagTurnedOff = false;
    mIsDone = false;
    mIsEventStarting = false;
    mEvent = NULL;
    mFramesLeft = 0;
    mOpenDelay = 0;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mTargetId = 0;
    mHasTarget = false;
    mWasStartFlagOn = 1;
    mWasEndFlagOn = 0;
    mTargetOffset = *&sead::Vector3f::zero;
    mLightFocusId = 0;
    void* event = operator new(0x11C);
    void* eventBuffer = event;
    if (eventBuffer) {
        new (eventBuffer) CameraFocusEvent("\222\215\226\332\203\112\203\201\203\211\203\136\203\117\203\103\203\170\203\223\203\147" /* 注目カメラタグイベント */, mId, 0, true);
        event = eventBuffer;
    }
    mEvent = (CameraFocusEvent*)event;
    registerEventReceiver();
}

TagCameraFocus::~TagCameraFocus()
{

}

void SwitchDoorBase::requestOpen()
{
    mIsOpenRequested = true;
}

void FogMgr::fadeIn()
{
    s32 i = 0;
    if (mFogs.mPtrNum > 0) {
        do {
            void* fog = (u32)mFogs.mPtrNum > (u32)i ? mFogs.mPtrs[i] : NULL;
            i++;
            f32 density = field<f32>(fog, 0x74);
            field<s32>(fog, 0x80) = 0x3C;
            field<f32>(fog, 0x84) = 0.016666668f;
            field<s32>(fog, 0x7C) = 0;
            field<f32>(fog, 0x78) = density;
        } while (mFogs.mPtrNum > i);
    }
}

void FogMgr::fadeOut()
{
    s32 i = 0;
    if (mFogs.mPtrNum > 0) {
        do {
            void* fog = (u32)mFogs.mPtrNum > (u32)i ? mFogs.mPtrs[i] : NULL;
            i++;
            field<s32>(fog, 0x80) = 0x3C;
            field<f32>(fog, 0x84) = 0.016666668f;
            field<s32>(fog, 0x7C) = 0;
            field<f32>(fog, 0x78) = 0.1f;
        } while (mFogs.mPtrNum > i);
    }
}
