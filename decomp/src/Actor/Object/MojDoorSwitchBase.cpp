#include "Actor/Object/MojDoorSwitchBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojDoorSwitchBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/Event.hpp"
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
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

void SwitchDoorBase::placePushShape(f32 offsetZ)
{
    f32 positionX = mPosition.x;
    f32 positionY = mPosition.y;
    f32 positionZ = mPosition.z;
    f32 centerY = getShapeHalfSize(0, 1) + positionY;
    sead::Vector3f* shapePosition = &mPushShape->mPosition;
    shapePosition->x = positionX;
    shapePosition->y = centerY;
    shapePosition->z = positionZ - offsetZ;
    mPushShape->update();
}

void MojDoorSwitchBase::executeOpenStay()
{
    if (!mIsCloseEventDone) {
        s32 eventKind = (u8)(u16)mArgs[1];
        if (eventKind == 2 || eventKind == 3 || eventKind == 5 || eventKind == 6) {
            if (!mIsOpenRequested) return;
            mStateMachine.change(cState_Close);
            requestPartners();
            mIsOpenRequested = false;
            mIsCloseEventDone = true;
            return;
        }
    }
    if (mCloseEventDoorId == 0) {
        if ((u16)mArgs[2] == 0) {
            if (!isFlagOn(0)) return;
        } else if (isFlagOn(1)) {
            return;
        }
        mStateMachine.change(cState_Close);
        return;
    }
    if (mIsOpenRequested) {
        mStateMachine.change(cState_Close);
        mIsOpenRequested = false;
        mIsCloseEventDone = true;
    }
}

void MojDoorSwitchBase::executeTurnBack()
{
    if ((s32)mStateMachine.mTimer == 16) sPlayerMgr->turnBack();
    if (isAnimEnd()) {
        updateCollisionBody();
        mStateMachine.change(cState_CloseStay);
        mHasClosed = true;
    }
}

void DoorBase::setStillPose(bool isOpen)
{
    if (!isOpen) {
        playAnim(0);
        playSubAnim(0);
        setAnimSpeed(0.0f);
        setSubAnimSpeed(0.0f);
    } else {
        playAnim(1);
        playSubAnim(1);
        setAnimSpeed(0.0f);
        setSubAnimSpeed(0.0f);
    }
    updateAnim();
    updateSubAnim();
}

void MojDoorSwitchBase::executeCloseStay()
{
    if (!mIsOpenEventDone) {
        s32 eventKind = (u8)(u16)mArgs[1];
        if (eventKind == 1 || eventKind == 3 || eventKind == 4 || eventKind == 6) {
            if (!mIsOpenRequested) return;
            mStateMachine.change(cState_Open);
            requestPartners();
            mIsOpenRequested = false;
            mIsOpenEventDone = true;
            return;
        }
    }
    if (mOpenEventDoorId == 0) {
        if (isFlagOn(1)) mStateMachine.change(cState_Open);
    } else if (mIsOpenRequested) {
        mStateMachine.change(cState_Open);
        mIsOpenRequested = false;
        mIsOpenEventDone = true;
    }
}

void MojDoorSwitchBase::exitClose(s32 next)
{
    mIsOpenSoundOn = false;
}

void MojDoorSwitchBase::enterClose()
{
    mIsOpened = false;
    if (!mIsFollower && (u8)mStateMachine.mPrevState != cState_WaitClosed) mIsEventRequested = true;
    playAnim(1);
    playSubAnim(1);
    setAnimSpeed(1.0f);
    setSubAnimSpeed(1.0f);
    s32 frames = toUInt(getAnimEndFrame());
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mModel->setVisible(true);
    s16 eventKind = mArgs[1];
    if (eventKind != 5 && eventKind != 6) mCloseEventDoorId = 0;
}

void MojDoorSwitchBase::executeWaitClosed()
{
    if (mIsOpenRequested) {
        mStateMachine.change(cState_Close);
        mIsOpenRequested = false;
        mIsCloseEventDone = true;
        s16 args = mArgs[1];
        if (args != 5 && args != 6) mCloseEventDoorId = 0;
    }
}

