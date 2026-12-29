#include "Camera/TagSageRoomCameraMgr.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_007277B0;

void TagSageRoomCameraMgr::executeAppearPlayer()
{

}

void TagSageRoomCameraMgr::onEventCalc(Event* event)
{
    if (mIsEventCameraRequested) {
        s32 angleY = mParam.mAngleY;
        mParam.mFovy = sCameraParams[6].mFovy;
        (f32&)mParam.mAngleX = flt(sCameraParams[6].mAngleX);
        (f32&)mParam.mAngleY = flt(sCameraParams[6].mAngleY);
        mParam.mDistance = sCameraParams[6].mDistance;
        f32 factor = sCameraParams[6].mStereoParam.mFactor;
        f32 x = data_00708BC0;
        mParam.mStereoParam.mLevelDistance = sCameraParams[6].mStereoParam.mLevelDistance;
        mParam.mStereoParam.mFactor = factor;
        field<f32>(this, 0x474) = x;
        mParam.mAtOffset = sCameraParams[6].mAtOffset;
        mParam.mStartFrames = sCameraParams[6].mStartFrames;
        mParam.mEndFrames = sCameraParams[6].mEndFrames;
        mParam.mAngleY = angleY;
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&mTarget, &mParam, false)) {
            mIsEventCameraRequested = false;
            mFrames = 0;
        }
    }
}

bool TagSageRoomCameraMgr::isInRange()
{
    return true;
}

void TagSageRoomCameraMgr::enterAppearPlayer()
{
    sead::Vector3f limit;
    sead::Vector3f cameraAt;
    f32 x;
    s32 sageAngle;
    MainCamera* camera = sCameraMgr->mCamera;
    mParam.mFovy = sCameraParams[49].mFovy;
    mParam.mAngleX = sCameraParams[49].mAngleX;
    mParam.mAngleY = sCameraParams[49].mAngleY;
    mParam.mDistance = sCameraParams[49].mDistance;
    mParam.mStereoParam = sCameraParams[49].mStereoParam;
    mParam.mAtOffset = sCameraParams[49].mAtOffset;
    mParam.mStartFrames = sCameraParams[49].mStartFrames;
    mParam.mEndFrames = sCameraParams[49].mEndFrames;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    mAt.x = playerPosition->x;
    mAt.y = playerPosition->y;
    mAt.z = playerPosition->z;
    cameraAt.setAdd(mAt, mParam.mAtOffset);
    s32 v = NpcBase::findNewSage(&mSageId);
    if (v != 0) {
        Actor* actor = sActorMgr->mTable.findById(mSageId);
        v = data_007277B0;
        NpcBase* npcBase = sead::DynamicCast<NpcBase>(actor);
        if (npcBase) {
            f32 sageZ = npcBase->mPosition.z;
            f32 sageX = npcBase->mPosition.x;
            if (sageZ == 0.0f && sageX == 0.0f) {
                sageAngle = 0;
            } else if (!(sageZ >= 0.0f)) {
                if (!(sageX >= 0.0f)) {
                    if (!(sageZ <= sageX)) {
                        sageAngle = (s32)(s32)0xC0000000 - atanTable(sageZ / sageX);
                    } else {
                        sageAngle = atanTable(sageX / sageZ) + (s32)(s32)0x80000000;
                    }
                } else if (!(-sageZ >= sageX)) {
                    sageAngle = atanTable(-sageZ / sageX) + 0x40000000;
                } else {
                    sageAngle = (s32)(s32)0x80000000 - atanTable(sageX / -sageZ);
                }
            } else if (!(sageX >= 0.0f)) {
                if (!(sageZ >= -sageX)) {
                    sageAngle = atanTable(sageZ / -sageX) + (s32)(s32)0xC0000000;
                } else {
                    sageAngle = -atanTable(-sageX / sageZ);
                }
            } else if (!(sageZ >= sageX)) {
                sageAngle = 0x40000000 - atanTable(sageZ / sageX);
            } else {
                sageAngle = atanTable(sageX / sageZ);
            }
            mParam.mAngleY = sageAngle + mParam.mAngleY + (s32)(s32)0x80000000;
            if (mSageId != 0) {
                limit.x = -1.0f;
                limit.y = 0.0f;
                limit.z = -1.0f;
                camera->moveTo(&mRequest, &cameraAt, &mParam, mParam.mStartFrames, 0, &limit);
            }
            return;
        }
    }
    mSageId = 0;
}

void TagSageRoomCameraMgr::calc()
{
    if (!mIsStarted) mIsStarted = true;
    mStateMachine.execute();
}

