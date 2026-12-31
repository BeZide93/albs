#include "Actor/Npc/NpcMedium.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks2.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcMediumStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcSahasGirl.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPictureSahasPupil.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

EnemyMedium* findMedium()
{
    sMedium = NULL;
    sActorMgr->mTable.forEach((void*)&checkMedium, NULL);
    return sMedium;
}

bool hideMediums()
{
    sIsMediumFound = false;
    sActorMgr->mTable.forEach((void*)&hideMedium, NULL);
    return sIsMediumFound;
}

bool startMediums(f32 animFrame)
{
    sIsMediumFound = false;
    sMediumAnimFrame = animFrame;
    sActorMgr->mTable.forEach((void*)&startMedium, NULL);
    return sIsMediumFound;
}

void PlayerMgr::keepItemOut()
{
    mStateMgr->keepItemOut();
}

void ObjPictureZelda::playActionAnim(s32 action)
{
    s32 animRequest7[23];
    s32 animRequest6[23];
    s32 animRequest5[23];
    s32 animRequest4[23];
    s32 animRequest3[23];
    s32 animRequest2[23];
    s32 animRequest[23];
    unk4A3 = 0;
    switch (action - 0xA) {
    case 0:
        new (((AnimRequest*)animRequest)) AnimRequest(5, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest));
        break;
    case 1:
        new (((AnimRequest*)animRequest2)) AnimRequest(6, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest2));
        return;
    case 2:
        new (((AnimRequest*)animRequest3)) AnimRequest(5, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest3));
        unk4A3 = 1;
        return;
    case 3:
        new (((AnimRequest*)animRequest4)) AnimRequest(1, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest4));
        return;
    case 4:
        new (((AnimRequest*)animRequest5)) AnimRequest(7, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest5));
        return;
    case 5:
        new (((AnimRequest*)animRequest6)) AnimRequest(8, 0xA, false);
        mAnimator->play(((AnimRequest*)animRequest6));
        return;
    case 6:
        new (((AnimRequest*)animRequest7)) AnimRequest(9, 0x2D, false);
        mAnimator->play(((AnimRequest*)animRequest7));
        mFrames = 0x32;
        return;
    default:
        break;
    }
}

void ObjPictureZelda::startMove(s32* targetId)
{
    mTargetId = *targetId;
    mStateMachine.change(cState_Move);
}

void ObjPictureZelda::startCarry()
{
    mStateMachine.change(cState_Carry);
}

void ObjPictureZelda::startAppear(s32* targetId)
{
    mTargetId = *targetId;
    mStateMachine.change(cState_Appear);
}

void ObjPictureSahasPupil::startFloat()
{
    mStateMachine.change(cState_Float);
}

bool ObjPictureSahasPupil::isMoveEnd()
{
    return (u8)mStateMachine.mState != cState_Move ? 1 : 0;
}

void ObjPictureSahasPupil::startMove(s32* targetId)
{
    mTargetId = *targetId;
    mStateMachine.change(cState_Move);
}

void ObjPictureSahasPupil::startPutAway()
{
    mAnimator->mTracks->mSpeed = 1.0f;
}

bool ObjPictureSahasPupil::isFloatEnd()
{
    return mIsFloatEnd;
}

void ObjPictureSahasPupil::enterFloat()
{
    mModel->setVisible(true);
    mIsMaterialAnimPlaying = true;
    mIsFloatEnd = false;
}

bool ObjPictureSahasPupil::isPutAwayEnd()
{
    return (u8)mStateMachine.mState != cState_PutAway ? 1 : 0;
}

bool NpcMedium::updateTalkAction(s32 action)
{
    s16 args = mArgs[1];
    if (args == 0) return updateZeldaAction(action);
    if (args == 1) return updateAfterBattleAction(action);
    if (args != 2) return true;
    return updateSahasPupilAction(action);
}

void NpcMedium::init()
{
    updateModel();
    NpcBase::init();
    mLeftHandJoint = mModel->findJoint("wrist_l");
}

void NpcMedium::updateNpc()
{
    s32 effect[2];
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 stateTime = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = stateTime;
    if (events) events->update(true, (f32)(u32)stateTime);
    s16 args = mArgs[1];
    if (args == 1) {
        updateAfterBattle();
    } else if (args == 2 && mStep == 0) {
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera) camera->updateMove(&mCameraRequest, &sNpcMediumCameraTarget, &mCameraParam);
    }
    applyVelocity();
    updateModel();
    updateSubModel(0);
    xlink::EventELink* event = mFireEffect.mEvent;
    if (event && event->mId == mFireEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) != 0 || (flags & 64) != 0) goto L69;
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L69;
    }
    if (!mEventPlayer.mEffects) {
        mFireEffect.mEvent = NULL;
        mFireEffect.mId = 0;
    } else {
        if (event && event->mId == mFireEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "FireCMY");
        mFireEffect = (*(xlink::HandleELink*)effect);
    }
