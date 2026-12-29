#include "Actor/Object/MojDoorHolocaust.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays20.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern u8 data_0070971C[];

void SoundMgr::startDoorBattleBgm(s32 kind)
{
    mBgmMgr->startDoorBattle(kind);
}

void SoundMgr::endDoorBattleBgm()
{
    mBgmMgr->endDoorBattle();
}

void MojDoorHolocaust::executeOpenStay()
{
    if (!isFlagOn(0)) return;
    mIsOpened = false;
    updateCollisionBody();
    if (!mIsCloseEventWanted) mIsEventWanted = true;
    mStateMachine.change(cState_Close);
    sSoundMgr->startDoorBattleBgm(mBgmKind);
}

void MojDoorHolocaust::executeTurnBack()
{
    if ((s32)mStateMachine.mTimer == 16 && mStartsOpen && (u16)mArgs[3] != 1) sPlayerMgr->turnBack();
    if (isAnimEnd()) {
        mHasClosed = true;
        mStateMachine.change(cState_CloseStay);
    }
}

void MojDoorHolocaust::executeCloseStay()
{
    if (!sPlayerMgr->isTurningBack()) sPlayerMgr->setFightStance(true);
    if ((u16)mArgs[1] == 1) {
        if (mIsOpenRequested) {
            mStateMachine.change(cState_Open);
            for (s32 i = 0; i != 4; i++) {
                s32 doorId = mOtherDoorIds[i];
                if (doorId != 0) {
                    Actor* door = sActorMgr->mTable.findById(doorId);
                    door = sead::DynamicCast<MojDoorHolocaust>(door);
                    if (door) field<u8>(door, 0x4BD) = 1;
                }
            }
            mIsOpenRequested = false;
            mIsOpenedByRequest = true;
            sSoundMgr->endDoorBattleBgm();
        }
    } else if (mLeaderId == 0) {
        if (isFlagOn(1)) {
            mStateMachine.change(cState_Open);
            sSoundMgr->endDoorBattleBgm();
        }
    } else if (mIsOpenRequested) {
        mStateMachine.change(cState_Open);
        mIsOpenRequested = false;
        mIsOpenedByRequest = true;
        sSoundMgr->endDoorBattleBgm();
    }
}

void MojDoorHolocaust::executeWaitOpened()
{
    if (!mIsOpenRequested) return;
    mStateMachine.change(cState_Open);
    mIsOpenRequested = false;
    sSoundMgr->endDoorBattleBgm();
}

void MojDoorHolocaust::enterOpenStay()
{

}

void MojDoorHolocaust::onEventCalc(Event* event)
{
    sead::Vector3f cameraPosition;
    if (!mHasFoundOtherDoors) {
        findOtherDoors();
        addOtherDoorsToEvents();
        makeOtherDoorsFollow();
        mHasFoundOtherDoors = true;
    }
    if (!mIsCloseEventWanted) {
        Event* current = sEventMgr->mCurrent;
        if (current) {
            RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
            if (roomChangeEvent && isFlagOn(0)) {
                mIsEventWanted = true;
                mIsOpened = false;
                mIsCloseEventWanted = true;
            }
        }
    }
    if (mIsEventWanted) {
        if (mIsFollower) {
            mIsFollower = false;
            mIsEventWanted = false;
        } else {
            addOtherDoorsToEvents();
            if (!mIsOpened) {
                if ((u16)mArgs[3] == 1) {
                    cameraPosition = mPosition;
                    f32 x9 = func_00115C54(&cameraPosition, &cameraPosition, (void*)data_0070971C);
                    CameraEvent* cameraEvent = mCameraEvent;
                    if (cameraEvent->requestWithCamera(&cameraPosition, &sCameraParams[72], false)) {
                        mIsEventWanted = false;
                        mIsCameraRunning = true;
                    }
                    return;
                }
                if (!mStartsOpen) {
                    if (!requestEvent(0x2D)) return;
                } else if (!requestEvent(0x5A)) {
                    return;
                }
            } else if (!requestEvent(0x28)) {
                return;
            }
            mIsEventWanted = false;
        }
    }
}

void MojDoorHolocaust::exitCloseStay(s32 next)
{

}

void MojDoorHolocaust::enterCloseStay()
{
    if (toInt(mFloatArg) != 1) return;
    mStateMachine.change(cState_WaitOpened);
}