// Goes on to the next part of the scene. After a sage has appeared this is either the hole of the warp or, with all seven, the Triforce.
bool TagSageRoomCameraMgr::advance()
{
    s32 v;
    switch (mStateMachine.mState) {
    case 0:
        v = 1;
        goto L18;
    case 1:
        if (NpcBase::areAllSagesRescued()) {
            v = 6;
            goto L18;
        }
        break;
    case 2:
        break;
    case 3:
        v = 4;
        mReleaseFrames = 0x28;
        goto L18;
    case 4:
        v = 5;
        goto L18;
    case 6:
        v = 7;
        mReleaseFrames = 0x3C;
        goto L18;
    case 7:
        v = 8;
        goto L18;
    case 8:
        v = 9;
        goto L18;
    case 9:
        v = 0xA;
        goto L18;
    case 5: default:
        return false;
    }
    v = 3;
L18:;
    mStateMachine.change(v);
    return true;
}

TagSageRoomCameraMgr::TagSageRoomCameraMgr(ActorParam* param)
    : Actor(param), mRequest(0), mEndRequest(0)
{
    mIsStarted = false;
    mHasArrived = false;
    mIsEventCameraRequested = false;
    mParam.mAngleX = 0;
    mParam.mAngleY = 0;
    mResumeParam.mAngleX = 0;
    mResumeParam.mAngleY = 0;
    mFrames = 0;
    mTurnFrames = 0;
    mRiseFrames = 0;
    mFollowFrames = 0;
    mFollowTurnAngle = 0;
    mSageId = 0;
    mTriForceId = 0;
    mWarpId = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_AppearPlayer, "cState_AppearPlayer", &TagSageRoomCameraMgr::enterAppearPlayer, &TagSageRoomCameraMgr::executeAppearPlayer, NULL);
    mStateMachine.registerState(cState_AppearSage, "cState_AppearSage", &TagSageRoomCameraMgr::enterAppearSage, &TagSageRoomCameraMgr::executeAppearSage, NULL);
    mStateMachine.registerState(cState_AppearTriForceBrave, "cState_AppearTriForceBrave", &TagSageRoomCameraMgr::enterAppearTriForceBrave, &TagSageRoomCameraMgr::executeAppearTriForceBrave, NULL);
    mStateMachine.registerState(cState_AppearWarpHole, "cState_AppearWarpHole", &TagSageRoomCameraMgr::enterAppearWarpHole, &TagSageRoomCameraMgr::executeAppearWarpHole, NULL);
    mStateMachine.registerState(cState_PlayerFree, "cState_PlayerFree", &TagSageRoomCameraMgr::enterPlayerFree, &TagSageRoomCameraMgr::executePlayerFree, NULL);
    mStateMachine.registerState(cState_PlayerExit, "cState_PlayerExit", &TagSageRoomCameraMgr::enterPlayerExit, &TagSageRoomCameraMgr::executePlayerExit, NULL);
    mStateMachine.registerState(cState_AppearTriForce, "cState_AppearTriForce", &TagSageRoomCameraMgr::enterAppearTriForce, &TagSageRoomCameraMgr::executeAppearTriForce, NULL);
    mStateMachine.registerState(cState_RiseEndTriForce, "cState_RiseEndTriForce", &TagSageRoomCameraMgr::enterRiseEndTriForce, &TagSageRoomCameraMgr::executeRiseEndTriForce, NULL);
    mStateMachine.registerState(cState_RiseSagesPlaceStep, "cState_RiseSagesPlaceStep", &TagSageRoomCameraMgr::enterRiseSagesPlaceStep, &TagSageRoomCameraMgr::executeRiseSagesPlaceStep, NULL);
    mStateMachine.registerState(cState_GetTriForce, "cState_GetTriForce", &TagSageRoomCameraMgr::enterGetTriForce, &TagSageRoomCameraMgr::executeGetTriForce, NULL);
    mStateMachine.registerState(cState_GetEndTriForce, "cState_GetEndTriForce", &TagSageRoomCameraMgr::enterGetEndTriForce, &TagSageRoomCameraMgr::executeGetEndTriForce, NULL);
    mStateMachine.change(cState_AppearPlayer);
    mCameraEvent = new CameraEvent("\214\253\216\322\202\314\212\324\222\215\226\332\203\103\203\170\203\223\203\147" /* 賢者の間注目イベント */, mId, 0, true);
    registerEventReceiver();
}

TagSageRoomCameraMgr::~TagSageRoomCameraMgr()
{

}

// Looks for the sage who has just been rescued: the one who appears and whose flag 0 isn't set.
bool NpcBase::findNewSage(s32* outId)
{
    ActorBase* sage;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        s32 i = 0;
        s32 v = i;
        for (;;) {
            s32 sSageActorIds2 = sSageActorIds[v];
            ActorBase** p = sActorMgr2->findNextActor(sSageActorIds2, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd != p) {
                for (;;) {
                    sage = *p;
                    if (sage && ((ActorParam*)&sage->mParamProfile)->isAppearFlagOn() && !sage->isFlagOn(0)) break;
                    p = sActorMgr2->findNextActor(sSageActorIds2, &p[1]);
                    if (sActorMgr2->mTable.mEnd == p) goto L30;
                }
                *outId = sage->mId;
                return true;
            }
        L30:;
            i++;
            if (i >= 7) return false;
            v = (u32)i >= 7 ? 0 : i;
        }
        *outId = sage->mId;
        return true;
    }
    return false;
}
