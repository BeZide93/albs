#include "Actor/Object/ObjGtEvSwordB.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPendant.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerCollidersParts.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/CatchInsectEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Hud/MiniGameText.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern s32 data_006A2570[];
extern u8 data_00708FE4[];
extern u8 data_007092A4[];
extern const char* data_0070F520;
extern const char* data_0070F524;
extern s32 data_00725B14;
extern s32 data_00725B18;

bool ObjGtEvSwordB::spawnPendants()
{
    s32 param[177];
    f32 angle = flt(mAngle);
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    for (s32 i = 0; i < 3; i++) {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjPendant);
        ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
        (f32&)((ActorParam*)param)->mAngleY = angle;
        s32 pendantKind = data_006A2570[i];
        ((ActorParam*)param)->mArgs[2] = 1;
        ((ActorParam*)param)->mArgs[1] = pendantKind;
        ((ActorParam*)param)->mPosition = mPosition;
        ((ActorParam*)param)->mParentId = mId;
        sActorMgr->requestSpawn(((ActorParam*)param));
    }
    return true;
}

void ObjPendant::startDemoAppear(sead::Vector3f* target, s32 delay, s32 frames)
{
    s8 state = mStateMachine.mState;
    if (state == 6 || state == 8) {
        mDelayTimer.mDuration = delay;
        if (delay == 0) {
            mDelayTimer.mRate = 0.0f;
        } else {
            mDelayTimer.mRate = 1.0f / (f32)(u32)delay;
        }
        mDelayTimer.mTime = 0;
        mTransitionTimer.mDuration = frames;
        if (frames == 0) {
            mTransitionTimer.mRate = 0.0f;
        } else {
            mTransitionTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mTransitionTimer.mTime = 0;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 z = playerPosition->z;
        f32 x = playerPosition->y + 0.75f;
        mMoveStart.x = playerPosition->x;
        mMoveStart.y = x;
        mMoveStart.z = z;
        mMoveEnd.x = target->x;
        mMoveEnd.y = target->y;
        mMoveEnd.z = target->z;
        mStateMachine.change(cState_DemoAppear);
    }
}

void ObjPendant::startDemoDisappear(s32 delay, s32 frames, f32 height)
{
    if ((u8)mStateMachine.mState != cState_DemoAppear) return;
    mDelayTimer.mDuration = delay;
    if (delay == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)delay;
    }
    mDelayTimer.mTime = 0;
    mTransitionTimer.mDuration = frames;
    if (frames == 0) {
        mTransitionTimer.mRate = 0.0f;
    } else {
        mTransitionTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTransitionTimer.mTime = 0;
    mMoveStart = mPosition;
    mMoveEnd = mPosition;
    mMoveEnd.y += height;
    mStateMachine.change(cState_DemoDisappear);
}

s32 ObjGtEvSwordB::startAction(ActionInfo* info)
{
    info->mItemId = 0x1C;
    mIsPulled = true;
    removeInteractCollider();
    return 0x12;
}

// Steps: 0 pendants appear, 1 they fade, 2 the sword is pulled and shrinks, 3 the item message, 4 to 6 back to the game.
void ObjGtEvSwordB::executeGetDemo()
{
    AnimRequest lookAt;
    u32 time;
    s32 framesLeft;
    f32 modelScale;
    u32 time2;
    u32 time3;
    f32* pullTrack;
    f32 pullFrame;
    f32 pullPrevFrame;
    f32 pullEndFrame;
    CameraEvent* cameraEvent;
    f32 distance;
    f32* giveTrack;
    f32 giveFrame;
    f32 givePrevFrame;
    f32 giveEndFrame;
    f32 modelScale2;
    MainCamera* camera;
    s32 nextStep;
    f32 x;
    u16* menuFlags = &sMenuMgr->mFlags;
    *menuFlags |= 4;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    switch (mDemoStep) {
    case 0:
        time = mTimer.mTime;
        if (time < mTimer.mDuration) goto L27;
        mTimer.mDuration = 0x12C;
        mTimer.mRate = 0.0033333334f;
        mTimer.mTime = 0;
        lookAt.mTracks = (AnimRequestTrack*)data_006F5D5C;
        for (s32 j = 0; j != 3; j++) {
            Actor* pendantBase = sActorMgr->mTable.findById(mPendantIds[j]);
            if (pendantBase) {
                if ((data_00725B14 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00725B14) != 0) data_00725B18 = (s32)lookAt.mTracks;
                Actor* pendant = (Actor*)pendantBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B18);
                if (pendant) pendant = pendantBase;
                if (pendant) ((ObjPendant*)pendant)->startDemoDisappear(0, 0xB4, 0.5f);
            }
        }
        sSoundMgr->prepareBgm_004EA120(data_0070F524);
        sMapMgr->setFlag(2, 0, true);
        nextStep = mDemoStep + 1;
        goto L1A5;
    case 1:
        time = mTimer.mTime;
        if (mTimer.mDuration > time) goto L27;
        if (!sPlayerMgr2 || !sPlayerMgr2->startPullSword(false)) return;
        mTimer.mDuration = 0x1B8;
        mTimer.mRate = 0.0022727272f;
        mTimer.mTime = 0;
        lookAt.mTrackNumMax = 3;
        lookAt.mTracks = &lookAt.mTrackBuffer[0];
        lookAt.mBlendFrames = 0;
        lookAt.mKeepsPrevMoving = false;
        lookAt.mTrackNum = 1;
        lookAt.mTrackBuffer[0].mAnim = 0;
        lookAt.mTrackBuffer[0].mStartFrame = 0.0f;
        lookAt.mTrackBuffer[0].mSpeed = 1.0f;
        lookAt.mTrackBuffer[0].mEndFrame = -1.0f;
        lookAt.mTrackBuffer[0].mWeight = 1.0f;
        lookAt.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&lookAt);
        sSoundMgr->interruptBgm(data_0070F524);
        sMapMgr->setFlag(3, 0, true);
        break;
    case 2:
        framesLeft = mScaleTimer.mDuration - mScaleTimer.mTime;
        if (framesLeft <= 1) framesLeft = 1;
        modelScale = mModelScale;
        mModelScale = modelScale + (1.0f - modelScale) * (1.0f / (f32)framesLeft);
        time2 = mScaleTimer.mTime;
        if (time2 < mScaleTimer.mDuration) mScaleTimer.mTime = (s32)time2 + 1;
        time3 = mTimer.mTime;
        if (time3 < mTimer.mDuration) {
            mTimer.mTime = (s32)time3 + 1;
        } else {
            sMapMgr->setFlag(4, 0, true);
            getGetItemModelName((sead::SafeString*)&lookAt, cGetItem_SwordLv2);
            sMenuMgr->showGetItemMessage(*(sead::SafeString*)&lookAt, false, 0);
            mDemoStep++;
        }
        pullTrack = &mAnimator->mTracks->mFrame;
        pullFrame = *pullTrack;
        pullPrevFrame = pullTrack[1];
        pullEndFrame = pullTrack[3];
        if (!(pullPrevFrame <= pullFrame)) {
            if (!(pullEndFrame <= pullPrevFrame)) {
                if ((!(45.0f > pullPrevFrame) || !(45.0f <= pullEndFrame)) && !(45.0f <= pullFrame)) goto L118;
            } else if (!(45.0f <= pullFrame)) {
                goto L118;
            }
        } else if (!(pullPrevFrame < 45.0f) || !(pullFrame >= 45.0f)) {
            goto L118;
        }
        copy<3>(&lookAt, &mPosition);
        distance = func_00115C54(&lookAt, &lookAt, (void*)data_007092A4);
        cameraEvent = mCameraEvent;
        (f32&)lookAt.mTrackBuffer[0].mAnim = -1.0f;
        lookAt.mTrackBuffer[0].mStartFrame = 0.0f;
        lookAt.mTrackBuffer[0].mSpeed = -1.0f;
        cameraEvent->setCamera((sead::Vector3f*)&lookAt, &sCameraParams[46], (sead::Vector3f*)lookAt.mTrackBuffer);
    L118:;
        giveTrack = &mAnimator->mTracks->mFrame;
        giveFrame = *giveTrack;
        givePrevFrame = giveTrack[1];
        giveEndFrame = giveTrack[3];
        if (!(givePrevFrame <= giveFrame)) {
            if (!(giveEndFrame <= givePrevFrame)) {
                if ((!(229.0f > givePrevFrame) || !(229.0f <= giveEndFrame)) && !(229.0f <= giveFrame)) goto L148;
            } else if (!(229.0f <= giveFrame)) {
                goto L148;
            }
        } else if (!(givePrevFrame < 229.0f) || !(giveFrame >= 229.0f)) {
            goto L148;
        }
        sPlayerMgr2->setItemLevel(0, 3);
        func_0051B89C(sMenuMgr);
        func_002919E8(sPlayerMgr2, true);
        mIsHideRequested = true;
        goto L150;
    L148:;
        if (mIsHideRequested) {
            mModel->setVisible(false);
            mIsHideRequested = false;
        }
    L150:;
        modelScale2 = mModelScale;
        mScale.x = modelScale2;
        mScale.y = modelScale2;
        mScale.z = modelScale2;
        return;
    case 3:
        if (!sMenuMgr->isGetItemMessageClosed()) return;
        mTimer.mDuration = 0x1E;
        mTimer.mRate = 0.033333335f;
        mTimer.mTime = 0;
        func_002919E8(sPlayerMgr2, false);
        sPlayerMgr2->startWait();
        sMenuMgr->showNewItem(0);
        func_0051B480(sMenuMgr);
        if (sPlayerMgr->addLife(0x50, 1)) sMapMgr->setFlag(5, 0, true);
        break;
    case 4:
        time = mTimer.mTime;
        if (mTimer.mDuration > time) goto L27;
        if (!mCameraEvent->requestEnd(sCameraParams[15].mEndFrames)) return;
        sMapMgr->setFlag(6, 0, true);
        mTimer.mDuration = 0x3C;
        mTimer.mRate = 0.016666668f;
        mTimer.mTime = 0;
        break;
    case 5:
        camera = sCameraMgr->mCamera;
        if (camera && camera->mBlendFrames >= 0) return;
        nextStep = 6;
        mIsWaitRequested = true;
        goto L1A5;
    case 6:
        time = mTimer.mTime;
        if (time < mTimer.mDuration) goto L27;
        setFlag(0, true);
        sSoundMgr->playBgmAfterEvent((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(data_0070F520), 5);
        sSoundMgr->addKeptCourse(cCourse_FieldLight);
        mDemoStep++;
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
        return;
    default:
        return;
    }
    mDemoStep++;
    return;
L1A5:;
    mDemoStep = nextStep;
    return;
L27:;
    mTimer.mTime = (s32)time + 1;
}