void MojDoorSwitchBase::executeWaitOpened()
{
    if (mIsOpenRequested) {
        mStateMachine.change(cState_Open);
        mIsOpenRequested = false;
        mIsOpenEventDone = true;
        s16 args = mArgs[1];
        if (args != 4 && args != 6) mOpenEventDoorId = 0;
    }
}

void MojDoorSwitchBase::enterOpenStay()
{
    mModel->setVisible(false);
    updateCollisionBody();
    if (!mIsCloseEventDone) {
        s32 waitKind = toInt(mFloatArg);
        if (waitKind == 2 || waitKind == 3) mStateMachine.change(cState_WaitClosed);
    }
}

void MojDoorSwitchBase::enterTurnBack()
{

}

void MojDoorSwitchBase::onEventCalc(Event* event)
{
    if (mIsEventRequested) {
        addPartnersToEvent();
        if (!mIsOpened) {
            if (!mIsEventLong) {
                if (!requestEvent(0x14)) return;
            } else if (!requestEvent(0x5A)) {
                return;
            }
        } else if (!requestEvent(0x28)) {
            return;
        }
        mIsEventRequested = false;
    }
}

void MojDoorSwitchBase::enterCloseStay()
{
    if (mIsOpenEventDone) return;
    s32 waitKind = toInt(mFloatArg);
    if (waitKind != 1 && waitKind != 3) return;
    mStateMachine.change(cState_WaitOpened);
}

void MojDoorSwitchBase::enterWaitClosed()
{

}

void MojDoorSwitchBase::enterWaitOpened()
{

}

bool MojDoorSwitchBase::isInRange()
{
    bool isDoorInRange = DoorBase::isInRange();
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 2) mModel->setVisible(isDoorInRange);
    return true;
}

void MojDoorSwitchBase::selectEventDoors()
{
    for (s32 i = 0; i != 4; i++) {
        s32 partnerIds = mPartnerIds[i];
        if (partnerIds != 0) {
            Actor* actor = sActorMgr->mTable.findById(partnerIds);
            s16 args = actor->mArgs[1];
            if (args == 1 || args == 4) {
                mOpenEventDoorId = mPartnerIds[i];
            } else if (args == 2 || args == 5) {
                mCloseEventDoorId = mPartnerIds[i];
            } else if (args == 3 || args == 6) {
                mOpenEventDoorId = mPartnerIds[i];
                mCloseEventDoorId = mPartnerIds[i];
            }
        }
    }
    s16 args2 = mArgs[1];
    if (args2 == 1 || args2 == 4) {
        mOpenEventDoorId = mId;
        return;
    }
    if (args2 == 2 || args2 == 5) {
        mCloseEventDoorId = mId;
    } else if (args2 == 3 || args2 == 6) {
        s32 id = mId;
        mOpenEventDoorId = id;
        mCloseEventDoorId = id;
    }
}

void MojDoorSwitchBase::findPartners(s32 actorId)
{
    s32 room = sMapMgr->getRoomAt(&mStartPosition);
    s32 v2 = (u16)mArgs[2];
    s32 v3 = 1;
    s32 i = 0;
    if (v2 != v3) {
        v2 = mIsOpened;
        v3 = 0;
    }
    s32 flagNum = v2 == v3 ? mFlagNums[1] : mFlagNums[0];
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** it = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != it) {
        ActorBase* other = *it;
        s32 otherFlagNum = (u16)other->mArgs[2] == 1 || !mIsOpened ? other->mFlagNums[1] : other->mFlagNums[0];
        if (otherFlagNum == flagNum && mId != (*it)->mId && sMapMgr->getRoomAt(&(*it)->mStartPosition) == room && i != 4) {
            s32* partner = &mPartnerIds[i];
            i++;
            *partner = (*it)->mId;
        }
        it = sActorMgr->findNextActor(actorId, &it[1]);
    }
    selectEventDoors();
}

