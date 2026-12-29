#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojSagesPlaceStep.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/TriForceBraveGetEvent.hpp"
#include "Field/Course.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

void ObjTriForceBrave::executeAppear()
{
    sead::Vector3f prevPosition;
    sead::Vector3f moveArg;
    sead::Vector3f move;
    f32 newAlpha;
    f32 newSpeed;
    f32 newHeight;
    f32 alpha = mAlpha;
    s32 isOpaque = 0;
    if (!(alpha < 1.0f)) {
        if (!(alpha > 1.0f)) {
            isOpaque = 1;
            goto L22;
        }
        newAlpha = alpha - 0.025f;
        if (!(newAlpha <= 1.0f) && !(newAlpha > alpha)) goto L21;
    } else {
        newAlpha = alpha + 0.025f;
        if (!(1.0f <= newAlpha) && !(alpha > newAlpha)) goto L21;
    }
    isOpaque = 1;
    mAlpha = 1.0f;
    goto L22;
L21:;
    mAlpha = newAlpha;
L22:;
    mModel->mAlpha = mAlpha;
    if (isOpaque != 0) {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L90;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L90;
            }
            f32 riseSpeed = mRiseSpeed;
            f32 speedDifference = 0.02f - riseSpeed;
            if (speedDifference > 0.0005f) {
                newSpeed = riseSpeed + 0.0005f;
            } else {
                if (!(speedDifference < -0.0005f)) {
                    mRiseSpeed = 0.02f;
                    goto L4F;
                }
                newSpeed = riseSpeed - 0.0005f;
            }
            mRiseSpeed = newSpeed;
        L4F:;
            prevPosition = mPosition;
            f32 y = mPosition.y;
            f32 riseSpeed2 = mRiseSpeed;
            f32 heightDifference = 18.5f - y;
            if (heightDifference > riseSpeed2) {
                newHeight = y + riseSpeed2;
            } else {
                if (!(-riseSpeed2 > heightDifference)) {
                    mPosition.y = 18.5f;
                    if (mIsLastTurn) {
                        if (!chase(&mAngle, 0, 0x16C16C1)) goto L73;
                        mStateMachine.change(cState_UpEndWait);
                        goto L73;
                    }
                    s32 newAngle = mAngle + 0x16C16C1;
                    mAngle = newAngle;
                    if (newAngle >= 0) goto L73;
                    mIsLastTurn = true;
                    goto L73;
                }
                newHeight = y - riseSpeed2;
            }
            mPosition.y = newHeight;
            mAngle += 0x16C16C1;
        L73:;
            ActorMgr* sActorMgr2 = sActorMgr;
            if (!sActorMgr2) return;
            Actor* actor = sActorMgr2->mTable.findById(mCameraMgrId);
            if (!actor) return;
            move.setSub(mPosition, prevPosition);
            moveArg = move;
            ((TagSageRoomCameraMgr*)actor)->followRise(&moveArg);
            return;
        }
    }
L90:;
    f32* frames = &mAnimator->mTracks->mFrame;
    f32 frame = *frames;
    f32 prevFrame = frames[1];
    f32 p4 = frames[3];
    if (!(prevFrame <= frame)) {
        if (!(p4 <= prevFrame)) {
            if ((!(850.0f > prevFrame) || !(850.0f <= p4)) && !(850.0f <= frame)) return;
        } else if (!(850.0f <= frame)) {
            return;
        }
    } else if (!(prevFrame < 850.0f) || !(frame >= 850.0f)) {
        return;
    }
    s16 links = mLinks[0];
    if (links > 0) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
        if (actorBase) ((MapSagesPlace*)actorBase)->appear();
    }
}