L69:;
    s32 subModelRootJoint = mSubModelRootJoint;
    sead::Matrix34f* rootMatrix = &mSubModel->mSkeletonState->mMatrices[subModelRootJoint];
    xlink::EventELink* event2 = mFireEffect.mEvent;
    if (!event2 || event2->mId != mFireEffect.mId) return;
    event2->setMatrix(rootMatrix);
}

void NpcMedium::onTalkEnd()
{
    NpcMediumStateBase::onTalkEnd();
    s16 args = mArgs[1];
    if (args == 1) {
        if (!isFlagOn(0)) {
            mStep = 3;
            if (startMediums(getAnimFrame())) {
                hide();
                mStep = 4;
            }
        }
    } else if (args == 2 && !isFlagOn(0)) {
        if (startMediums(getAnimFrame())) hide();
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera) camera->CameraBase::release(&mCameraRequest, 0x3C, 0);
    }
}

void NpcMedium::findSahasGirl()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** found = sActorMgr2->findNextActor(cActorId_NpcSahasGirl, sActorMgr2->mTable.mActors);
    if (sActorMgr->mTable.mEnd != found) {
        ActorBase* foundActor = *found;
        if (foundActor) {
            NpcSahasGirl* girl = sead::DynamicCast<NpcSahasGirl>(foundActor);
            if (girl) mSahasGirlId = girl->mId;
        }
    }
}

bool NpcMedium::updateZeldaAction(s32 action)
{
    s32 idHolder;
    ObjPictureZelda* animPicture;
    ObjPictureZelda* targetPicture;
    switch (action) {
    case 0:
        if (mStep == 1) {
            ObjPictureZelda* picture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
            if (picture && picture->mIsHeld) return true;
        } else {
            if (mPictureId == 0) findZeldaPicture();
            targetPicture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
            if (!targetPicture) break;
            idHolder = mId;
            targetPicture->startMove(&idHolder);
            mWaitAnim = 8;
            mTalkAnim = 8;
            mTurnAnim = 7;
            sPlayerMgr->keepItemOut();
            mStep = 1;
            mWalkSpeed = 0.15f;
        }
        targetPicture = NULL;
        break;
    case 1:
        targetPicture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
        if (targetPicture) {
            targetPicture->startCarry();
            mStep = 2;
            mWalkAnim = 7;
            return true;
        }
        break;
    case 2:
        targetPicture = (ObjPictureZelda*)chase(&mAngle, -1, 0x2222220);
        if (targetPicture) return true;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        animPicture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
        if (!animPicture) return true;
        animPicture->playActionAnim(action);
        return true;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: default:
        return true;
    }
    return (s32)targetPicture;
}

