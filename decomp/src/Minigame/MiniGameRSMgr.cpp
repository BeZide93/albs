#include "Minigame/MiniGameRSMgr.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TalkOption.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Event/WaitEvent.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgr.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/MiniGameRSActionDelegate.hpp"
#include "Minigame/MiniGameRSBranchDelegate.hpp"
#include "Minigame/MiniGameRSContactDelegate.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPeace.hpp"
#include "Minigame/MiniGameRSPot.hpp"
#include "Minigame/MiniGameRSState.hpp"
#include "Minigame/Stadium.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern CameraAnimPlayer* data_00726FC0;

void MiniGameMgr::resetScore(s32 ballNum)
{
    mScore = 0;
    mBallNum = ballNum;
}

bool MiniGameRSMgr::updateAction(s32 action)
{
    s32 isDone;
    if (action == 0) {
        mIsRestartRequested = true;
        isDone = 1;
    } else if (action == 1) {
        mIsExitRequested = true;
        isDone = 0;
    } else {
        MenuMgr* sMenuMgr2 = sMenuMgr;
        if (action == 2) {
            sMenuMgr2->mCounterDisplay->holdLivers(3);
        } else if (action == 3) {
            sMenuMgr2->mCounterDisplay->endHold();
        }
        isDone = 1;
    }
    return isDone;
}

