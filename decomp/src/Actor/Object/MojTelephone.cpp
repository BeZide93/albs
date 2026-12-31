#include "Actor/Object/MojTelephone.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/TelephoneAnim.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpChoices.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069DB68[];

bool MojTelephone::updateTalkAction(s32 action)
{
    s8 state;
    StageMgr* sStageMgr2;
    MenuMgr* sMenuMgr2 = sMenuMgr;
    switch (action) {
    case 0:
        state = mStateMachine.mState;
        if (state == 0) {
            setFlag(0, true);
            mStateMachine.change(cState_Change);
            return false;
        }
        if (state != 3) return false;
        break;
    case 1:
        if (!mIsSaving) {
            mIsSaving = true;
            mStateMachine.change(cState_Save);
            return false;
        }
        if ((u8)mStateMachine.mState != cState_After) return false;
        mIsSaving = false;
        break;
    case 2:
        sSceneMgr->saveAndRequestFileSelect();
        break;
    case 3:
        sStageMgr2 = sStageMgr;
        if (sStageMgr2) sStageMgr2->mLongPlayTimer = 0;
        break;
    case 4:
        sMenuMgr2->openWarpMapForNewPoint(mFlagNums[0]);
        break;
    case 5:
        sMenuMgr2->closeWarpMap();
        break;
    default:
        return false;
    }
    return true;
}

// It asks for attention when the player has more hearts than at the last save or hasn't saved for half an hour.
void MojTelephone::executeAfter()
{
    if (mAnim == cTelephoneAnim_Tornado) {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L67;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L67;
            }
            playAnim(cTelephoneAnim_Wait, 0);
        }
    } else {
        mHitInfo->reset();
        checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
        if (mHitInfo->mKind == cHitKind_Tornado) {
            playAnim(cTelephoneAnim_Tornado, 0);
        } else if (sSceneMgr->mSceneKind != cSceneKind_FileSelect) {
            u32 timer = mStateMachine.mTimer;
            s32 v8 = (s32)(((s64)0x1B4E81B5 * (s32)timer) >> 32);
            s32 cycle = (v8 >> 5) - (v8 >> 0x1F);
            s32 v10 = cycle - (cycle << 4);
            if ((s32)(timer + v10 * 0x14) == 0x3C) {
                SaveMgr* sSaveMgr2 = sSaveMgr;
                u8 savedLifeMax = sSaveMgr2->mSavedLifeMax;
                s32 lifeMax = sPlayerMgr->getLifeMax();
                if ((savedLifeMax == 0 || (u32)lifeMax <= savedLifeMax) && (u32)(sStageMgr->mFrame - sSaveMgr2->mLastSaveFrame) <= 0x1A5E0) {
                    playAnim(cTelephoneAnim_Wait, 0xA);
                } else {
                    playAnim(cTelephoneAnim_Appeal, 0xA);
                }
            }
        }
    }
L67:;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

s32 MojTelephone::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    if (branch == 0) {
        if (isFlagOn(0)) return 0;
    } else if (branch == 1) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2 && 0x1A5E0 > (u32)sStageMgr2->mLongPlayTimer) return 0;
    }
    return 1;
}

void MojTelephone::executeBefore()
{

}

void MojTelephone::executeChange()
{
    if (updateAnims()) mStateMachine.change(cState_After);
}

void MojTelephone::postCalc(s32 result)
{
    Actor::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) mMaterialAnimator->apply(mModel, 1);
    }
}

void MojTelephone::playMaterialAnim(u8 anim, s32 blendFrames)
{
    AnimRequest request;
    if (mMaterialAnim == anim) {
        mMaterialAnimator->mTracks->mSpeed = 1.0f;
        Animator* materialAnimator = mMaterialAnimator;
        AnimTrack* tracks = materialAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (frame == tracks->mEndFrame) {
                AnimTrack* tracks2 = materialAnimator->mTracks;
                if (frame != 0.0f) {
                    tracks2->mFrame = 0.0f;
                    tracks2->mIsFrameSet = true;
                }
            }
        }
    } else {
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = blendFrames;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = anim;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mMaterialAnimator->play(&request);
        mMaterialAnim = anim;
    }
}