// Grows back to one and a half times its size.
void ObjGtEvSwordB::executeScaleUp()
{
    u32 time = mScaleTimer.mTime;
    u32 duration = mScaleTimer.mDuration;
    if (time < duration) {
        s32 framesLeft = duration - time;
        if (framesLeft <= 1) framesLeft = 1;
        f32 modelScale = mModelScale;
        f32 scale = modelScale + (1.5f - modelScale) * (1.0f / (f32)framesLeft);
        mModelScale = scale;
        u32 time2 = mScaleTimer.mTime;
        if (time2 < mScaleTimer.mDuration) mScaleTimer.mTime = (s32)time2 + 1;
        mScale.x = scale;
        mScale.y = scale;
        mScale.z = scale;
    }
}

void ObjGtEvSwordB::enterWait()
{

}

void ObjGtEvSwordB::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void ObjGtEvSwordB::updateModel()
{
    sead::Vector3f vector;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    vector = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &vector);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
}

void ObjGtEvSwordB::enterGetDemo()
{
    sead::Vector3f pendantPosition;
    sead::Vector3f playerPosition;
    f32 x;
    f32 y;
    f32 z;
    mTimer.mDuration = 0x12C;
    mTimer.mRate = 0.0033333334f;
    mTimer.mTime = 0;
    mDemoStep = 0;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    playerPosition.x = mPosition.x;
    playerPosition.y = mPosition.y + 0.05f;
    playerPosition.z = mPosition.z + -0.73f;
    if (sPlayerMgr2) sPlayerMgr2->setDemoPosition(&playerPosition, mAngle);
    sSoundMgr->pauseBgmForFanfare();
    sMapMgr->setFlag(1, 0, true);
    f32 offsetX = -2.0f;
    s32 delay = 0x3C;
    for (s32 i = 0; i != 3; i++) {
        Actor* pendantBase = sActorMgr->mTable.findById(mPendantIds[i]);
        if (pendantBase) {
            Actor* pendant = (Actor*)pendantBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)ObjPendant::getRuntimeTypeInfoStatic());
            if (pendant) pendant = pendantBase;
            if (pendant) {
                f32 x15 = playerPosition.x;
                y = playerPosition.y;
                z = playerPosition.z;
                pendantPosition.x = x15;
                pendantPosition.y = y;
                pendantPosition.z = z;
                pendantPosition.y = y + 3.0f;
                f32 x16 = x15 + offsetX;
                offsetX += 2.0f;
                pendantPosition.x = x16;
                pendantPosition.z = z + -1.0f;
                ((ObjPendant*)pendant)->startDemoAppear(&pendantPosition, delay, -i * 0x14 + 0xB4);
                delay += 0x14;
            }
        }
    }
}