bool ObjTriForceBrave::onFlowEvent(s32 kind)
{
    s32 modelName[2];
    sead::Vector3f target;
    bool isDone;
    s32 newStep;
    Actor* sage;
    s16 exitId;
    ActorBase* stageChange;
    s16 entrance;
    s32 stage;
    u16 eventStep;
    s32 nextStep;
    ActorMgr* sActorMgr2 = sActorMgr;
    switch (kind) {
    case 0:
        eventStep = mEventStep;
        if (eventStep == 0) {
            playAnim(2);
            ActorMgr* sActorMgr3 = sActorMgr;
            if (sActorMgr3) {
                Actor* actor = sActorMgr3->mTable.findById(mSageId);
                if (actor) ((NpcBase*)actor)->advanceSageRoomCamera();
            }
            target = mPosition;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            target.y = playerPosition->y;
            sPlayerMgr->startWalkToTarget(&target, mAngle);
            nextStep = mEventStep + 1;
        } else {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (eventStep != 1) {
                if (eventStep != 2) break;
                u16 playerAnimFrames = mPlayerAnimFrames;
                if (playerAnimFrames != 0) {
                    s32 v9 = (playerAnimFrames - 1) * 0x10000;
                    mPlayerAnimFrames = (u32)v9 >> 16;
                    if ((s32)((u32)v9 >> 16) == 0) sPlayerMgr2->startItemGetB();
                }
                AnimTrack* tracks = mAnimator->mTracks;
                if (tracks->mIsLoop) break;
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (tracks->mFrame <= 0.0f) goto LC0;
                    break;
                }
                if (tracks->mFrame == tracks->mEndFrame) goto LC0;
                break;
            }
            if (!sPlayerMgr2->hasReachedTarget()) break;
            u16 eventStep2 = mEventStep;
            mPlayerAnimFrames = 0xDC;
            nextStep = eventStep2 + 1;
        }
        mEventStep = nextStep;
        break;
    case 1:
        if (mEventStep == 0) {
            getGetItemModelName(((sead::SafeString*)modelName), cGetItem_TriforceCourage);
            sMenuMgr->showGetItemMessage((*(sead::SafeString*)modelName), false, 0);
            mEventStep++;
        }
        isDone = sMenuMgr->isGetItemMessageClosed();
        if (!isDone) return isDone;
        sPlayerMgr->startWaitAnim();
        mStateMachine.change(cState_Twinkle);
        goto LC0;
    case 2:
        if (mTwinkleEndFrames == 0) goto LC0;
        break;
    case 3:
        if (mEventStep != 0) goto LC0;
        if (sActorMgr2) {
            Actor* actor2 = sActorMgr2->mTable.findById(mSageId);
            if (actor2) ((NpcBase*)actor2)->advanceSageRoomCamera();
        }
        sPlayerMgr->startSkyward();
        mEventStep++;
        goto LC0;
    case 4:
        newStep = (u16)(mEventStep + 1);
        mEventStep = newStep;
        if (newStep == 0x46) NpcBase::startAllSagePoses(0);
        if (mEventStep >= 0xC8) goto LC0;
        break;
    case 5:
        if (mEventStep != 0 || !sActorMgr2) goto LC0;
        sage = sActorMgr2->mTable.findById(mSageId);
        if (!sage) goto LC0;
        exitId = sage->mLinks[0];
        if (exitId <= 0) goto LC0;
        stageChange = sActorMgr->mTable.findByPlacementId(exitId, 0);
        if (!stageChange) goto LC0;
        entrance = stageChange->mArgs[0];
        stage = (s16)stageChange->mRailTurnFrames;
        mNextStage.mCourse = (Course)stageChange->mRailWaitFrames;
        mNextStage.mStage = stage;
        mNextStage.mEntrance = entrance;
        mNextStage.mHasEntrance = (entrance >> 0x1F) + 1;
        mIsStageChangeWanted = true;
        goto LC0;
    default:
        goto LC0;
    }
    isDone = false;
    return isDone;
LC0:;
    mEventStep = 0;
    return true;
}

void ObjTriForceBrave::executeGetWait()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x100, NULL, NULL);
    if (mHitInfo->mKind == cHitKind_Body) mIsEventWanted = true;
}

void ObjTriForceBrave::executeTwinkle()
{
    u16 vanishFrames = mVanishFrames;
    if (vanishFrames != 0) {
        s32 v = (vanishFrames - 1) * 0x10000;
        mVanishFrames = (u32)v >> 16;
        if ((s32)((u32)v >> 16) == 0) mModel->setVisible(false);
    }
    u16 playerWaitFrames = mPlayerWaitFrames;
    if (playerWaitFrames != 0) {
        s32 v4 = (playerWaitFrames - 1) * 0x10000;
        mPlayerWaitFrames = (u32)v4 >> 16;
        if ((s32)((u32)v4 >> 16) == 0) sPlayerMgr->startWaitTriForce();
    }
    if (mVanishFrames == 0 && mPlayerWaitFrames == 0) {
        u16 twinkleEndFrames = mTwinkleEndFrames;
        if (twinkleEndFrames != 0) mTwinkleEndFrames = twinkleEndFrames - 1;
    }
}

void ObjTriForceBrave::executeGetEvent()
{

}

void ObjTriForceBrave::executeUpEndWait()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(mStepId);
        if (actor && ((MojSagesPlaceStep*)actor)->getAnimFrame() > 600.0f) mStateMachine.change(cState_UpEndAction);
    }
}

void ObjTriForceBrave::enterAppear()
{
    mAnimator->mTracks->mSpeed = 1.0f;
    playAnim(0);
    mAlpha = 0.0f;
    mModel->mAlpha = 0.0f;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** mgrEntry = sActorMgr2->findNextActor(cActorId_TagSageRoomCameraMgr, sActorMgr2->mTable.mActors);
        ActorBase* cameraMgr = *mgrEntry;
        if (cameraMgr) mCameraMgrId = cameraMgr->mId;
    }
}

void ObjTriForceBrave::enterGetWait()
{
    mCollider.mIsEnabled = true;
    mGetEvent->mTriForceId = mId;
}

void ObjTriForceBrave::enterTwinkle()
{
    mPlayerWaitFrames = 0x16D;
    mTwinkleEndFrames = 0x64;
    mVanishFrames = 0x1E;
}

void ObjTriForceBrave::executeUpEndAction()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(mStepId);
        if (actor && ((MojSagesPlaceStep*)actor)->isAppearEnd()) mStateMachine.change(cState_GetWait);
    }
}

void ObjTriForceBrave::enterGetEvent()
{
    mCollider.mIsEnabled = false;
}
