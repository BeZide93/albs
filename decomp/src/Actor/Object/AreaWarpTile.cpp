#include "Actor/Object/AreaWarpTile.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/AreaChangeDelegate.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00694598;
extern s32 data_0069459C;

void AreaWarpTile::executeWaitEntrance()
{
    s32 effect[2];
    if (isFlagOn(0)) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Go");
        mStateMachine.change(cState_Entrance);
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_FLOOR_APPEAR"), NULL);
    }
}

void AreaWarpTile::onEventCalc(Event* event)
{
    if (mIsWarpWanted) {
        if (sPlayerMgr->startWarpFloorOut(&mDestination, mId)) mIsWarping = true;
        mIsWarpWanted = false;
    }
}

void AreaWarpTile::enterWaitEntrance()
{
    AnimRequest animRequest;
    Animator* animator = mAnimator;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackBuffer[0].mAnim = -1;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    animator->setRequest(&animRequest);
}

void AreaWarpTile::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

bool AreaWarpTile::onPlayerContact()
{
    if (!mIsWarping && mIsArmed) {
        AreaChangeDelegate* changeDelegate = mChangeDelegate;
        if (!changeDelegate || !changeDelegate->invoke(this)) {
            s32 stage = (s16)mRailTurnFrames;
            s32 course = (s8)mRailWaitFrames;
            s16 entrance = mArgs[0];
            if (stage == -1) {
                sSceneMgr->requestFileSelect();
                return true;
            }
            mIsWarpWanted = true;
            mDestination.mCourse = (Course)course;
            mDestination.mStage = stage;
            mDestination.mEntrance = entrance;
            mDestination.mHasEntrance = (entrance >> 0x1F) + 1;
            return false;
        }
    }
    return false;
}

void AreaWarpTile::executeExit()
{

}

AreaWarpTile::AreaWarpTile(ActorParam* param)
    : Actor(param), mShape(createShape(0)), mHalfHeight(getShapeHalfSize(0, 1))
{
    f32 x;
    const char* animatorName;
    Animator* animator;
    mChangeDelegate = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mIsArmed = false;
    mIsWarpWanted = false;
    mIsWarping = false;
    mDestination.mCourse = cCourse_FieldLight;
    mDestination.mStage = 0;
    mDestination.mEntrance = 0;
    mDestination.mHasEntrance = false;
    s32 v2 = data_00694598;
    s32 v3 = data_0069459C;
    mPlayerContactDelegate.mOwner = this;
    mPlayerContactDelegate.mFunction[0] = v2;
    mPlayerContactDelegate.mFunction[1] = v3;
    ActorProfile* profile = mProfile;
    s32 v4 = 1;
    ActorModel* actorModel = createModel(1, 0, 0, v4, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    actorModel->mMatrix.m[0][0] = 1.0f;
    actorModel->mMatrix.m[0][1] = 0.0f;
    actorModel->mMatrix.m[0][2] = 0.0f;
    actorModel->mMatrix.m[1][0] = 0.0f;
    actorModel->mMatrix.m[1][1] = 1.0f;
    actorModel->mMatrix.m[1][2] = 0.0f;
    actorModel->mMatrix.m[2][0] = 0.0f;
    actorModel->mMatrix.m[2][1] = 0.0f;
    actorModel->mMatrix.m[2][2] = 1.0f;
    actorModel->mMatrix.m[0][3] = param->mPosition.x;
    actorModel->mMatrix.m[1][3] = param->mPosition.y;
    actorModel->mMatrix.m[2][3] = param->mPosition.z;
    ActorModel* model = mModel;
    model->setPriority(0x24);
    mModel->updateMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    v4 = field<s32>(field<s32>(this, 0x42C), 0x4);
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_WaitEntrance, "cState_WaitEntrance", &AreaWarpTile::enterWaitEntrance, &AreaWarpTile::executeWaitEntrance, NULL);
    mStateMachine.registerState(cState_Entrance, "cState_Entrance", &AreaWarpTile::enterEntrance, &AreaWarpTile::executeEntrance, NULL);
    mStateMachine.registerState(cState_Exit, "cState_Exit", &AreaWarpTile::enterExit, &AreaWarpTile::executeExit, NULL);
    mShape->update();
    if ((u16)mArgs[1] == 1) {
        void* p = operator new(0xA8);
        if (!p) {
            mAnimator = (Animator*)p;
        } else {
            if (!profile) {
                animatorName = "animator";
            } else {
                animatorName = sEmptyString.cstr();
            }
            new (p) Animator(1, animatorName, 1);
            mAnimator = (Animator*)p;
        }
        mAnimator->loadResource(0, "Warp", profile->mModelResources[0]);
        mAnimator->createBuffers(-1, -1, NULL);
        if (param->mFlagNums[0] != 0 && !param->isFlagOn(0)) {
            mStateMachine.change(cState_WaitEntrance);
            return;
        }
        mStateMachine.change(cState_Entrance);
    } else {
        ((EventPlayerHost&)*this).createEventPlayer(this);
        mStateMachine.change(cState_Exit);
    }
    mFlags |= 4;
}

AreaWarpTile::~AreaWarpTile()
{

}

bool PlayerMgr::startWarpFloorOut(StageLocation* location, s32 warpFloorId)
{
    return mStateMgr->startWarpFloorOut(location, warpFloorId);
}