void MojDoorSwitchBase::addPartnersToEvent()
{
    if (!mIsFollower) {
        for (s32 i = 0; i != 4; i++) {
            s32 partnerIds = mPartnerIds[i];
            if (partnerIds != 0) {
                Actor* actor = sActorMgr->mTable.findById(partnerIds);
                mOpenEvent->addActiveActor(mPartnerIds[i]);
                if ((u16)actor->mArgs[0] == 1) mIsEventLong = true;
            }
        }
        if ((u16)mArgs[0] == 1) mIsEventLong = true;
    }
}

void MojDoorSwitchBase::requestPartners()
{
    for (s32 i = 0; i != 4; i++) {
        s32 partnerIds = mPartnerIds[i];
        if (partnerIds != 0) {
            Actor* actor = sActorMgr->mTable.findById(partnerIds);
            actor = sead::DynamicCast<MojDoorSwitchBase>(actor);
            field<u8>(actor, 0x4BD) = 1;
        }
    }
}

void MojDoorSwitchBase::makePartnersFollowers()
{
    if (mIsFollower) return;
    for (s32 i = 0; i != 4; i++) {
        s32 partnerIds = mPartnerIds[i];
        if (partnerIds != 0) {
            Actor* actor = sActorMgr->mTable.findById(partnerIds);
            actor = sead::DynamicCast<MojDoorSwitchBase>(actor);
            field<u8>(actor, 0x4BC) = 1;
        }
    }
}