void MojDoorHolocaust::enterWaitOpened()
{

}

bool MojDoorHolocaust::isInRange()
{
    bool isVisible = DoorBase::isInRange();
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 2 && state != 1) mModel->setVisible(isVisible);
    return true;
}

void MojDoorHolocaust::findOtherDoors()
{
    s32 ownRoom = sMapMgr->getRoomAt(&mStartPosition);
    u16 closeFlag = mFlagNums[0];
    ActorMgr* actorMgr = sActorMgr;
    s32 doorNum = 0;
    ActorBase** door = actorMgr->findNextActor(cActorId_MojDoorHolocaust, actorMgr->mTable.mActors);
    while (sActorMgr->mTable.mEnd != door) {
        if ((*door)->mFlagNums[0] == closeFlag && mId != (*door)->mId && sMapMgr->getRoomAt(&(*door)->mStartPosition) == ownRoom && doorNum != 4) {
            s32 id = (*door)->mId;
            mOtherDoorIds[doorNum] = id;
            doorNum++;
            if ((u16)(*door)->mArgs[1] == 1) mLeaderId = id;
        }
        door = sActorMgr->findNextActor(cActorId_MojDoorHolocaust, &door[1]);
    }
    if ((u16)mArgs[1] == 1) mLeaderId = mId;
}

void MojDoorHolocaust::addOtherDoorsToEvents()
{
    if (!mIsFollower) {
        for (s32 i = 0; i != 4; i++) {
            s32 doorId = mOtherDoorIds[i];
            if (doorId != 0) {
                sActorMgr->mTable.findById(doorId);
                mOpenEvent->addActiveActor(mOtherDoorIds[i]);
                mCameraEvent->addActiveActor(mOtherDoorIds[i]);
            }
        }
    }
}

void MojDoorHolocaust::makeOtherDoorsFollow()
{
    if (mIsFollower) return;
    for (s32 i = 0; i != 4; i++) {
        s32 doorId = mOtherDoorIds[i];
        if (doorId != 0) {
            Actor* door = sActorMgr->mTable.findById(doorId);
            door = sead::DynamicCast<MojDoorHolocaust>(door);
            if (!door) break;
            field<u8>(door, 0x4BC) = 1;
        }
    }
}

void MojDoorHolocaust::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateAnims();
    mModel->updateMatrix();
    if (mIsCameraRunning) {
        u32 time = mCameraTimer.mTime;
        if (mCameraTimer.mDuration > time) {
            mCameraTimer.mTime = (s32)time + 1;
        } else {
            mCameraEvent->requestEnd(sCameraParams[72].mEndFrames);
            mIsCameraRunning = false;
        }
    }
}