void MojTelephone::playAnim(TelephoneAnim anim, s32 blendFrames)
{
    AnimRequest request;
    if (mAnim == anim) {
        mAnimator->mTracks->mSpeed = 1.0f;
        Animator* animator = mAnimator;
        AnimTrack* tracks = animator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (frame == tracks->mEndFrame) {
                AnimTrack* tracks2 = animator->mTracks;
                if (frame != 0.0f) {
                    tracks2->mFrame = 0.0f;
                    tracks2->mIsFrameSet = true;
                }
            }
        }
    } else {
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = blendFrames;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = anim;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mAnim = anim;
    }
}

void MojTelephone::enterSave()
{
    if (mAnim != cTelephoneAnim_Appeal) playAnim(cTelephoneAnim_Save, 0);
    playMaterialAnim(1, 0);
    mSaveStep = 0;
    sMenuMgr->startSaveIcon(data_006A69B8);
}

void MojTelephone::enterAfter()
{
    playAnim(cTelephoneAnim_Wait, 0);
    playMaterialAnim(1, 0);
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    mMaterialAnimator->apply(mModel, 0);
}

void MojTelephone::enterBefore()
{

}

void MojTelephone::enterChange()
{
    mAnimator->mTracks->mSpeed = 1.0f;
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

// Whether the animation has ended.
bool MojTelephone::updateAnims()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return false;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return false;
        }
        return true;
    }
    return false;
}

void MojTelephone::calc()
{
    sead::Vector3f offset;
    sead::Vector3f target;
    sead::Vector3f vector;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 distanceX = playerPosition->x - mPosition.x;
    f32 distanceZ = playerPosition->z - mPosition.z;
    if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) < 4.0f) {
        offset.x = 0.0f;
        offset.y = 0.5f;
        offset.z = 0.0f;
        vector.setAdd(mPosition, offset);
        target = vector;
        sPlayerMgr->requestLookAt(&target, 1, 0.07f);
    }
}

bool MojTelephone::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

// First the animation, then the save, then the icon goes away.
void MojTelephone::executeSave()
{
    TelephoneAnim anim = mAnim;
    s32 isAnimDone = 0;
    if (anim == cTelephoneAnim_Wait) {
        isAnimDone = 1;
    } else if (anim == cTelephoneAnim_Appeal) {
        updateAnims();
        AnimTrack* tracks = mAnimator->mTracks;
        if (tracks->mFrame == tracks->mEndFrame) playAnim(cTelephoneAnim_Save, 0);
    } else if (updateAnims()) {
        isAnimDone = 1;
        playAnim(cTelephoneAnim_Wait, 0);
    }
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (!sSaveMgr2) {
        mSaveStep = 2;
    } else {
        u8 saveStep = mSaveStep;
        if (saveStep == 0) {
            if (sSaveMgr2->save(mSavePoint)) mSaveStep = 1;
            return;
        }
        if (saveStep == 1) {
            if ((u32)sSaveMgr2->mState <= 1) mSaveStep = 2;
            return;
        }
        if (saveStep != 2) {
            if (saveStep != 3 || sMenuMgr->isSaveIconShown()) return;
            mStateMachine.change(cState_After);
            return;
        }
    }
    if (isAnimDone != 0) {
        mSaveStep = 3;
        sMenuMgr->endSaveIcon();
    }
}