bool NpcMedium::updateAfterBattleAction(s32 action)
{
    ActorMgr* sActorMgr2;
    ActorBase** found;
    ObjPictureZelda* eventPicture;
    s32 result;
    ObjPictureZelda* animPicture;
    s32 step;
    switch (action) {
    case 0:
        result = chase(&mAngle, 0, 0x2222220);
        if (result == 0) return result;
        return true;
    case 1:
        step = mStep;
        if (step == 8) {
            result = (s32)castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
            if (result == 0) return result;
            result = field<u8>(result, 0x4A1);
            if (result == 0) return result;
            return true;
        }
        if (step == 5 || step == 6) {
            mTalkAnim = 8;
            mStep = 7;
        }
        break;
    case 2:
        result = (s32)castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
        if (result == 0) return result;
        ((ObjPictureZelda*)result)->startCarry();
        mTalkAnim = 7;
        mStep = 9;
        sPlayerMgr->setEscapeDisabled(false);
        return true;
    case 3:
        if (mStep == 2) {
            if (mFade.mInFrames == 0 && mFade.mHoldFrames != 0) return true;
        } else {
            mStep = 2;
            mFade.start(0x1E, 0x3C, 0x1E, cColorFadeColor_Black, 3, true);
        }
        break;
    case 4:
        if (mFade.mOutFrames == 0) return true;
        break;
    case 5:
        if (mStep == 6) {
            if (mFade.mInFrames == 0 && mFade.mHoldFrames != 0) return true;
        } else {
            mStep = 6;
            mFade.start(0x1E, 0x3C, 0x1E, cColorFadeColor_Black, 3, true);
        }
        break;
    case 6:
        if (mFade.mOutFrames == 0) return true;
        break;
    case 7:
        sActorMgr2 = sActorMgr;
        found = sActorMgr2->findNextActor(cActorId_ObjPictureZelda, sActorMgr2->mTable.mActors);
        eventPicture = castToObjPictureZelda(*found);
        if (!eventPicture) return true;
        if (!mIsPictureEventStarted) {
            mTalkAnim = 0;
            s8 state = eventPicture->mStateMachine.mState;
            if (state != 8) {
                if (state != -1) {
                    StateMachine<ObjPictureZelda>::Exit* exit = eventPicture->mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v14 = field<s32>(exit, state * 8 + 0x4);
                        if ((v14 & 1) == 0 || v14 == 0) goto LC3;
                    }
                    (eventPicture->mStateMachine.mOwner->*exit[state])(8);
                }
            LC3:;
                EventPlayer* events = eventPicture->mStateMachine.mEvents;
                s32 state2 = (u8)eventPicture->mStateMachine.mState;
                eventPicture->mStateMachine.mState = 8;
                eventPicture->mStateMachine.mTimer = 0;
                eventPicture->mStateMachine.mPrevState = state2;
                if (events) {
                    const char* p2 = ((u32)field<s32>(eventPicture, 0x414) > 8 ? (sead::SafeString*)(field<s32>(eventPicture, 0x418) + 0x120) : (sead::SafeString*)field<s32>(eventPicture, 0x418))->cstr();
                    eventPicture->mStateMachine.mEvents->start(p2);
                }
                s8 state3 = eventPicture->mStateMachine.mState;
                StateMachine<ObjPictureZelda>::Enter* enter = eventPicture->mStateMachine.mEnter;
                if (field<s32>(enter, state3 * 8) == 0) {
                    s32 v19 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v19 & 1) == 0 || v19 == 0) goto LFB;
                }
                (eventPicture->mStateMachine.mOwner->*enter[state3])();
            }
        LFB:;
            mIsPictureEventStarted = true;
            return false;
        }
        if ((u8)eventPicture->mStateMachine.mState != 8) {
            result = 1;
            mTalkAnim = result;
            return result;
        }
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        animPicture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
        if (!animPicture) return true;
        animPicture->playActionAnim(action);
        return true;
    case 8: case 9: default:
        return true;
    }
    return false;
}

void NpcMedium::updateAfterBattle()
{
    s32 idHolder;
    s32 nextStep;
    f32 x;
    switch (mStep) {
    case 0:
        if (hideMediums()) {
            EnemyMedium* boss = findMedium();
            if (boss) {
                mPrevPosition = boss->mPosition;
                f32 x9 = boss->mPosition.x;
                f32 y = boss->mPosition.y;
                mPosition.z = boss->mPosition.z;
                nextStep = 1;
                mPosition.x = x9;
                mPosition.y = y;
                goto L84;
            }
        }
        break;
    case 3:
        if (startMediums(getAnimFrame())) {
            hide();
            nextStep = 4;
            goto L84;
        }
        break;
    case 4:
        if (isFlagOn(0)) {
            EnemyMedium* beatenBoss = findMedium();
            if (beatenBoss && hideMediums()) {
                show(true);
                mPrevPosition = beatenBoss->mPosition;
                mPosition = beatenBoss->mPosition;
                s32 angle = beatenBoss->mAngle;
                mStep = 5;
                mAngle = angle;
                mTalkAnim = 0xA;
                playAnim(0xA, 0);
                ActorMgr* sActorMgr2 = sActorMgr;
                ActorBase** room = sActorMgr2->findNextActor(cActorId_MapFloatRoom, sActorMgr2->mTable.mActors);
                ActorBase** end = sActorMgr->mTable.mEnd;
                while (room != end) {
                    ActorBase* roomActor = *room;
                    if (!roomActor) break;
                    roomActor->mFlags |= 2;
                    room = sActorMgr->findNextActor(cActorId_MapFloatRoom, &room[1]);
                }
            }
        }
        break;
    case 7:
        if (mAnim == 8) {
            if (mPictureId == 0) findZeldaPicture();
            ObjPictureZelda* picture = castToObjPictureZelda(sActorMgr->mTable.findById(mPictureId));
            if (picture) {
                idHolder = mId;
                picture->startAppear(&idHolder);
                nextStep = 8;
                goto L84;
            }
        }
        break;
    case 1: case 2: case 5: case 6: default:
        break;
    }
    return;
L84:;
    mStep = nextStep;
}