void MiniGameRSMgr::changeState(MiniGameRSState state)
{
    s32 param[180];
    s32 ownId2;
    s32 spawnsBoth;
    s32 peaceNum;
    s32 ownId;
    mStateFrames = 0;
    mState = state;
    switch (mState) {
    case cMiniGameRSState_Init:
        spawnsBoth = 0;
        peaceNum = sActorMgr->countActors(cActorId_MiniGameRSPeace);
        if (peaceNum <= 0) {
            spawnsBoth = 1;
        } else {
            if (peaceNum != 1) goto L80;
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** found = sActorMgr2->findNextActor(cActorId_MiniGameRSPeace, sActorMgr2->mTable.mActors);
            ActorBase* peaceActor = *found;
            MiniGameRSPeace* miniGameRSPeace = sead::DynamicCast<MiniGameRSPeace>(peaceActor);
            if (!miniGameRSPeace) goto L80;
            if ((u16)miniGameRSPeace->mArgs[1] == 0) goto L64;
        }
        field<s32>(param, 0x20) = 0;
        field<s32>(param, 0x24) = 0;
        field<s32>(param, 0x1C) = 0;
        field<s32>(param, 0x48) = 0;
        field<s32>(param, 0x4C) = 0;
        field<s32>(param, 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        field<s32>(param, 0x0) = (s32)ActorProfile::get(cActorId_MiniGameRSPeace);
        ((sead::Vector3f*)((s32)param + 0x2C4))->setAdd(mPosition, sMiniGameRSPeaceOffset);
        copy<3>((void*)((s32)param + 4), (void*)((s32)param + 0x2C4));
        field<s32>(param, 0x20) = mAngle;
        ownId = mId;
        field<u16>(param, 0x2A) = 0;
        field<s32>(param, 0x4C) = ownId;
        sActorMgr->requestSpawn((ActorParam*)param);
        if (spawnsBoth == 0) goto L80;
    L64:;
        field<s32>(param, 0x20) = 0;
        field<s32>(param, 0x24) = 0;
        field<s32>(param, 0x1C) = 0;
        field<s32>(param, 0x48) = 0;
        field<s32>(param, 0x4C) = 0;
        field<s32>(param, 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        field<s32>(param, 0x0) = (s32)ActorProfile::get(cActorId_MiniGameRSPeace);
        ((sead::Vector3f*)((s32)param + 0x2C4))->setAdd(mPosition, sMiniGameRSPeaceOffset2);
        copy<3>((void*)((s32)param + 4), (void*)((s32)param + 0x2C4));
        field<s32>(param, 0x20) = mAngle;
        ownId2 = mId;
        field<u16>(param, 0x2A) = 1;
        field<s32>(param, 0x4C) = ownId2;
        sActorMgr->requestSpawn((ActorParam*)param);
    L80:;
        MiniGameRSPot::resetAll();
        MiniGameRSPot::chooseTwinkling();
        mFastShotNum = 0;
        mMissNum = 0;
        mPotStreak = 0;
        mHasSwung = false;
        mHasSwungInGame = false;
        break;
    case cMiniGameRSState_FastShot:
        mHasSwung = false;
        if (!mEventPlayer.mEffects) {
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
        } else {
            xlink::EventELink* event = mEffect.mEvent;
            if (event && event->mId == mEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)param, mEventPlayer.mEffects, "Angry");
            copy<2>(&mEffect, param);
        }
        mShotNum++;
        if (mAnimator) {
            new (param) AnimRequest(2, 0xA, false);
            mAnimator->play((AnimRequest*)param);
        }
        mFastShotNum++;
        return;
    case cMiniGameRSState_Shot:
        mHasSwung = false;
        mShotNum++;
        if (mAnimator) {
            new (param) AnimRequest(1, 0xA, false);
            mAnimator->play((AnimRequest*)param);
            return;
        }
        break;
    case cMiniGameRSState_Finish:
        sMiniGameMgr->finish();
        return;
    case cMiniGameRSState_Talk:
        mIsEventPending = true;
        mIsTalkPending = true;
        return;
    case cMiniGameRSState_Start: case cMiniGameRSState_Interval: case 5: case cMiniGameRSState_LastBall: default:
        break;
    }
}

s32 MiniGameRSMgr::evaluateBranch(s32 branchNum, s32 branch)
{
    ActorBase** end;
    ActorMgr* sActorMgr2;
    ActorBase** firstPot;
    ActorBase** pot;
    bool hasSwungInGame;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    switch (branch) {
    case 0:
        if ((u32)sMiniGameMgr2->mScore >= 0x64) return 0;
        break;
    case 1:
        if (sMiniGameMgr2->mIsNewRecord) return 0;
        break;
    case 2:
        sActorMgr2 = sActorMgr;
        firstPot = sActorMgr2->findNextActor(cActorId_MiniGameRSPot, sActorMgr2->mTable.mActors);
        pot = firstPot;
        end = sActorMgr->mTable.mEnd;
        if (firstPot == end) return 0;
        for (;;) {
            ActorBase* potActor = *pot;
            potActor = sead::DynamicCast<MiniGameRSPot>(potActor);
            if (potActor && field<u8>(potActor, 0x4FC) == 0) break;
            ActorBase** nextPot = sActorMgr->findNextActor(cActorId_MiniGameRSPot, &pot[1]);
            pot = nextPot;
            if (nextPot == end) return 0;
        }
        break;
    case 3:
        if (mFastShotNum >= 5) return 0;
        break;
    case 4:
        if (mMissNum >= 5) return 0;
        break;
    case 5:
        hasSwungInGame = mHasSwungInGame;
        if (!hasSwungInGame) return hasSwungInGame;
        break;
    default:
        return 0;
    }
    hasSwungInGame = true;
    return hasSwungInGame;
}

bool MiniGameRSMgr::onBallContact(ContactInfo* contact)
{
    if (contact->mOtherAttr) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        MiniGameRSObj* miniGameRSObj = sead::DynamicCast<MiniGameRSObj>(actor);
        if (miniGameRSObj && miniGameRSObj->mIsHit) {
            f32 x = mPosition.x;
            mTargetUp.x = x - miniGameRSObj->mPosition.x;
            mTargetUp.y = 0.0f;
            f32 z = mPosition.z;
            mTargetUp.z = z - miniGameRSObj->mPosition.z;
            f32 diffX = x - miniGameRSObj->mPosition.x;
            f32 diffY = mPosition.y - miniGameRSObj->mPosition.y;
            f32 diffZ = z - miniGameRSObj->mPosition.z;
            f32 distance = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);
            if (distance > 0.1f) mTargetUp.y = 1.0f / distance;
            mTargetUp.normalize();
            mHitBallId = contact->mOtherId;
            if (mHitFrames == -1) {
                mHitFrames = 0;
                mHitDirection.x = miniGameRSObj->mPosition.x - mPosition.x;
                mHitDirection.y = 0.0f;
                mHitDirection.z = miniGameRSObj->mPosition.z - mPosition.z;
                mHitDirection.normalize();
            }
            miniGameRSObj->disableCollision();
        }
    }
    return false;
}