void ObjGtEvSwordB::onEventCalc(Event* event)
{
    sead::Vector3f lookAt;
    if (mIsPulled) {
        f32 distance = func_00115C54(&lookAt, Actor::getPlayerPosition(), (void*)data_00708FE4);
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&lookAt, &sCameraParams[30], false)) {
            for (s32 i = 0; i != 3; i++) {
                s32 pendantId = mPendantIds[i];
                if (pendantId != 0) mCameraEvent->addActiveActor(pendantId);
            }
            mIsPulled = false;
            mStateMachine.change(cState_GetDemo);
        }
    }
    if (mIsWaitRequested) {
        mWaitEvent->request(0x3C);
        mIsWaitRequested = false;
    }
}

void ObjGtEvSwordB::executeWait()
{

}

ObjGtEvSwordB::ObjGtEvSwordB(ActorParam* param)
    : InteractActor(param), mBody(new CollisionBody())
{
    s32 b34;
    f32 x;
    f32 y;
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mScale.x = 1.5f;
    mScale.y = 1.5f;
    mScale.z = 1.5f;
    mIsPulled = false;
    mIsHideRequested = false;
    mIsWaitRequested = false;
    mIsHidden = false;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mScaleTimer.mDuration = 0xE5;
    mScaleTimer.mTime = 0;
    mScaleTimer.mRate = 1.0f;
    mDemoStep = 0;
    mModelScale = 1.5f;
    mCameraEvent = new CameraEvent("\203\175\203\130\203\136\201\133\203\134\201\133\203\150\224\262\202\255" /* マスターソード抜く */, mId, 8, true);
    mWaitEvent = new WaitEvent(mId, 8);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPendantIds, (void*)&constructActorHandle, 4, 3);
    mModel = createModel(0, 0, 0, true, 0, 0);
    if ((u16)mArgs[0] == 1) {
        mIsHidden = true;
        mModel->setVisible(false);
    }
    CollisionShape* collisionShape = createShape(1);
    collisionShape->mAttribute = 0xE0;
    mBody->mShape = collisionShape;
    b34 = mId;
    mBody->setOwner(&b34);
    mBody->mShape->mAttribute = 4;
    mBody->update();
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mBody, 2);
    mAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; i < 3; i++) {
        mAnimator->loadResource_00169688(i, sObjGtEvSwordBAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjGtEvSwordB::enterWait, &ObjGtEvSwordB::executeWait, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &ObjGtEvSwordB::enterGetDemo, &ObjGtEvSwordB::executeGetDemo, NULL);
    mStateMachine.registerState(cState_ScaleUp, "cState_ScaleUp", NULL, &ObjGtEvSwordB::executeScaleUp, NULL);
    mStateMachine.change(cState_Wait);
    if (!mIsHidden) {
        createInteractShape(0);
        registerInteractCollider();
        CollisionShape* interactShape = mInteractShape;
        y = interactShape->mPosition.y;
        f32 x53 = interactShape->mPosition.z + -0.5f;
        interactShape->mPosition.x = interactShape->mPosition.x;
        interactShape->mPosition.y = y;
        interactShape->mPosition.z = x53;
    }
    updateModel();
    registerEventReceiver();
    spawnPendants();
}