bool NpcMedium::updateSahasPupilAction(s32 action)
{
    s32 idHolder;
    if (mSahasGirlId == 0) findSahasGirl();
    if (mPictureId == 0) findSahasPupilPicture();
    if (action == 3) {
        Actor* actor = sActorMgr->mTable.findById(mPictureId);
        ObjPictureSahasPupil* movingPicture = sead::DynamicCast<ObjPictureSahasPupil>(actor);
        if (movingPicture) {
            s32 step = mStep;
            if (step == 5) {
                mStep = 6;
                movingPicture->startPutAway();
            } else if (step == 6 && movingPicture->isPutAwayEnd()) {
                return true;
            }
        }
    } else {
        if (action >= 3) {
            if (action == 4 || action != 0x15) return true;
            if (mStep == 0) {
                MainCamera* camera = sCameraMgr->mCamera;
                if (camera) camera->CameraBase::release(&mCameraRequest, 0x3C, 0);
                Actor* actor2 = sActorMgr->mTable.findById(mSahasGirlId);
                NpcSahasGirl* girl = sead::DynamicCast<NpcSahasGirl>(actor2);
                if (girl) girl->mPlaysBindSound = true;
            }
            mStep = 1;
            return true;
        }
        if (action == 0) {
            s32 step2 = mStep;
            if (step2 == 2) {
                Actor* actor3 = sActorMgr->mTable.findById(mPictureId);
                ObjPictureSahasPupil* hiddenPicture = sead::DynamicCast<ObjPictureSahasPupil>(actor3);
                if (hiddenPicture) {
                    hiddenPicture->startFloat();
                    mStep = 3;
                }
                Actor* actor4 = sActorMgr->mTable.findById(mSahasGirlId);
                NpcSahasGirl* girl2 = sead::DynamicCast<NpcSahasGirl>(actor4);
                if (girl2) girl2->hide();
            } else if (step2 == 3) {
                Actor* actor5 = sActorMgr->mTable.findById(mPictureId);
                ObjPictureSahasPupil* floatingPicture = sead::DynamicCast<ObjPictureSahasPupil>(actor5);
                if (floatingPicture && floatingPicture->isFloatEnd()) return true;
            }
        } else if (action == 1) {
            Actor* actor6 = sActorMgr->mTable.findById(mSahasGirlId);
            NpcSahasGirl* girl3 = sead::DynamicCast<NpcSahasGirl>(actor6);
            if (girl3) {
                s32 step3 = mStep;
                if (step3 == 1 || step3 == 0) {
                    girl3->mTargetY = mPosition.y;
                    mStep = 2;
                } else if (step3 == 2 && girl3->mPosition.y == girl3->mTargetY) {
                    return true;
                }
            }
        } else {
            if (action != 2) return true;
            Actor* actor7 = sActorMgr->mTable.findById(mPictureId);
            ObjPictureSahasPupil* wallPicture = sead::DynamicCast<ObjPictureSahasPupil>(actor7);
            if (wallPicture) {
                s32 step4 = mStep;
                if (step4 == 3) {
                    s32 id = mId;
                    mStep = 5;
                    idHolder = id;
                    wallPicture->startMove(&idHolder);
                } else if (step4 == 5 && wallPicture->isMoveEnd()) {
                    return true;
                }
            }
        }
    }
    return false;
}

void NpcMedium::findZeldaPicture()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** found = sActorMgr2->findNextActor(cActorId_ObjPictureZelda, sActorMgr2->mTable.mActors);
    if (sActorMgr->mTable.mEnd != found) {
        ActorBase* foundActor = *found;
        if (foundActor) {
            ObjPictureZelda* picture = castToObjPictureZelda(foundActor);
            if (picture) mPictureId = picture->mId;
        }
    }
}

void NpcMedium::findSahasPupilPicture()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** found = sActorMgr2->findNextActor(cActorId_ObjPictureSahasPupil, sActorMgr2->mTable.mActors);
    if (sActorMgr->mTable.mEnd != found) {
        ActorBase* foundActor = *found;
        if (foundActor) {
            ObjPictureSahasPupil* picture = sead::DynamicCast<ObjPictureSahasPupil>(foundActor);
            if (picture) mPictureId = picture->mId;
        }
    }
}