void MiniGameRSMgr::updateModel()
{
    s32 work[27];
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L2A;
        } else if (frame != tracks->mEndFrame) {
            goto L2A;
        }
        new ((void*)((s32)work + 0xC)) AnimRequest(0, 0xA, false);
        mAnimator->playIfChanged((AnimRequest*)((s32)work + 0xC));
    }
L2A:;
    mUp.update(&mTargetUp, 0.1f, 0.8f);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    field<f32>(work, 0x0) = 0.0f;
    field<f32>(work, 0x4) = 1.0f;
    field<f32>(work, 0x8) = 0.0f;
    if (!makeVectorRotation((sead::Quatf*)((s32)work + 16), (sead::Vector3f*)work, &mUp.mValue)) {
        makeIdentity(&model->mMatrix);
    } else {
        makeRotation(&model->mMatrix, (sead::Quatf*)((s32)work + 16));
    }
    ActorModel* model2 = mModel;
    field<f32>(work, 0x0) = 0.0f;
    field<f32>(work, 0x4) = 0.25f;
    field<f32>(work, 0x8) = 0.0f;
    ((sead::Vector3f*)((s32)work + 0xC))->setAdd(mPosition, *(sead::Vector3f*)work);
    f32 x29 = field<f32>(work, 0x10);
    f32 x30 = field<f32>(work, 0x14);
    u32 flags = model2->mFlags;
    model2->mMatrix.m[0][3] = field<f32>(work, 0xC);
    model2->mMatrix.m[1][3] = x29;
    model2->mMatrix.m[2][3] = x30;
    model2->mFlags = flags | 0x40000000;
    ActorModel* model3 = mModel;
    f32 value = mScaleSpring.mValue;
    u32 flags2 = model3->mFlags;
    model3->mScale.x = value;
    model3->mFlags = flags2 | 0x40000000;
    model3->mScale.y = value;
    model3->mScale.z = value;
    mModel->updateMatrix();
}

bool MiniGameRSMgr::calcOutOfRange()
{
    return true;
}

void MiniGameRSMgr::onEventCalc(Event* event)
{
    s32 option[1];
    CameraAnimPlayer* isExitRequested;
    if (!mIsEventPending) {
        isExitRequested = (CameraAnimPlayer*)mIsExitRequested;
        if (isExitRequested) {
            mIsExitRequested = false;
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** found = sActorMgr2->findNextActor(cActorId_AreaChangeScene, sActorMgr2->mTable.mActors);
            ActorBase* exitActor = *found;
            AreaChangeScene* areaChangeScene = sead::DynamicCast<AreaChangeScene>(exitActor);
            areaChangeScene->requestChange();
        }
    } else {
        if (!mIsTalkPending) {
            if (mWaitEvent->request(0)) mIsEventPending = false;
            return;
        }
        initTalkOption((u8*)option);
        field<u8>(option, 0x0) = 1;
        TalkEvent* talkEvent = mTalkEvent;
        isExitRequested = (CameraAnimPlayer*)talkEvent->requestTalk(NULL, (u8*)option, &mEndLabel);
        if (isExitRequested) {
            sMenuMgr->setMessageNumber((s16)sMiniGameMgr->mScore, 0);
            TalkEvent* talkEvent2 = mTalkEvent;
            FlowPlayer* flowPlayer6 = talkEvent2->getFlowPlayer();
            isExitRequested = data_00726FC0;
            MessageFlowPlayer* messageFlowPlayer = sead::DynamicCast<MessageFlowPlayer>(flowPlayer6);
            if (messageFlowPlayer) messageFlowPlayer->mShowsNumbers = false;
            mIsTalkPending = false;
            mIsEventPending = false;
        }
    }
}

bool MiniGameRSMgr::isInRange()
{
    return true;
}