void MojDoorHolocaust::executeOpen()
{
    if (!mIsOpenSoundPlayed) {
        playSE(sead::SafeString("SE_DoorHolocaust_OPEN"), NULL);
        mIsOpenSoundPlayed = true;
    }
    u32 time = mOpenTimer.mTime;
    if (time < mOpenTimer.mDuration) {
        mOpenTimer.mTime = (s32)time + 1;
    } else {
        mHasOpened = true;
        sPlayerMgr->setFightStance(false);
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

MojDoorHolocaust::MojDoorHolocaust(ActorParam* param)
    : SwitchDoorBase(param)
{
    s32 fileName[28];
    sead::Matrix33f turn;
    s32 ownerId;
    f32 x;
    s32 isSameRotation;
    s32 rotationFlags;
    s32 isSameScale;
    s32 scaleFlags;
    MojDoorHolocaust* mojDoorHolocaust;
    mStateMachine.mOwner = NULL;
    mOpenTimer.mTime = 0;
    mOpenTimer.mDuration = 0;
    mOpenTimer.mRate = 1.0f;
    mLeaderId = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mOtherDoorIds, (void*)&constructActorHandle, 4, 4);
    mBgmKind = (u16)param->mArgs[2];
    mCameraEvent = new CameraEvent("\203\215\203\105\203\211\203\213\203\122\203\215\203\126\203\101\203\200\221\123\226\305\203\126\203\203\203\142\203\136\201\133\203\103\203\170\203\223\203\147" /* ロウラルコロシアム全滅シャッターイベント */, mId, 3, true);
    mCameraTimer.mDuration = 0x5A;
    mCameraTimer.mTime = 0;
    mCameraTimer.mRate = 1.0f;
    mIsEventWanted = false;
    mIsOpenSoundPlayed = false;
    mIsOpenedByRequest = false;
    mHasFoundOtherDoors = false;
    mIsCloseEventWanted = false;
    mIsCameraRunning = false;
    mStartsOpen = false;
    if (mIsDead) {
        mojDoorHolocaust = this;
    } else {
        if (!isFlagOn(0)) {
            mStartsOpen = true;
        } else {
            mStartsOpen = false;
        }
        updateModelMatrix();
        CollisionBody* body = new CollisionBody();
        mCollisionBody = body;
        if (body) {
            field<s32>(fileName, 0x4) = (s32)fileName + 0xC;
            field<s32>(fileName, 0x8) = 64;
            field<u8>(fileName, 0x4B) = 0;
            field<u8>(fileName, 0xC) = 0;
            field<s32>(fileName, 0x0) = (s32)data_006F5C98;
            ((sead::BufferedSafeString*)fileName)->copy("Actor/DoorHolocaust.kcl");
            mCollisionBody->loadModel(*(sead::SafeString*)fileName);
            field<f32>(fileName, 0x4C) = 1.0f;
            field<f32>(fileName, 0x50) = 0.0f;
            field<f32>(fileName, 0x54) = 0.0f;
            field<f32>(fileName, 0x58) = 0.0f;
            field<f32>(fileName, 0x5C) = 1.0f;
            field<f32>(fileName, 0x60) = 0.0f;
            field<f32>(fileName, 0x64) = 0.0f;
            field<f32>(fileName, 0x68) = 0.0f;
            field<f32>(fileName, 0x6C) = 1.0f;
            makeRotationXYZ(&turn, 0, mAngle, 0);
            multiplyMatrix((sead::Matrix33f*)((s32)fileName + 0x4C), (sead::Matrix33f*)((s32)fileName + 0x4C), &turn);
            CollisionModel* model = mCollisionBody->mModel;
            f32 x29 = field<f32>(fileName, 0x4C) - model->mRotation.m[0][0];
            if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                f32 x30 = field<f32>(fileName, 0x50) - model->mRotation.m[0][1];
                if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                    f32 x31 = field<f32>(fileName, 0x54) - model->mRotation.m[0][2];
                    if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                        f32 x32 = field<f32>(fileName, 0x58) - model->mRotation.m[1][0];
                        if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                            f32 x33 = field<f32>(fileName, 0x5C) - model->mRotation.m[1][1];
                            if (-1.1920929e-7f <= x33 && x33 <= 1.1920929e-7f) {
                                f32 x34 = field<f32>(fileName, 0x60) - model->mRotation.m[1][2];
                                if (-1.1920929e-7f <= x34 && x34 <= 1.1920929e-7f) {
                                    f32 x35 = field<f32>(fileName, 0x64) - model->mRotation.m[2][0];
                                    if (-1.1920929e-7f <= x35 && x35 <= 1.1920929e-7f) {
                                        f32 x36 = field<f32>(fileName, 0x68) - model->mRotation.m[2][1];
                                        if (-1.1920929e-7f <= x36 && x36 <= 1.1920929e-7f) {
                                            f32 x37 = field<f32>(fileName, 0x6C) - model->mRotation.m[2][2];
                                            if (-1.1920929e-7f <= x37 && x37 <= 1.1920929e-7f) {
                                                isSameRotation = 1;
                                                goto LEB;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            isSameRotation = 0;
        LEB:;
            if ((isSameRotation ^ 1) != 0) {
                s32 changedFlags = model->mFlags | 8;
                model->mFlags = changedFlags;
                if (field<s32>(fileName, 0x4C) == 0x3F800000 && field<f32>(fileName, 0x50) == 0.0f && field<f32>(fileName, 0x54) == 0.0f && field<f32>(fileName, 0x58) == 0.0f && field<s32>(fileName, 0x5C) == 0x3F800000 && field<f32>(fileName, 0x60) == 0.0f && field<f32>(fileName, 0x64) == 0.0f && field<f32>(fileName, 0x68) == 0.0f && field<s32>(fileName, 0x6C) == 0x3F800000) {
                    model->mRotation.m[0][0] = 1.0f;
                    model->mRotation.m[0][1] = 0.0f;
                    model->mRotation.m[0][2] = 0.0f;
                    rotationFlags = changedFlags & ~4;
                    model->mRotation.m[1][0] = 0.0f;
                    model->mRotation.m[1][1] = 1.0f;
                    model->mRotation.m[1][2] = 0.0f;
                    model->mRotation.m[2][0] = 0.0f;
                    model->mRotation.m[2][1] = 0.0f;
                    model->mRotation.m[2][2] = 1.0f;
                } else {
                    copyMatrix(&model->mRotation, (sead::Matrix33f*)((s32)fileName + 0x4C));
                    rotationFlags = model->mFlags | 4;
                }
                model->mFlags = rotationFlags;
            }
            mCollisionBody->mModel->setPosition(&mPosition);
            CollisionModel* scaledModel = mCollisionBody->mModel;
            f32 x42 = param->mScale.x - scaledModel->mScale.x;
            if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
                f32 x43 = param->mScale.y - scaledModel->mScale.y;
                if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                    f32 x44 = param->mScale.z - scaledModel->mScale.z;
                    if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                        isSameScale = 1;
                        goto L14E;
                    }
                }
            }
            isSameScale = 0;
        L14E:;
            if ((isSameScale ^ 1) != 0) {
                scaledModel->mFlags |= 8;
                f32 x45 = param->mScale.x;
                f32 x46 = x45 - sead::Vector3f::ones.x;
                if (-1.1920929e-7f <= x46 && x46 <= 1.1920929e-7f) {
                    f32 x47 = param->mScale.y - flt((s32)data_007A9258);
                    if (-1.1920929e-7f <= x47 && x47 <= 1.1920929e-7f) {
                        f32 x48 = param->mScale.z - flt((s32)data_007A925C);
                        if (-1.1920929e-7f <= x48 && x48 <= 1.1920929e-7f) {
                            scaledModel->mScale.x = sead::Vector3f::ones.x;
                            scaledModel->mScale.y = flt((s32)data_007A9258);
                            scaledModel->mScale.z = flt((s32)data_007A925C);
                            scaleFlags = scaledModel->mFlags & ~2;
                            goto L189;
                        }
                    }
                }
                scaledModel->mScale.x = x45;
                scaledModel->mScale.y = param->mScale.y;
                scaledModel->mScale.z = param->mScale.z;
                scaleFlags = scaledModel->mFlags | 2;
            L189:;
                scaledModel->mFlags = scaleFlags;
            }
            ownerId = mId;
            mCollisionBody->setOwner(&ownerId);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        initAnimator(2);
        for (s32 i = 0; i < 2; i++) {
            setAnimResource(i, sMojDoorHolocaustAnimNames[i]);
        }
        startAnimator();
        playAnim(1);
        setAnimSpeed(0.0f);
        initSubAnimator(2);
        for (s32 j = 0; j < 2; j++) {
            setSubAnimResource(j, sMojDoorHolocaustMaterialAnimNames[j]);
        }
        startSubAnimator();
        playSubAnim(1);
        setSubAnimSpeed(0.0f);
        updateAnims();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_OpenStay, "cState_OpenStay", &MojDoorHolocaust::enterOpenStay, &MojDoorHolocaust::executeOpenStay, NULL);
        mStateMachine.registerState(cState_Close, "cState_Close", NULL, &MojDoorHolocaust::executeClose, NULL);
        mStateMachine.registerState(cState_TurnBack, "cState_TurnBack", NULL, &MojDoorHolocaust::executeTurnBack, NULL);
        mStateMachine.registerState(cState_CloseStay, "cState_CloseStay", &MojDoorHolocaust::enterCloseStay, &MojDoorHolocaust::executeCloseStay, &MojDoorHolocaust::exitCloseStay);
        mStateMachine.registerState(cState_WaitOpened, "cState_WaitOpened", &MojDoorHolocaust::enterWaitOpened, &MojDoorHolocaust::executeWaitOpened, NULL);
        mStateMachine.registerState(cState_Open, "cState_Open", &MojDoorHolocaust::enterOpen, &MojDoorHolocaust::executeOpen, NULL);
        mStateMachine.change(cState_OpenStay);
        mIsOpened = true;
        updateModelMatrix();
        mCollisionBody->mIsEnabled = false;
        registerEventReceiver();
        mFlags |= 4;
        mojDoorHolocaust = this;
    }
}

MojDoorHolocaust::~MojDoorHolocaust()
{

}

bool PlayerMgr::isTurningBack()
{
    return mStateMgr->isTurningBack();
}