MojTelephone::MojTelephone(ActorParam* param)
    : TalkActor(param, 16)
{
    sead::Vector3f vector;
    s32 b50[1];
    s32 b34;
    f32 x;
    MojTelephone* mojTelephone;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mShape = createShape(0);
    mHitInfo = NULL;
    mCollisionBody = new CollisionBody();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DB68);
    mHitDelegate.mOwner = this;
    mShapeHeight = 0.5f;
    mSavePoint = 0;
    mAnim = (TelephoneAnim)255;
    mMaterialAnim = 0xFF;
    mSaveStep = 0;
    mIsSaving = false;
    if (deleteUnlessFlagged() != 0) {
        mojTelephone = this;
    } else {
        if ((u16)mArgs[3] == 1) setFlag(0, true);
        mSavePoint = mArgs[2];
        createInteractShape(0);
        mModelResource = mProfile->mModelResources[0];
        field<s32>(b50, 0x0) = 1;
        mModel = createModel(1, 0, 0, field<s32>(b50, 0x0), 0, 0);
        mAnimator = createAnimator(5, true);
        for (s32 i = 0; i < 5; i++) {
            mAnimator->loadResource_00169688(i, sMojTelephoneAnimNames[i], mModelResource);
        }
        mAnimator->createBuffers(-1, -1, NULL);
        playAnim(cTelephoneAnim_Start, 0);
        mAnimator->mTracks->mSpeed = 0.0f;
        mMaterialAnimator = createAnimator(2, false);
        for (s32 j = 0; j < 2; j++) {
            mMaterialAnimator->loadResource(j, sMojTelephoneMaterialAnimNames[j], mModelResource);
        }
        mMaterialAnimator->createBuffers(-1, -1, NULL);
        playMaterialAnim(0, 0);
        mMaterialAnimator->mTracks->mSpeed = 0.0f;
        field<u16>(b50, 0x0) = 0xA4;
        mShape->mAttribute = 0xA4;
        mCollisionBody->mShape = mShape;
        b34 = mId;
        mCollisionBody->setOwner(&b34);
        mCollisionBody->mRoom = (u16)mRoom;
        registerInteractCollider();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 4;
        mStateMachine.initialize(this, 4);
        mStateMachine.registerState(cState_Before, "cState_Before", &MojTelephone::enterBefore, &MojTelephone::executeBefore, NULL);
        mStateMachine.registerState(cState_Change, "cState_Change", &MojTelephone::enterChange, &MojTelephone::executeChange, NULL);
        mStateMachine.registerState(cState_Save, "cState_Save", &MojTelephone::enterSave, &MojTelephone::executeSave, NULL);
        mStateMachine.registerState(cState_After, "cState_After", &MojTelephone::enterAfter, &MojTelephone::executeAfter, NULL);
        if (!isFlagOn(0)) {
            mStateMachine.change(cState_Before);
        } else {
            mStateMachine.change(cState_After);
        }
        mHitInfo = new HitInfo();
        vector = mPosition;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &vector);
        mModel->updateMatrix();
        mAnimator->apply(mModel, 0);
        mMaterialAnimator->apply(mModel, 0);
        f32 x81 = vector.y + mShapeHeight;
        CollisionShape* interactShape = mInteractShape;
        interactShape->mPosition.x = vector.x;
        interactShape->mPosition.y = x81;
        interactShape->mPosition.z = vector.z;
        interactShape->update();
        CollisionShape* shape = mShape;
        shape->mPosition.x = vector.x;
        shape->mPosition.y = x81;
        shape->mPosition.z = vector.z;
        shape->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
        mojTelephone = this;
    }
}

MojTelephone::~MojTelephone()
{

}

s32 MojTelephone::startAction(ActionInfo* info)
{
    return TalkActor::startAction(info);
}

void WarpChoices::openForNewPoint(s32 flagNum)
{
    mNewPointFlag = flagNum;
    mNextState = 1;
}

void MainSystemBase::openWarpMapForNewPoint()
{
    ItemMenu* itemMenu = mItemMenu;
    s8 state = itemMenu->mStateMachine.mState;
    if (state == 1 || state == 3) itemMenu->hide(false);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) {
        fieldMap->mIsWarpRequested = true;
        fieldMap->mIsWarpEndRequested = false;
        mBaseAnim.mLayout = mLayout;
        mBaseAnim.mIndex = 0x12;
        mBaseAnim.mMode = 0;
        mBaseAnim.play(1.0f);
    }
    mStateMachine.change(2);
}

// Shows on the map where the weather vane is that has just been turned on; nothing can be chosen.
void MenuMgr::openWarpMapForNewPoint(s32 flagNum)
{
    if ((u16)mBottomSlot.mIndex != 2) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            mBottomSlot.mWindow->skipOut();
        }
        mBottomSlot.SharedWindowSlot::create(2);
    }
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && (u8)mainSystemBase->mState == 3 && (u8)mainSystemBase->mNextState == 3) mainSystemBase->openWarpMapForNewPoint();
    LayoutWindow* window2 = mBottomSlot.mWindow;
    if (!window2) return;
    ((WarpChoices*)window2)->openForNewPoint(flagNum);
}