void MiniGameRSMgr::calc()
{
    sead::Vector3f offset2;
    sead::Vector3f ballPosition2;
    sead::Vector3f cameraTarget;
    s32 param[177];
    sead::Vector3f offset;
    sead::Vector3f ballPosition;
    xlink::EventELink* event;
    s32 stateFrames;
    const char* p;
    xlink::HandleELink* handleELink;
    Actor* actor;
    MiniGameRSObj* miniGameRSObj;
    TalkEvent* talkEvent;
    FlowPlayer* flowPlayer;
    s32 stateFrames2;
    s32 id;
    f32 x = func_00115C54(((ActorParam*)param), sPlayerMgr->mPlayerPosition, (void*)&sMiniGameRSCameraOffset);
    copy<3>(&cameraTarget, ((ActorParam*)param));
    MiniGameRSState state = mState;
    ((ActorParam*)param)->mPosition.z = flt((s32)&mStateFrames);
    switch (state) {
    case cMiniGameRSState_Init:
        MiniGameRSPot::chooseTwinkling();
        changeState(cMiniGameRSState_Start);
        return;
    case cMiniGameRSState_Start:
        if (mStateFrames == 2) {
            sMiniGameMgr->startGame(cMiniGameKind_RS, -1, -1);
            sMiniGameMgr->resetScore(0x1E);
        }
        if (mStateFrames == 0x78) goto L9E;
        goto L176;
    case cMiniGameRSState_Interval:
        if (mStateFrames != 0x78) goto L176;
        if (mShotNum < 0x1E) {
            changeState(cMiniGameRSState_Shot);
            return;
        }
        changeState(cMiniGameRSState_LastBall);
        return;
    case cMiniGameRSState_FastShot:
        stateFrames = mStateFrames;
        mHitFrames = -1;
        if (stateFrames == 1) playSE(sead::SafeString("SE_GameOctorok_CHARGE_FAST"), NULL);
        if (mStateFrames != 0x14) goto L176;
        sMiniGameMgr->mBallNum = 0x1E - mShotNum;
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MiniGameRSObj);
        offset.x = 0.0f;
        offset.y = 0.3f;
        offset.z = 0.0f;
        ballPosition.setAdd(mPosition, offset);
        ((ActorParam*)param)->mPosition = ballPosition;
        ((ActorParam*)param)->mAngleY = mAngle;
        ((ActorParam*)param)->mParentId = mId;
        ((ActorParam*)param)->mArgs[1] = 1;
        sActorMgr->spawn(((ActorParam*)param), 0);
        playSE(sead::SafeString("SE_GameOctorok_SHOT_FAST"), NULL);
        playSE(sead::SafeString("SE_GameOctorok_SHOT_FAST_WIND"), NULL);
        p = "Shot";
        handleELink = &mEffect;
        if (mEventPlayer.mEffects) {
            event = handleELink->mEvent;
            if (!event || event->mId != handleELink->mId) goto L95;
            goto LF0;
        }
        break;
    case cMiniGameRSState_Shot:
        stateFrames2 = mStateFrames;
        mHitFrames = -1;
        if (stateFrames2 == 1) playSE(sead::SafeString("SE_GameOctorok_CHARGE"), NULL);
        if (mStateFrames != 0x1E) goto L176;
        sMiniGameMgr->mBallNum = 0x1E - mShotNum;
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MiniGameRSObj);
        offset2.x = 0.0f;
        offset2.y = 0.3f;
        offset2.z = 0.0f;
        ballPosition2.setAdd(mPosition, offset2);
        ((ActorParam*)param)->mPosition = ballPosition2;
        ((ActorParam*)param)->mAngleY = mAngle;
        id = mId;
        ((ActorParam*)param)->mArgs[1] = 0;
        ((ActorParam*)param)->mParentId = id;
        sActorMgr->spawn(((ActorParam*)param), 0);
        playSE(sead::SafeString("SE_GameOctorok_SHOT"), NULL);
        p = "Shot";
        handleELink = &mEffect;
        if (mEventPlayer.mEffects) {
            event = handleELink->mEvent;
            if (event && event->mId == handleELink->mId) goto LF0;
            goto L95;
        }
        break;
    case 5:
        actor = sActorMgr->mTable.findById(mCameraRequest[1]);
        miniGameRSObj = sead::DynamicCast<MiniGameRSObj>(actor);
        if (miniGameRSObj) goto L176;
        mCameraRequest[1] = 0;
        goto L9E;
    case cMiniGameRSState_LastBall:
        if (sActorMgr->countActors(cActorId_MiniGameRSObj) != 0) goto L176;
        changeState(cMiniGameRSState_Finish);
        return;
    case cMiniGameRSState_Finish:
        if (!sMenuMgr->isStadiumClosed_0058DA50()) goto L176;
        changeState(cMiniGameRSState_Talk);
        return;
    case cMiniGameRSState_Talk:
        talkEvent = mTalkEvent;
        flowPlayer = talkEvent->getFlowPlayer();
        if (!flowPlayer->isAtEnd() || !mIsRestartRequested) return;
        sPlayerMgr->startRSWait();
        sMiniGameMgr->resetScore(0x1E);
        mShotNum = 0;
        mIsRestartRequested = false;
        mWaitEvent->requestEnd();
        changeState(cMiniGameRSState_Init);
        return;
    default:
        goto L176;
    }
    handleELink->mEvent = NULL;
    handleELink->mId = 0;
    goto L9E;