void NpcMedium::initJoints()
{
    mHeadJoint = mModel->findJoint("head");
    mSpineJoint = mModel->findJoint("chest");
}

NpcMedium::NpcMedium(ActorParam* param)
    : NpcMediumStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mCameraRequest(0), mFade(3)
{
    sead::Vector3f vector;
    f32 x;
    f32 y;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x9AC) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0x9BC) = 0;
    unk9C0.mHeap = NULL;
    mFireEffect.mEvent = NULL;
    unkA04 = -1;
    mLeftHandJoint = -1;
    mPictureId = 0;
    mSahasGirlId = 0;
    mSubModelRootJoint = (u32)-1 >> 16;
    mStep = 0;
    mIsPictureEventStarted = false;
    createSubModelInOwnHeap(0xD, &sNpcMediumSubModelAnimTable[0], &sNpcMediumHandJointName, 1, 0);
    initAnimInOwnHeap(0xD, 0, "NPC\203\201\203\146\203\102\203\105\203\200" /* NPCメディウム */, NULL);
    mSubModelRootJoint = mSubModel->findJoint("skl_root");
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcMedium::enterWait, &NpcMedium::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcMedium::enterWalk, &NpcMedium::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcMedium::enterEvent, &NpcMedium::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcMedium::enterEventEnd, &NpcMedium::executeEventEnd, &NpcMedium::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcMedium::enterHide, &NpcMedium::executeHide, &NpcMedium::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcMediumParam);
    s16 args = param->mArgs[1];
    if (args == 0) {
        mWalkSpeed = 0.02f;
        mStep = 0;
        findZeldaPicture();
    } else if (args == 1) {
        mFlags |= 2;
        mStep = 0;
        if (hideMediums()) {
            EnemyMedium* enemyMedium = findMedium();
            if (enemyMedium) {
                mPrevPosition = enemyMedium->mPosition;
                f32 x31 = enemyMedium->mPosition.x;
                y = enemyMedium->mPosition.y;
                mPosition.z = enemyMedium->mPosition.z;
                mPosition.x = x31;
                mPosition.y = y;
                mStep = 1;
            }
        }
        mWalkAnim = 7;
        findZeldaPicture();
    } else if (args == 2) {
        mFlags |= 2;
        mStep = 0;
        if (hideMediums()) {
            EnemyMedium* enemyMedium2 = findMedium();
            if (enemyMedium2) {
                mPrevPosition = enemyMedium2->mPosition;
                f32 x44 = enemyMedium2->mPosition.x;
                f32 y2 = enemyMedium2->mPosition.y;
                mPosition.z = enemyMedium2->mPosition.z;
                mPosition.x = x44;
                mPosition.y = y2;
            }
        }
        findSahasGirl();
        findSahasPupilPicture();
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera) {
            mCameraParam.mFovy = sCameraParams[41].mFovy;
            mCameraParam.mAngleX = sCameraParams[41].mAngleX;
            mCameraParam.mAngleY = sCameraParams[41].mAngleY;
            mCameraParam.mDistance = sCameraParams[41].mDistance;
            mCameraParam.mStereoParam = sCameraParams[41].mStereoParam;
            mCameraParam.mAtOffset = sCameraParams[41].mAtOffset;
            mCameraParam.mStartFrames = sCameraParams[41].mStartFrames;
            mCameraParam.mEndFrames = sCameraParams[41].mEndFrames;
            mCameraParam.mStartFrames = 0;
            vector.x = -1.0f;
            vector.y = 0.0f;
            vector.z = -1.0f;
            camera->moveTo(&mCameraRequest, &sNpcMediumCameraTarget, &mCameraParam, 0, 0, &vector);
        }
    }
}

NpcMedium::~NpcMedium()
{
}

f32 NpcMedium::getAnimFrame()
{
    Animator* animator = mAnimator;
    return !animator ? 0.0f : animator->mTracks->mFrame;
}

bool NpcMedium::updateWaitAnim(bool isLooking)
{
    if (isLooking) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcMedium::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcMedium::executeWait()
{
    updateWaitAnim(true);
}

ObjPictureZelda* castToObjPictureZelda(ActorBase* actor)
{
    ObjPictureZelda* objPictureZelda = sead::DynamicCast<ObjPictureZelda>(actor);
    return objPictureZelda ? objPictureZelda : objPictureZelda;
}