ObjGtEvSwordB::~ObjGtEvSwordB()
{

}

PlayerStateMgr* func_002919E8(PlayerMgr* a0, bool a1)
{
    PlayerStateMgr* stateMgr = a0->mStateMgr;
    stateMgr->setGettingSword(a1);
    return stateMgr;
}

bool PlayerMgr::startPullSword(bool holdsSword)
{
    return mStateMgr->startPullSword(holdsSword);
}

void PlayerMgr::startWait()
{
    mStateMgr->startWait();
}

bool PlayerStateMgr::startWait()
{
    mCurrentState->changeState(cPlayerState_Wait);
    return true;
}

void PlayerMgr::requestRoomChangeEvent()
{
    mStateMgr->requestRoomChangeEvent();
}

void PlayerStateMgr::requestRoomChangeEvent()
{
    if (!canLeave(false)) return;
    sEventMgr->request(mRoomChangeEvent, false);
}

void PlayerMgr::startItemGetB()
{
    mStateMgr->startItemGetB();
}

bool PlayerStateMgr::startItemGetB()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_ItemGetB;
        arg->mHoldsSword = false;
    }
    return true;
}

bool PlayerMgr::startCatchInsect(BottleContent content, s32 insectId)
{
    return mStateMgr->startCatchInsect(content, insectId);
}