LF0:;
    event->fade();
L95:;
    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&((ActorParam*)param)->mPosition, mEventPlayer.mEffects, p);
    copy<2>(handleELink, &((ActorParam*)param)->mPosition);
L9E:;
    changeState(cMiniGameRSState_Interval);
    return;
L176:;
    sCameraMgr->mCamera->updateMove((CameraRequest*)mCameraRequest, &mCameraTarget.mValue, &sMiniGameRSCameraParam);
    mTargetUp.x = 0.0f;
    mTargetUp.y = 1.0f;
    mTargetUp.z = 0.0f;
    checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x1F00, NULL, NULL);
    s32 hitFrames = mHitFrames;
    if (hitFrames >= 0) {
        mHitFrames = hitFrames + 1;
        if (hitFrames + 1 == 3) {
            Actor* actor2 = sActorMgr->mTable.findById(mHitBallId);
            MiniGameRSObj* miniGameRSObj2 = sead::DynamicCast<MiniGameRSObj>(actor2);
            if (miniGameRSObj2) {
                miniGameRSObj2->bounce(&mHitDirection);
                playSE(sead::SafeString("SE_GameOctorok_HIT_BALL"), NULL);
                if (!mEventPlayer.mEffects) {
                    mEffect.mEvent = NULL;
                    mEffect.mId = 0;
                } else {
                    xlink::EventELink* event2 = mEffect.mEvent;
                    if (event2 && event2->mId == mEffect.mId) event2->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&((ActorParam*)param)->mPosition, mEventPlayer.mEffects, "Hit");
                    copy<2>(&mEffect, &((ActorParam*)param)->mPosition);
                }
                if (mShotNum < 0x1E) changeState(cMiniGameRSState_FastShot);
            }
        }
    }
    mCameraTarget.update(&cameraTarget, 0.1f, 0.5f);
    updateModel();
    field<s32>((s32&)((ActorParam*)param)->mPosition.z, 0x0) = mStateFrames + 1;
}

void MiniGameRSMgr::onPotBreak()
{
    s32 param[177];
    sead::Vector3f position;
    s32 potStreak = mPotStreak + 1;
    mPotStreak = potStreak;
    if (potStreak >= 3) {
        s32 shotNum = mShotNum;
        mPotStreak = 0;
        if (0x1E - shotNum > 0) {
            ((ActorParam*)param)->mAngleY = 0;
            ((ActorParam*)param)->mAngleZ = 0;
            ((ActorParam*)param)->mAngleX = 0;
            ((ActorParam*)param)->mPlacementType = 0;
            ((ActorParam*)param)->mParentId = 0;
            field<s32>(((ActorParam*)param), 0x2C0) = 0;
            ((ActorParam*)param)->reset();
            ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MiniGameRSCrowly);
            position.setAdd(mPosition, sMiniGameRSCrowlyOffset);
            ((ActorParam*)param)->mPosition = position;
            ((ActorParam*)param)->mAngleY = mAngle + (s32)(s32)0xC0000000;
            ((ActorParam*)param)->mParentId = mId;
            sActorMgr->requestSpawn(((ActorParam*)param));
        }
    }
}