void MojDoorSwitchBase::executeOpen()
{
    if (!mIsOpenSoundOn) {
        playSE(sead::SafeString("SE_Door_OPEN"), NULL);
        mIsOpenSoundOn = true;
    }
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mHasOpened = true;
        s16 args = mArgs[1];
        if (args != 4 && args != 6) mOpenEventDoorId = 0;
        s16 args2 = mArgs[2];
        if (args2 == 1) {
            mStateMachine.change(cState_OpenStay);
            mIsOpened = false;
            return;
        }
        if (args2 != 2) ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

MojDoorSwitchBase::MojDoorSwitchBase(ActorParam* param)
    : SwitchDoorBase(param)
{
    sead::Matrix33f matrix2;
    s32 b60;
    sead::Matrix33f matrix;
    f32 x;
    s32 v10;
    s32 bufferSize;
    s32 v17;
    s32 v19;
    s32 v22;
    s32 v23;
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartnerIds, (void*)&constructActorHandle, 4, 4);
    mOpenEventDoorId = 0;
    mCloseEventDoorId = 0;
    mIsEventRequested = false;
    mIsOpenSoundOn = false;
    mIsOpenEventDone = false;
    mIsCloseEventDone = false;
    mHasPartners = false;
    mIsEventLong = false;
    bool v2 = param->isEraseFlagOn();
    if (v2) {
        mIsDead = true;
        ((ActorParam*)&mParamProfile)->markRemoved();
        return;
    }
    if (!mIsDead) {
        updateModelMatrix();
        CollisionBody* p2 = new CollisionBody();
        mCollisionBody = p2;
        if (p2) {
            sead::FixedSafeString<64> string;
            s32 actorId = getActorId();
            const char* stringTop = string.mStringTop;
            s32 v7 = actorId;
            s32 v8 = cActorId_MojDoorSwitch;
            s32 v9 = (s32)(v7 == v8 ? (void*)"Actor/DoorSwitch.kcl" : (void*)"Actor/DoorSwitchGanon.kcl");
            if (v7 != v8) {
                v10 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v9))->calcLength();
                bufferSize = string.mBufferSize;
                if (bufferSize > v10) goto L79;
            } else {
                v10 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v9))->calcLength();
                bufferSize = string.mBufferSize;
                if (bufferSize > v10) goto L79;
            }
            v10 = bufferSize - 1;
        L79:;
            memcpy((void*)stringTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v9))->cstr(), v10);
            ((char*)stringTop)[v10] = 0;
            mCollisionBody->loadModel(string);
            matrix2.m[0][0] = 1.0f;
            matrix2.m[0][1] = 0.0f;
            matrix2.m[0][2] = 0.0f;
            matrix2.m[1][0] = 0.0f;
            matrix2.m[1][1] = 1.0f;
            matrix2.m[1][2] = 0.0f;
            matrix2.m[2][0] = 0.0f;
            matrix2.m[2][1] = 0.0f;
            matrix2.m[2][2] = 1.0f;
            makeRotationXYZ(&matrix, 0, mAngle, 0);
            multiplyMatrix(&matrix2, &matrix2, &matrix);
            CollisionModel* model = mCollisionBody->mModel;
            f32 x29 = matrix2.m[0][0] - model->mRotation.m[0][0];
            if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                f32 x30 = matrix2.m[0][1] - model->mRotation.m[0][1];
                if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                    f32 x31 = matrix2.m[0][2] - model->mRotation.m[0][2];
                    if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                        f32 x32 = matrix2.m[1][0] - model->mRotation.m[1][0];
                        if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                            f32 x33 = matrix2.m[1][1] - model->mRotation.m[1][1];
                            if (-1.1920929e-7f <= x33 && x33 <= 1.1920929e-7f) {
                                f32 x34 = matrix2.m[1][2] - model->mRotation.m[1][2];
                                if (-1.1920929e-7f <= x34 && x34 <= 1.1920929e-7f) {
                                    f32 x35 = matrix2.m[2][0] - model->mRotation.m[2][0];
                                    if (-1.1920929e-7f <= x35 && x35 <= 1.1920929e-7f) {
                                        f32 x36 = matrix2.m[2][1] - model->mRotation.m[2][1];
                                        if (-1.1920929e-7f <= x36 && x36 <= 1.1920929e-7f) {
                                            f32 x37 = matrix2.m[2][2] - model->mRotation.m[2][2];
                                            if (-1.1920929e-7f <= x37 && x37 <= 1.1920929e-7f) {
                                                v17 = 1;
                                                goto LF0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            v17 = 0;
        LF0:;
            if ((v17 ^ 1) != 0) {
                s32 v18 = model->mFlags | 8;
                model->mFlags = v18;
                if (bits(matrix2.m[0][0]) == 0x3F800000 && matrix2.m[0][1] == 0.0f && matrix2.m[0][2] == 0.0f && matrix2.m[1][0] == 0.0f && bits(matrix2.m[1][1]) == 0x3F800000 && matrix2.m[1][2] == 0.0f && matrix2.m[2][0] == 0.0f && matrix2.m[2][1] == 0.0f && bits(matrix2.m[2][2]) == 0x3F800000) {
                    v19 = v18 & ~4;
                    model->mRotation.m[0][0] = 1.0f;
                    model->mRotation.m[0][1] = 0.0f;
                    model->mRotation.m[0][2] = 0.0f;
                    model->mRotation.m[1][0] = 0.0f;
                    model->mRotation.m[1][1] = 1.0f;
                    model->mRotation.m[1][2] = 0.0f;
                    model->mRotation.m[2][0] = 0.0f;
                    model->mRotation.m[2][1] = 0.0f;
                    model->mRotation.m[2][2] = 1.0f;
                } else {
                    copyMatrix(&model->mRotation, &matrix2);
                    v19 = model->mFlags | 4;
                }
                model->mFlags = v19;
            }
            mCollisionBody->mModel->setPosition(&mPosition);
            CollisionModel* model2 = mCollisionBody->mModel;
            f32 x42 = param->mScale.x - model2->mScale.x;
            if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
                f32 x43 = param->mScale.y - model2->mScale.y;
                if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                    f32 x44 = param->mScale.z - model2->mScale.z;
                    if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                        v22 = 1;
                        goto L150;
                    }
                }
            }
            v22 = 0;
        L150:;
            if ((v22 ^ 1) != 0) {
                model2->mFlags |= 8;
                f32 x45 = param->mScale.x;
                f32 x46 = x45 - sead::Vector3f::ones.x;
                if (-1.1920929e-7f <= x46 && x46 <= 1.1920929e-7f) {
                    f32 x47 = param->mScale.y - flt((s32)data_007A9258);
                    if (-1.1920929e-7f <= x47 && x47 <= 1.1920929e-7f) {
                        f32 x48 = param->mScale.z - flt((s32)data_007A925C);
                        if (-1.1920929e-7f <= x48 && x48 <= 1.1920929e-7f) {
                            model2->mScale.x = sead::Vector3f::ones.x;
                            model2->mScale.y = flt((s32)data_007A9258);
                            model2->mScale.z = flt((s32)data_007A925C);
                            v23 = model2->mFlags & ~2;
                            goto L18B;
                        }
                    }
                }
                model2->mScale.x = x45;
                model2->mScale.y = param->mScale.y;
                model2->mScale.z = param->mScale.z;
                v23 = model2->mFlags | 2;
            L18B:;
                model2->mFlags = v23;
            }
            b60 = mId;
            mCollisionBody->setOwner(&b60);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        initAnimator(2);
        for (s32 i = 0; i < 2; i++) {
            setAnimResource(i, sMojDoorSwitchAnimNames[i]);
        }
        startAnimator();
        initSubAnimator(2);
        for (s32 j = 0; j < 2; j++) {
            setSubAnimResource(j, sMojDoorSwitchMaterialAnimNames[j]);
        }
        startSubAnimator();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 7;
        mStateMachine.initialize(this, 7);
        mStateMachine.registerState(cState_OpenStay, "cState_OpenStay", &MojDoorSwitchBase::enterOpenStay, &MojDoorSwitchBase::executeOpenStay, NULL);
        mStateMachine.registerState(cState_WaitClosed, "cState_WaitClosed", &MojDoorSwitchBase::enterWaitClosed, &MojDoorSwitchBase::executeWaitClosed, NULL);
        mStateMachine.registerState(cState_Close, "cState_Close", &MojDoorSwitchBase::enterClose, &MojDoorSwitchBase::executeClose, &MojDoorSwitchBase::exitClose);
        mStateMachine.registerState(cState_TurnBack, "cState_TurnBack", &MojDoorSwitchBase::enterTurnBack, &MojDoorSwitchBase::executeTurnBack, NULL);
        mStateMachine.registerState(cState_CloseStay, "cState_CloseStay", &MojDoorSwitchBase::enterCloseStay, &MojDoorSwitchBase::executeCloseStay, NULL);
        mStateMachine.registerState(cState_WaitOpened, "cState_WaitOpened", &MojDoorSwitchBase::enterWaitOpened, &MojDoorSwitchBase::executeWaitOpened, NULL);
        mStateMachine.registerState(cState_Open, "cState_Open", &MojDoorSwitchBase::enterOpen, &MojDoorSwitchBase::executeOpen, &MojDoorSwitchBase::exitOpen);
        if ((u16)mArgs[3] == 0) {
            bool v42 = isFlagOn(1);
            if (!v42) {
                mIsOpened = false;
                setFlag(0, true);
                setStillPose(false);
                mStateMachine.change(cState_CloseStay);
                goto L2A4;
            }
        } else {
            bool v50 = isFlagOn(0);
            if (v50) {
                s16 args = mArgs[0];
                if (args == 0 || args == 2) {
                    mIsOpened = false;
                    setStillPose(false);
                    mStateMachine.change(cState_CloseStay);
                    goto L2A4;
                }
            }
        }
        mIsOpened = true;
        setStillPose(true);
        mStateMachine.change(cState_OpenStay);
    L2A4:;
        updateModelMatrix();
        placePushShape(-0.1f);
        registerEventReceiver();
        u32 flags = mFlags;
        mFlags = (u16)mArgs[0] == 2 ? (s32)(flags | 2) : (s32)(flags | 4);
    }
}