bool PlayerStateMgr::startCatchInsect(BottleContent content, s32 insectId)
{
    s32 label[3];
    s32 v = 6;
    if (content != v) v = 7;
    if (content == v || content == cBottleContent_Fairy || content == cBottleContent_AppleRed || content == cBottleContent_AppleGreen || content == cBottleContent_Heart) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
            if (mPlayer->isDead() || bits(mPlayer->mWallInfo.mScale) != 0x3F800000 || (sPlayerStateInfos[mState].mFlags & 0x2000) == 0 || !sEventMgr->isUnused(mCatchInsectEvent)) return false;
            BottleContent* p = &mCatchInsectEvent->mContent;
            *p = content;
            p[1] = (BottleContent)insectId;
            CatchInsectEvent* catchInsectEvent = mCatchInsectEvent;
            new (((sead::SafeString*)label)) sead::SafeString("CatchInsect");
            if (!catchInsectEvent->requestFlow((*(sead::SafeString*)label), false)) return false;
            if ((u16)mState == 0x9D) field<u8>(mCurrentState, 0x141) = 1;
        }
        return true;
    }
    return false;
}

void PlayerMgr::setDemoPosition(sead::Vector3f* position, s32 angle)
{
    mStateMgr->setDemoPosition(position, angle);
}

void MainSystemBase::showNewItem(s32 item)
{
    mItemMenu->showNewItem(item);
    if (item == 0xF && (u8)mStateMachine.mState == 0) mStepMachine.change(2);
}

void func_0051B480(MenuMgr* a0)
{
    MainSystemBase* mainSystemBase = a0->mMainSystemBase;
    if (mainSystemBase) mainSystemBase->unk19E = 0;
}

void MenuMgr::showNewItem(s32 item)
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->showNewItem(item);
}

void MenuMgr::showMiniGameText(s32 kind)
{
    MiniGameText* miniGameText = mMiniGameText;
    if (!miniGameText) return;
    miniGameText->show(kind);
}

void func_0051B89C(MenuMgr* a0)
{
    MainSystemBase* mainSystemBase = a0->mMainSystemBase;
    if (mainSystemBase) mainSystemBase->unk19E = 1;
}

s32 ObjGtEvSwordB::getAction(ActionInfo* info)
{
    info->mItemId = 0x1C;
    return 0x12;
}