static void set(sead::Vector3f* out, f32 x, f32 y, f32 z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

MiniGameRSMgr::MiniGameRSMgr(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mHitFrames(0),
      mHitBallId(0),
      mStateFrames(0),
      mShotNum(0),
      mPotStreak(0),
      mMissNum(0),
      mFastShotNum(0),
      mHasSwung(false),
      mHasSwungInGame(false),
      mShape(createShape(0)),
      mWaitEvent(NULL),
      mTalkEvent(NULL),
      mIsEventPending(false),
      mIsTalkPending(false),
      mIsRestartRequested(false),
      mIsExitRequested(false),
      unk4E2(0)
{
    mScaleSpring.reset(1.0f);
    set(&mCameraTarget.mValue, 0.0f, 0.0f, 0.0f);
    set(&mCameraTarget.mVelocity, 0.0f, 0.0f, 0.0f);
    set(&mTargetUp, 0.0f, 1.0f, 0.0f);
    set(&mHitDirection, 0.0f, 1.0f, 0.0f);
    set(&mUp.mValue, 0.0f, 1.0f, 0.0f);
    set(&mUp.mVelocity, 0.0f, 0.0f, 0.0f);
    mCameraRequest[0] = 0;
    mCameraRequest[1] = 0;
    mOwnContactDelegate = MiniGameRSContactDelegate(this, &MiniGameRSMgr::onBallContact);

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; i < 3; i++) {
        mAnimator->loadResource_00169688(i, sMiniGameRSMgrAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    // The camera behind Link, turned to the field.
    sMiniGameRSCameraParam.mDistance = 10.0f;
    sMiniGameRSCameraParam.mFovy = 40.0f;
    sMiniGameRSCameraParam.mAngleX = 0x4FA4FA4;
    sMiniGameRSCameraParam.mAtOffset.x = -1.0f;
    sMiniGameRSCameraParam.mAtOffset.y = 2.0f;
    sMiniGameRSCameraParam.mAtOffset.z = -2.75f;
    sMiniGameRSCameraParam.mStereoParam.mLevelDistance = 5.0f;
    sMiniGameRSCameraParam.mStereoParam.mFactor = 0.4f;
    sead::Vector3f target;
    target.setAdd(*sPlayerMgr->mPlayerPosition, sMiniGameRSCameraOffset);
    mCameraTarget.mValue = target;
    sead::Vector3f limit = {-1.0f, 0.0f, -1.0f};
    sCameraMgr->mCamera->moveTo((CameraRequest*)&mCameraRequest, &mCameraTarget.mValue, &sMiniGameRSCameraParam, 0, 0, &limit);

    changeState(cMiniGameRSState_Init);
    updateModel();
    mShape->mPosition = mPosition;
    mShape->update();

    mWaitEvent = new WaitEvent(mId, 0);
    mEndLabel.mStringTop = "FieldDark_2A_GameMaster_End_00";
    mTalkEvent = new TalkEvent();
    mActionDelegate = MiniGameRSActionDelegate(this, &MiniGameRSMgr::updateAction);
    mTalkEvent->mFlowPlayer.mEventHandler = &mActionDelegate;
    mBranchDelegate = MiniGameRSBranchDelegate(this, &MiniGameRSMgr::evaluateBranch);
    mTalkEvent->mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    registerEventReceiver();
    sPlayerMgr->setLowLifeSoundOff(true);
}

MiniGameRSMgr::~MiniGameRSMgr()
{

}

void MiniGameRSObj::disableCollision()
{
    mCollider->mIsEnabled = false;
}

void MiniGameRSObj::bounce(sead::Vector3f* normal)
{
    f32 x;
    reflectVector(&mVelocity, &mVelocity, normal);
    mVelocity.setMul(mVelocity, 0.25f);
    f32 x8 = mVelocity.x;
    f32 velocityY = mVelocity.y;
    f32 z = mVelocity.z;
    mVelocity.y = velocityY + __builtin_sqrtf(x8 * x8 + velocityY * velocityY + z * z) * 1.5f;
}

void PlayerMgr::startRSWait()
{
    mStateMgr->startRSWait();
}

bool MenuMgr::isStadiumClosed_0058DA50()
{
    Stadium* stadium = mStadium;
    return stadium && ((u8)stadium->mState != 0 || (u8)stadium->mNextState != 0) ? 0 : 1;
}
