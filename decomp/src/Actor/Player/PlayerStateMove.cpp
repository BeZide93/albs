#include "Actor/Player/PlayerStateMove.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonBallRally.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/InteractDoorBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Player/PlayerAction.hpp"
#include "Actor/Player/PlayerActionInfo.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerColliders.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPathCheck.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/PlayerTarget.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/Material.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/BellEventStates.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Hud/MainGameScene.hpp"
#include "Input/ControllerBase.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Angle.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

bool PlayerObject::canJumpOffLedge(s32* angle, f32 rate)
{
    s32 canJump;
    if (mMover->isMovingIntoLedge(rate) && mMover->getLedgeJumpAngle(angle)) {
        canJump = 1;
    } else {
        canJump = 0;
    }
    return canJump;
}

bool PlayerObject::isBoomerangOut()
{
    s32 isOut;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (mItems.mLevels[3] == 3) {
        s32 i = 0;
        ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjBoomerangHypha, sActorMgr2->mTable.mActors);
        if (sActorMgr->mTable.mEnd != p) {
            do {
                i++;
                p = sActorMgr->findNextActor(cActorId_ObjBoomerangHypha, &p[1]);
            } while (sActorMgr->mTable.mEnd != p);
            if (i >= 3) goto LD;
        }
        return false;
    }
    isOut = (s32)sActorMgr2->mTable.findById(mBoomerangId);
    if (isOut == 0) return isOut;
LD:;
    isOut = 1;
    return isOut;
}

f32 PlayerStateMove::updateWalk(f32 rate)
{
    f32 b20;
    f32 b1c;
    f32 x;
    f32 extraSpeed;
    s32 isMerged = bits(mPlayer->mWallInfo.mScale) != 0x3F800000 ? 1 : 0;
    s32 stickAngle = mInput->getStickAngle(*mAngle);
    mStickAngle = stickAngle;
    if (isMerged != 0) {
        *mAngle = stickAngle;
    } else {
        PlayerMover* mover = mMover;
        approach(mAngle, stickAngle, (mover->mGround.mCodes & 2) != 0 && mover->mGround.mMaterial == cMaterial_Ice ? 0.09f : 0.25f);
    }
    f32 walkSpeed3 = mStateMgr->getWalkSpeed(isMerged);
    if (walkSpeed3 <= 0.0931f) {
        extraSpeed = 0.0f;
        mExtraSpeed = 0.0f;
    } else {
        extraSpeed = mExtraSpeed + 0.0004f;
        mExtraSpeed = extraSpeed;
        if (extraSpeed > 0.0185f) extraSpeed = 0.0185f;
        mExtraSpeed = extraSpeed;
    }
    f32 speed = (extraSpeed + walkSpeed3) * rate;
    if (isMerged == 0) {
        sinCos(&b20, &b1c, stickAngle);
        mMoveInput->x = speed * b20;
        mMoveInput->z = speed * b1c;
    } else if (speed > 0.0f) {
        f32 wallMove = mInput->mWallMove;
        if (!(wallMove > 0.0f)) {
            if (wallMove < 0.0f) {
                mWallInfo->mIsFlipped = true;
                mMoveInput->x = -speed;
            }
        } else {
            mWallInfo->mIsFlipped = false;
            mMoveInput->x = speed;
        }
    }
    return speed;
}

void PlayerMover::setStick(s32 angle, f32 power)
{
    mStickAngle = angle;
    mStickPower = power;
}

// A jump off a ledge is made longer where the ground below is further away.
void PlayerStateMove::enter(PlayerStateChange* change)
{
    s32 dropHeight;
    f32 speed;
    f32 x5;
    sead::Vector3f* velocity;
    s32 jumpAngle;
    ActorMgr* sActorMgr2;
    ActorBase** togegoma;
    f32 p22;
    f32 p23;
    f32* p2;
    s32 arg;
    sead::Vector3f* velocity2;
    f32 x43;
    f32* p3;
    PlayerModel* model;
    PlayerAnimId nextAnim;
    s32 arg2;
    f32 x;
    s32 v5;
    s32 halfStep;
    bool isFloorFar;
    bool isFloorAside;
    bool isFloorNear;
    bool isFloorLow;
    switch (change->mState) {
    case 0:
        model = mModel;
        nextAnim = model->mUpperAnim.mNextAnim;
        if (nextAnim == cPlayerAnim_WaitAtoB || nextAnim == cPlayerAnim_WaitB) {
            model->setFace(4);
            return;
        }
        break;
    case 2: case 3:
        mStartHeight = mPosition->y;
        halfStep = degToAngle(22.5f);
        x5 = 0.0f;
        dropHeight = 3;
        v5 = (u32)(halfStep + mJumpAngle) >> 0x1D << 0x1D;
        mJumpAngle = v5;
        switch ((u32)(v5 + halfStep) >> 0x1D) {
        case 0: case 1: case 7:
            hasFloorAhead(&mJumpAngle, 1.5f, 3.0f);
            isFloorFar = hasFloorAhead(&mJumpAngle, 3.5f, 6.0f);
            if (!isFloorFar) goto L68;
            break;
        case 2: case 3: case 5: case 6:
            hasFloorAhead(&mJumpAngle, 0.5f, 3.0f);
            isFloorAside = hasFloorAhead(&mJumpAngle, 2.5f, 6.0f);
            if (!isFloorAside) goto L68;
            break;
        case 4:
            hasFloorAhead(&mJumpAngle, 1.25f, 3.0f);
            isFloorNear = hasFloorAhead(&mJumpAngle, 1.75f, 6.0f);
            if (isFloorNear) dropHeight = 6;
            isFloorLow = hasFloorAhead(&mJumpAngle, 3.0f, 9.0f);
            if (!isFloorLow) goto L68;
            dropHeight = 9;
            goto L68;
        default:
            goto L68;
        }
        dropHeight = 6;
    L68:;
        speed = x5;
        switch ((u32)(mJumpAngle + halfStep) >> 0x1D) {
        case 0: case 1: case 7:
            speed = 0.14f;
            x5 = 0.4f;
            goto L7E;
        case 2: case 3: case 5: case 6:
            speed = 0.12f;
            break;
        case 4:
            speed = 0.1f;
            break;
        default:
            goto L7E;
        }
        x5 = 0.4f;
    L7E:;
        if (dropHeight == 6) {
            speed *= 1.2f;
            x5 *= 1.2f;
        }
        sActorMgr2 = sActorMgr;
        togegoma = sActorMgr2->findNextActor(cActorId_EnemyTogegoma, sActorMgr2->mTable.mActors);
        velocity = mVelocity;
        jumpAngle = mJumpAngle;
        if (togegoma != sActorMgr->mTable.mEnd) {
            speed = 0.08f;
            x5 = 0.3f;
        }
        p2 = &sSinCosTable[((u32)jumpAngle >> 0x18) * 4];
        p22 = p2[2];
        p23 = p2[3];
        velocity->x = (*p2 + p2[1] * ((f32)(u32)(jumpAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        velocity->y = x5;
        velocity->z = (p22 + p23 * ((f32)(u32)(jumpAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        mMover->mIsJumping = true;
        sSoundMgr->playJumpSound();
        return;
    case 4:
        arg = change->mArg[1];
        mTargetAngle = arg;
        p3 = &sSinCosTable[((u32)arg >> 0x18) * 4];
        velocity2 = mVelocity;
        x43 = (p3[2] + p3[3] * ((f32)(u32)(arg & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        velocity2->x = (*p3 + p3[1] * ((f32)(u32)(arg & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        velocity2->y = 0.6f;
        velocity2->z = x43;
        sSoundMgr->playSystemSE("SE_PL_JUMP_S", NULL);
        break;
    case 5:
        arg2 = change->mArg[1];
        mTargetAngle = arg2;
        if (field<u8>(change, 0x8) != 0) {
            f32* p4 = &sSinCosTable[((u32)arg2 >> 0x18) * 4];
            sead::Vector3f* velocity3 = mVelocity;
            f32 p42 = p4[2];
            f32 p43 = p4[3];
            velocity3->x = (*p4 + p4[1] * ((f32)(u32)(arg2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.1f;
            velocity3->y = 0.9f;
            velocity3->z = (p42 + p43 * ((f32)(u32)(arg2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.1f;
        }
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_JUMP_L", NULL);
        return;
    case 6:
        mHasLanded = false;
        mIsFallingFast = mVelocity->y < -0.25f ? 1 : 0;
        return;
    case 7:
        mHasLanded = false;
        mIsFallingFast = mVelocity->y < -0.25f ? 1 : 0;
        if (field<u8>(change, 0x9) != 0) {
            f32 endFrame2 = mModel->mUpperAnim.getEndFrame();
            mModel->mUpperAnim.setFrame(endFrame2, 1.0f);
            f32 endFrame4 = mModel->mUpperAnim.getEndFrame();
            mModel->mLowerAnim.setFrame(endFrame4, 1.0f);
            return;
        }
        break;
    case 8: case 9: case 10:
        mModel->setFace(1);
        return;
    case 1: default:
        break;
    }
}

bool PlayerStateMove::updateAction()
{
    sead::Vector3f lineEnd3;
    sead::Vector3f vector3;
    sead::Vector3f lineEnd2;
    ActionInfo info;
    sead::Vector3f vector2;
    s32 query[11];
    s32 b98[11];
    sead::Vector3f lineStart;
    sead::Vector3f vector;
    sead::Vector3f ahead;
    sead::Vector3f lineEnd;
    f32 x;
    Actor* actor;
    bool v27;
    s32* p5;
    Actor* actor2;
    InteractDoorBase* interactDoorBase;
    s32* p7;
    s32* p6;
    s32* p8;
    s32* p11;
    s32* p12;
    s32* p13;
    Actor* actor3;
    Actor* actor4;
    InteractActor* interactActor;
    InteractActor* interactActor2;
    s32 v48;
    s32* p15;
    s32* p16;
    s32* p17;
    s32* p9;
    bool hasMagic;
    bool v34;
    s32* p10;
    bool v38;
    s32 actorId;
    s32 itemId;
    s32* p18;
    f32 y;
    f32 z;
    PlayerAction* playerAction = &mStateMgr->mAction;
    bool v = mColliders->findTargets();
    if (v) {
        PlayerColliders* colliders = mColliders;
        playerAction->mInfo.mIndex = 0;
        PlayerTarget** p = colliders->mTargets.ptrs();
        PlayerTarget** p2 = &p[colliders->mTargets.mPtrNum];
        if (p != p2) {
            for (;;) {
                actor = sActorMgr->mTable.findById((*p)->mActorId);
                if (actor) {
                    actor = sead::DynamicCast<InteractActor>(actor);
                    if (actor) {
                        playerAction->mInfo.mIndex = (*p)->mUserData;
                        s32 v3 = vcall<s32>(actor, 0x4C, (s32)&playerAction->mInfo);
                        playerAction->mKind = (PlayerActionKind)v3;
                        bool v5 = canDoAction((PlayerActionKind)v3);
                        if (v5) {
                            PlayerActionKind kind = playerAction->mKind;
                            if (kind != cPlayerAction_Talk) {
                                if (kind >= cPlayerAction_Talk) {
                                    if (kind != cPlayerAction_Read && kind != cPlayerAction_CantGrab) break;
                                } else if (kind != cPlayerAction_OpenBox && kind != cPlayerAction_Grab && kind != cPlayerAction_GrabHeavy) {
                                    break;
                                }
                            }
                            if (kind == cPlayerAction_Talk && sStageMgr->mLocation.mCourse != cCourse_DungeonHagure) break;
                            sead::Vector3f* vector3f = mPosition;
                            lineEnd.setMul(sead::Vector3f::ey, 0.5f);
                            y = lineEnd.y;
                            z = lineEnd.z;
                            vector2.x = lineEnd.x;
                            vector2.y = y;
                            vector2.z = z;
                            lineEnd2.setAdd(*vector3f, vector2);
                            lineStart = lineEnd2;
                            makeVector(&ahead, *mAngle, 0.5f);
                            ahead.y = 0.0f;
                            lineEnd3.setAdd(lineStart, ahead);
                            vector = lineEnd3;
                            field<s32>(b98, 0x0) = 0;
                            field<s32>(b98, 0x14) = 0xFF;
                            field<s32>(b98, 0x4) = 0;
                            field<s32>(b98, 0x8) = 0;
                            field<s32>(b98, 0xC) = 0;
                            field<s16>(b98, 0x10) = -1;
                            field<s32>(b98, 0x18) = 0;
                            field<s32>(b98, 0x1C) = 0;
                            field<s32>(b98, 0x20) = 0;
                            field<f32>(b98, 0x24) = 0.0f;
                            field<u8>(b98, 0x28) = 0;
                            field<u8>(b98, 0x29) = 1;
                            memcpy(query, b98, 0x2A);
                            field<s32>(query, 0x20) = (s32)&lineStart;
                            field<s32>(query, 0x1C) = (s32)&vector;
                            field<s32>(query, 0x14) = 0x38;
                            bool v10 = sCollisionMgr->checkLine((SweepQuery*)query, 3);
                            if (!v10) break;
                        }
                        playerAction->mKind = cPlayerAction_None;
                    }
                }
                p = &p[1];
                if (p == p2) goto LA8;
            }
            playerAction->mActorId = actor->mId;
        }
    }
LA8:;
    PlayerActionKind kind2 = playerAction->mKind;
    if (kind2 == cPlayerAction_None) {
        bool v12 = canDoAction(cPlayerAction_Throw);
        if (v12) {
            playerAction->mKind = cPlayerAction_Throw;
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
        bool v14 = canDoAction(cPlayerAction_EnterWall);
        if (v14) {
            s32 v19 = mColliders->checkMoveContact();
            makeVector(&vector3, *mAngle, 1.0f);
            vector3.y = 0.0f;
            f32* p4 = &mPlayer->mWallTracer->mAxes.m[2][0];
            f32 x52 = *p4 * vector3.x + p4[1] * 0.0f + p4[2] * vector3.z;
            s32 v22 = x52 < -0.8f ? 1 : 0;
            if ((v19 & ~(v22 & v19)) != 0) {
                if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
                goto L103;
            }
            playerAction->mKind = cPlayerAction_EnterWall;
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
        bool v16 = canDoAction(cPlayerAction_LeaveWall);
        if (!v16) {
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
    } else {
        if (kind2 != cPlayerAction_KeepWait) {
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
        bool v23 = canDoAction(cPlayerAction_EnterWall);
        if (v23) {
            playerAction->mKind = cPlayerAction_EnterWall;
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
        bool v25 = canDoAction(cPlayerAction_LeaveWall);
        if (!v25) {
            if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
            goto L103;
        }
    }
    playerAction->mKind = cPlayerAction_LeaveWall;
    if ((s32)(mInput->mPad->mPadTrig & 1) == 0) return false;
L103:;
    switch (playerAction->mKind) {
    case cPlayerAction_None:
        v27 = canDoAction(cPlayerAction_Grab);
        if (!v27) goto L2E1;
        p5 = changeState(cPlayerState_Grab);
        if (!p5) goto L2E1;
        *p5 = 0;
        field<u8>(p5, 0x14) = 0;
        return true;
    case cPlayerAction_OpenBox: case cPlayerAction_GetItem:
        actorId = playerAction->mActorId;
        itemId = playerAction->mInfo.mItemId;
        mIsGetDemoWanted = true;
        mGiverId = actorId;
        mGetItem = (GetItem)itemId;
        goto L2E1;
    case cPlayerAction_OpenDoor:
        actor2 = sActorMgr->mTable.findById(playerAction->mActorId);
        interactDoorBase = sead::DynamicCast<InteractDoorBase>(actor2);
        if (!interactDoorBase || !interactDoorBase->isLocked()) {
            p6 = changeState(cPlayerState_OpenDoorSuccess);
            if (p6) goto L17D;
            goto L2E1;
        }
        p7 = changeState(cPlayerState_OpenDoorSuccess);
        if (!p7) goto L2E1;
        sSoundMgr->playSystemSE("SE_PL_OPEN_DOOR_NG_HOUSE", NULL);
        *p7 = playerAction->mActorId;
        return true;
    case cPlayerAction_OpenDoorFailure:
        p6 = changeState(cPlayerState_OpenDoorFailure);
        if (!p6) goto L2E1;
        goto L17D;
    case cPlayerAction_Grab:
        p8 = changeState(cPlayerState_Grab);
        if (p8) goto L18D;
        goto L2E1;
    case cPlayerAction_GrabHeavy:
        p8 = changeState(cPlayerState_GrabHeavyWait);
        if (!p8) goto L2E1;
        goto L18D;
    case cPlayerAction_Lift:
        p8 = changeState(cPlayerState_LiftAndThrow);
        if (p8) goto L18D;
        goto L2E1;
    case cPlayerAction_Throw:
        p9 = changeState(cPlayerState_Throw);
        if (p9) return true;
        goto L2E1;
    case cPlayerAction_EnterWall:
        hasMagic = mPlayer->mMagic->canMerge();
        if (hasMagic) {
            bool v36 = mPlayer->enterOrLeaveWall(false, false);
            if (v36) return true;
            goto L2E1;
        }
        sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
        v34 = canDoAction(cPlayerAction_Grab);
        if (!v34) goto L2E1;
        p10 = changeState(cPlayerState_Grab);
        if (!p10) goto L2E1;
        *p10 = 0;
        field<u8>(p10, 0x14) = 0;
        return true;
    case cPlayerAction_LeaveWall:
        v38 = mPlayer->enterOrLeaveWall(false, false);
        if (v38) return true;
        goto L2E1;
    case cPlayerAction_Talk:
        p11 = changeState(cPlayerState_Talk);
        if (!p11) goto L2E1;
        sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_DO_BUTTON"), NULL);
        *p11 = playerAction->mActorId;
        return true;
    case cPlayerAction_Read:
        p12 = changeState(cPlayerState_Read);
        if (!p12) goto L2E1;
        break;
    case cPlayerAction_Look:
        p12 = changeState(cPlayerState_Look);
        if (!p12) goto L2E1;
        break;
    case cPlayerAction_Check:
        p12 = changeState(cPlayerState_Check);
        if (!p12) goto L2E1;
        break;
    case cPlayerAction_Grasp:
        p6 = changeState(cPlayerState_Grasp);
        if (p6) goto L17D;
        goto L2E1;
    case cPlayerAction_Touch:
        p13 = changeState(cPlayerState_Touch);
        if (!p13) goto L2E1;
        actor3 = sActorMgr->mTable.findById(playerAction->mActorId);
        if (actor3) {
            s32 actorId2 = actor3->getActorId();
            if (actorId2 != cActorId_MojTelephone) {
                s32 actorId3 = actor3->getActorId();
                if (actorId3 != cActorId_MojTelephoneDark) goto L206;
            }
            sSoundMgr->setTalkByAction();
            sSoundMgr->playSE(sead::SafeString("SE_S_TOUCH_TELEPHONE"), NULL);
        }
    L206:;
        *p13 = playerAction->mActorId;
        return true;
    case cPlayerAction_Start:
        actor4 = sActorMgr->mTable.findById(playerAction->mActorId);
        interactActor = sead::DynamicCast<InteractActor>(actor4);
        interactActor2 = interactActor ? interactActor : interactActor;
        if (!interactActor2) goto L2E1;
        info.mItemId = 0;
        info.mActorHandle = 0;
        info.mIndex = -1;
        v48 = interactActor2->startAction(&info);
        if (v48 != 0) goto L2E1;
        changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
        return true;
    case cPlayerAction_Pullup:
        p15 = changeState(cPlayerState_Pullup);
        if (p15) goto L266;
        goto L2E1;
    case cPlayerAction_GraspPull:
        p6 = changeState(cPlayerState_GraspPull);
        if (p6) goto L17D;
        goto L2E1;
    case cPlayerAction_CantGrab:
        p8 = changeState(cPlayerState_CantGrab);
        if (p8) goto L18D;
        goto L2E1;
    case cPlayerAction_TakeAlong:
        p15 = changeState(cPlayerState_TakeAlong);
        if (!p15) goto L2E1;
        goto L266;
    case cPlayerAction_TakeAlongBandolero:
        p16 = changeState(cPlayerState_TakeAlongBandolero);
        if (!p16) goto L2E1;
        p16[2] = playerAction->mActorId;
        sSoundMgr->playRandomVoice("SE_PV_CALL", NULL);
        return true;
    case cPlayerAction_KeepWait:
        p17 = changeState(cPlayerState_TakeAlong);
        if (!p17) goto L2E1;
        p17[2] = playerAction->mActorId;
        sSoundMgr->playRandomVoice("SE_PV_WAIT", NULL);
        return true;
    case cPlayerAction_GetPouch:
        p15 = changeState(cPlayerState_TakeAlong);
        if (p15) goto L266;
        goto L2E1;
    case cPlayerAction_CheckKinSta:
        p18 = changeState(cPlayerState_CheckKinsta);
        if (!p18) goto L2E1;
        p18[1] = playerAction->mActorId;
        return true;
    case cPlayerAction_Swim: case cPlayerAction_Swing: default:
        goto L2E1;
    }
    sSoundMgr->setTalkByAction();
    sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_DO_BUTTON"), NULL);
    *p12 = playerAction->mActorId;
    return true;
L17D:;
    *p6 = playerAction->mActorId;
    return true;
L18D:;
    *p8 = playerAction->mActorId;
    p8[1] = playerAction->mInfo.mIndex;
    p8[2] = bits(playerAction->mInfo.mPosition.x);
    p8[3] = bits(playerAction->mInfo.mPosition.y);
    p8[4] = bits(playerAction->mInfo.mPosition.z);
    field<u8>(p8, 0x14) = 1;
    return true;
L266:;
    p15[2] = playerAction->mActorId;
    return true;
L2E1:;
    if (bits(mWallInfo->mScale) != 0x3F800000 && playerAction->mKind == cPlayerAction_None) sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
    return false;
}

void PlayerStateMove::onEventCalc(Event* event)
{
    if (mIsGetDemoWanted) {
        mStateMgr->startGetDemo(mGetItem, mGiverId, false, NULL);
        mIsGetDemoWanted = false;
        mGetItem = (GetItem)-1;
        mGiverId = 0;
    }
}

void PlayerStateMove::startLedgeJump()
{
    s32 carriedId = mPlayer->mCarriedId;
    if (carriedId != 0) {
        Actor* actor = sActorMgr->mTable.findById(carriedId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (cActorId_ObjKokko == actorId || cActorId_ObjHonekko == actorId) {
                changeState(cPlayerState_KokkoJump);
                return;
            }
        }
    }
    changeState(cPlayerState_Jump);
}

void PlayerStateMove::execute(PlayerStateId state, bool isInEvent)
{
    s32 be0[43];
    s32 canAct;
    s32* p16;
    Course course3;
    Course course2;
    PlayerObject* player4;
    s32 isUpperBodyBusy;
    f32 y;
    f32 z;
    PlayerInput* input;
    f32 glideRate;
    f32 x173;
    f32 x174;
    PlayerMover* mover2;
    s32 glideAngle;
    f32 glideScale;
    sead::Vector3f* velocity2;
    f32 y2;
    PlayerStateMgr* stateMgr2;
    bool v145;
    PlayerModel* model2;
    sead::Vector3f* velocity3;
    sead::Vector3f* velocity4;
    s32 walkState;
    PlayerMover* mover3;
    f32 x;
    s32 v6;
    s32 isEmptySlot2;
    if (!isInEvent && !mPlayer->isDead()) {
        canAct = 1;
    } else {
        canAct = 0;
    }
    s32 v2 = 0;
    if (state != v2) v2 = 1;
    field<s32>(be0, 0x38) = canAct;
    if (state == v2 || state == cPlayerState_DashStagger || state == cPlayerState_IceStagger) {
        PlayerStateMgr* stateMgr = mStateMgr;
        s32 v3 = field<s32>(be0, 0x38);
        s16 state2 = stateMgr->mState;
        s32 v4 = state2;
        s32 v5 = 4;
        if (v4 != v5) {
            v4 = state2;
            v5 = 5;
            if (v4 != v5) {
                v6 = 0;
                goto L1E;
            }
        }
        v6 = 1;
    L1E:;
        if ((v3 & ~v6) != 0) {
            if (stateMgr->mAreItemsDisabled && mInput->isAnyItemPressed()) {
                if (mInput->isItem2Pressed() && mPlayer->mItemSlots[2].mItem <= -1) {
                    isEmptySlot2 = 1;
                } else {
                    isEmptySlot2 = 0;
                }
                s32 isItem1 = mInput->isItem1Pressed();
                if (isItem1 == 0) {
                    if ((0 | isEmptySlot2) != 0) return;
                } else {
                    s8 v184 = mPlayer->mItemSlots[1].mItem;
                    if (v184 <= -1) {
                        if ((1 | isEmptySlot2) != 0) return;
                    } else if ((0 | isEmptySlot2) != 0) {
                        return;
                    }
                }
                sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                return;
            }
            PlayerObject* player = mPlayer;
            field<s32>(be0, 0x4) = (s32)player->mMagic;
            field<s32>(be0, 0x8C) = (s32)player->findItemSlot(cItem_Sword);
            field<s32>(be0, 0x88) = (s32)mPlayer->findItemSlot(cItem_Bomb);
            field<s32>(be0, 0x70) = (s32)mPlayer->findItemSlot(cItem_FireRod);
            field<s32>(be0, 0x74) = (s32)mPlayer->findItemSlot(cItem_SandRod);
            field<s32>(be0, 0x50) = (s32)mPlayer->findItemSlot(cItem_IceRod);
            field<s32>(be0, 0x9C) = (s32)mPlayer->findItemSlot(cItem_Boomerang);
            field<s32>(be0, 0x34) = (s32)mPlayer->findItemSlot(cItem_Bow);
            field<s32>(be0, 0x94) = (s32)mPlayer->findItemSlot(cItem_Hammer);
            field<s32>(be0, 0x5C) = (s32)mPlayer->findItemSlot(cItem_TornadeRod);
            field<s32>(be0, 0x54) = (s32)mPlayer->findItemSlot(cItem_HookShot);
            field<s32>(be0, 0x48) = (s32)mPlayer->findItemSlot(cItem_Kandelaar);
            field<s32>(be0, 0x24) = (s32)mPlayer->findItemSlot(cItem_InsectNet);
            field<s32>(be0, 0x4C) = (s32)mPlayer->findItemSlot(cItem_HintGlasses);
            field<s32>(be0, 0x40) = (s32)mPlayer->findItemSlot(cItem_EscapeFruit);
            field<s32>(be0, 0x3C) = (s32)mPlayer->findItemSlot(cItem_StopFruit);
            field<s32>(be0, 0x60) = (s32)mPlayer->findItemSlot(cItem_BowLight);
            for (s32 i = 0; i < 5; i++) {
                field<s32>(be0, i * 4 + 0x10) = (s32)mPlayer->findItemSlot((ItemId)(s8)(i + 0x12));
                field<u8>(be0, i + 0x2C) = 0;
            }
            field<s32>(be0, 0x84) = 0;
            s32* carriedId = mCarriedId;
            field<s32>(be0, 0x80) = 0;
            field<s32>(be0, 0x68) = 0;
            field<s32>(be0, 0xA0) = 0;
            field<s32>(be0, 0x6C) = 0;
            field<s32>(be0, 0xA4) = 0;
            s32 carriedId2 = *carriedId;
            field<s32>(be0, 0x58) = 0;
            field<s32>(be0, 0x98) = 0;
            field<s32>(be0, 0x90) = 0;
            field<s32>(be0, 0x44) = 0;
            field<s32>(be0, 0x64) = 0;
            if (carriedId2 == 0) {
                if (field<s32>(be0, 0x8C) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) field<u8>(field<s32>(be0, 0x8C), 0x7) = 1;
                if (field<s32>(be0, 0x88) != 0 && mMover->isOnGround() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseBomb()) {
                        field<u8>(field<s32>(be0, 0x88), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0xA4) = 1;
                    }
                }
                if (field<s32>(be0, 0x70) != 0 && mMover->isOnGround() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseFireRod()) {
                        field<u8>(field<s32>(be0, 0x70), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x84) = 1;
                    }
                }
                if (field<s32>(be0, 0x74) != 0 && mMover->isOnGround() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseSandRod()) {
                        field<u8>(field<s32>(be0, 0x74), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0xA0) = 1;
                    }
                }
                if (field<s32>(be0, 0x50) != 0 && mMover->isOnGround() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseIceRod()) {
                        field<u8>(field<s32>(be0, 0x50), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x80) = 1;
                    }
                }
                if (field<s32>(be0, 0x9C) != 0 && mMover->isOnGround() && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseBoomerang() && !mPlayer->isBoomerangOut()) {
                        field<u8>(field<s32>(be0, 0x9C), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x6C) = 1;
                    }
                }
                if (field<s32>(be0, 0x34) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseBow()) {
                        field<u8>(field<s32>(be0, 0x34), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x68) = 1;
                    }
                }
                if (field<s32>(be0, 0x60) != 0) {
                    if (bits(mPlayer->mWallInfo.mScale) != 0x3F800000 && ((PlayerMagic*)field<s32>(be0, 0x4))->canUseBowLight()) {
                        field<u8>(field<s32>(be0, 0x60), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x64) = 1;
                    }
                }
                if (field<s32>(be0, 0x54) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseHookShot()) {
                        field<u8>(field<s32>(be0, 0x54), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x58) = 1;
                    }
                }
                if (field<s32>(be0, 0x94) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseHammer()) {
                        field<u8>(field<s32>(be0, 0x94), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x98) = 1;
                    }
                }
                if (field<s32>(be0, 0x5C) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    if (((PlayerMagic*)field<s32>(be0, 0x4))->canUseTornadeRod()) {
                        field<u8>(field<s32>(be0, 0x5C), 0x7) = 1;
                    } else {
                        field<s32>(be0, 0x90) = 1;
                    }
                }
                if (field<s32>(be0, 0x48) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) field<u8>(field<s32>(be0, 0x48), 0x7) = 1;
                if (field<s32>(be0, 0x24) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) field<u8>(field<s32>(be0, 0x24), 0x7) = 1;
                for (s32 j = 0; j < 5; j++) {
                    if (field<s32>(be0, j * 4 + 0x10) != 0) {
                        PlayerObject* player2 = mPlayer;
                        if (bits(player2->mWallInfo.mScale) == 0x3F800000) {
                            BottleContent bottleContent = player2->mItems.getBottleContent((ItemId)(j + 0x12));
                            if (bottleContent != cBottleContent_Empty && bottleContent != cBottleContent_NoBottle) {
                                Course course = sStageMgr->mLocation.mCourse;
                                if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
                                    if (bottleContent == cBottleContent_Message) goto L19A;
                                } else if (bottleContent == cBottleContent_Message) {
                                    goto L1A0;
                                }
                                if (bottleContent != cBottleContent_MilkMatured) goto L1A5;
                            L1A0:;
                                if (!mMover->isOnGround()) goto L19A;
                            L1A5:;
                                field<u8>(field<s32>(be0, j * 4 + 0x10), 0x7) = 1;
                                goto L1A7;
                            }
                        L19A:;
                            field<u8>(be0, j + 0x2C) = 1;
                        }
                    }
                L1A7:;
                }
                if (field<s32>(be0, 0x4C) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) field<u8>(field<s32>(be0, 0x4C), 0x7) = 1;
                if (field<s32>(be0, 0x40) != 0) {
                    PlayerObject* player3 = mPlayer;
                    if (bits(player3->mWallInfo.mScale) == 0x3F800000) {
                        if (player3->canUseEscapeFruit()) {
                            field<u8>(field<s32>(be0, 0x40), 0x7) = 1;
                        } else {
                            field<s32>(be0, 0x44) = 1;
                        }
                    }
                }
                if (field<s32>(be0, 0x3C) != 0 && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) field<u8>(field<s32>(be0, 0x3C), 0x7) = 1;
            }
            if (updateAction()) return;
            if (mInput->isDashPressed() && bits(mWallInfo->mScale) == 0x3F800000 && mPlayer->mItems.mLevels[32] != 0 && !mStateMgr->mAreItemsDisabled) {
                if (*mCarriedId == 0) {
                    if (changeState(cPlayerState_DashWait)) return;
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                }
            }
            s32 v35 = field<s32>(be0, 0x8C);
            if (v35 != 0 && field<u8>(v35, 0x7) != 0) {
                s32* angle = mAngle;
                field<s32>(be0, 0x8) = *angle;
                PlayerStateId cutState = checkCut((s32*)((s32)be0 + 8), *angle);
                if (cutState != cPlayerState_Wait) {
                    s32* p = changeState(cutState);
                    if (p) {
                        mStateMgr->mIsSwordPutAway = false;
                        *p = field<s32>(be0, 0x8);
                        return;
                    }
                }
            }
            if (!mInput->isShieldPressed() || mPlayer->mItems.mLevels[1] == 0) {
                if (mInput->isShieldHeld() && mStateMgr->getStateGroup() != cPlayerStateGroup_Shield && (mStateMgr->showsShield() || mStateMgr->canTakeOutShield()) && mMover->isOnGround()) {
                    mStateMgr->mIsSwordPutAway = false;
                    mStateMgr->holdSword();
                    changeState(cPlayerState_ShieldUp);
                    return;
                }
            } else if (*mCarriedId != 0) {
                if (sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL)) return;
                goto L4B6;
            }
            if (mInput->isBombPressed()) {
                if (field<s32>(be0, 0xA4) == 0) {
                    s32 v43 = field<s32>(be0, 0x88);
                    if (v43 != 0 && field<u8>(v43, 0x7) != 0 && changeState(cPlayerState_BombSet)) return;
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                }
            }
            if (mInput->isFireRodPressed()) {
                if (field<s32>(be0, 0x84) == 0) {
                    s32 v47 = field<s32>(be0, 0x70);
                    if (v47 != 0 && field<u8>(v47, 0x7) != 0) {
                        changeState(cPlayerState_FireShotWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isSandRodPressed()) {
                if (field<s32>(be0, 0xA0) == 0) {
                    s32 v53 = field<s32>(be0, 0x74);
                    if (v53 != 0 && field<u8>(v53, 0x7) != 0) {
                        Actor* actor = sActorMgr->mTable.findById(mPlayer->mSandRodId);
                        ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
                        if (true) {
                            changeState(cPlayerState_SandRodWait);
                            return;
                        }
                        changeState(cPlayerState_SandRodDestroy);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isIceRodPressed()) {
                if (field<s32>(be0, 0x80) == 0) {
                    s32 v59 = field<s32>(be0, 0x50);
                    if (v59 != 0 && field<u8>(v59, 0x7) != 0) {
                        changeState(cPlayerState_IceRodWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isBoomerangPressed()) {
                if (field<s32>(be0, 0x6C) == 0) {
                    s32 v65 = field<s32>(be0, 0x9C);
                    if (v65 != 0 && field<u8>(v65, 0x7) != 0) {
                        changeState(cPlayerState_BoomerangShot);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isBowPressed()) {
                if (field<s32>(be0, 0x68) == 0) {
                    s32 v71 = field<s32>(be0, 0x34);
                    if (v71 != 0 && field<u8>(v71, 0x7) != 0) {
                        changeState(cPlayerState_BowWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                }
            }
            if (mInput->isBowLightPressed()) {
                if (field<s32>(be0, 0x64) == 0) {
                    s32 v75 = field<s32>(be0, 0x60);
                    if (v75 != 0 && field<u8>(v75, 0x7) != 0) {
                        changeState(cPlayerState_BowLightWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                }
            }
            if (mInput->isHammerPressed()) {
                if (field<s32>(be0, 0x98) == 0) {
                    s32 v79 = field<s32>(be0, 0x94);
                    if (v79 != 0 && field<u8>(v79, 0x7) != 0) {
                        changeState(cPlayerState_HammerWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isTornadeRodPressed()) {
                if (field<s32>(be0, 0x90) == 0) {
                    s32 v85 = field<s32>(be0, 0x5C);
                    if (v85 != 0 && field<u8>(v85, 0x7) != 0) {
                        changeState(cPlayerState_TornadeAttack);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isHookShotPressed()) {
                if (field<s32>(be0, 0x58) == 0) {
                    s32 v91 = field<s32>(be0, 0x54);
                    if (v91 != 0 && field<u8>(v91, 0x7) != 0) {
                        changeState(cPlayerState_HookShotWait);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    sMenuMgr->startGaugeFailure();
                }
            }
            if (mInput->isKandelaarPressed()) {
                s32 v97 = field<s32>(be0, 0x48);
                if (v97 != 0 && field<u8>(v97, 0x7) != 0) {
                    changeState(cPlayerState_Ignite);
                    return;
                }
            }
            if (mInput->isInsectNetPressed()) {
                s32 v99 = field<s32>(be0, 0x24);
                if (v99 != 0 && field<u8>(v99, 0x7) != 0) {
                    changeState(cPlayerState_Insectnet);
                    return;
                }
            }
            if (mInput->isHintGlassesPressed()) {
                if (!mStateMgr->mIsUsingHintGlasses) {
                    s32 v101 = field<s32>(be0, 0x4C);
                    if (v101 != 0 && field<u8>(v101, 0x7) != 0) {
                        changeState(cPlayerState_WearHintGlasses);
                        return;
                    }
                } else if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                    mStateMgr->mIsUsingHintGlasses = false;
                    sSoundMgr->playSystemSE("SE_PL_Glasses_OFF", NULL);
                }
            }
            for (s32 k = 0; k < 5; k++) {
                if (mInput->isBottlePressed(k)) {
                    if (field<u8>(be0, k + 0x2C) == 0) {
                        s32 v105 = field<s32>(be0, k * 4 + 0x10);
                        if (v105 != 0 && field<u8>(v105, 0x7) != 0) {
                            switch (mPlayer->mItems.getBottleContent((ItemId)(k + 0x12))) {
                            case cBottleContent_Empty:
                                p16 = changeState(cPlayerState_BottleDrink);
                                if (!p16) goto L47B;
                                break;
                            case cBottleContent_PotionRed: case cBottleContent_PotionBlue: case cBottleContent_PotionPurple: case cBottleContent_PotionYellow: case cBottleContent_Heart: case cBottleContent_Milk:
                                p16 = changeState(cPlayerState_BottleDrink);
                                if (!p16) return;
                                break;
                            case cBottleContent_Fairy:
                                p16 = changeState(cPlayerState_BottleBeeRelease);
                                if (!p16) return;
                                break;
                            case cBottleContent_Bee: case cBottleContent_GoldenBee:
                                p16 = changeState(cPlayerState_BottleRelease);
                                if (!p16) return;
                                break;
                            case cBottleContent_AppleRed: case cBottleContent_AppleGreen:
                                p16 = changeState(cPlayerState_EatApple);
                                if (!p16) return;
                                break;
                            case cBottleContent_Message:
                                course2 = sStageMgr->mLocation.mCourse;
                                if (course2 == cCourse_CrossBattle || course2 == cCourse_TestCrossBattle) {
                                    p16 = changeState(cPlayerState_BottleDrink);
                                    if (!p16) return;
                                } else {
                                    p16 = changeState(cPlayerState_WaitBottleMessage);
                                    if (!p16) return;
                                }
                                break;
                            case cBottleContent_MilkMatured:
                                course3 = sStageMgr->mLocation.mCourse;
                                if (course3 == cCourse_CrossBattle || course3 == cCourse_TestCrossBattle) {
                                    p16 = changeState(cPlayerState_BottleDrink);
                                    if (!p16) return;
                                } else {
                                    p16 = changeState(cPlayerState_WaitBottleMessage);
                                    if (!p16) return;
                                }
                                break;
                            default:
                                goto L47B;
                            }
                            *p16 = k;
                            return;
                        }
                    } else {
                        sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                    }
                }
            L47B:;
            }
            if (mInput->isEscapeFruitPressed()) {
                if (field<s32>(be0, 0x44) == 0) {
                    s32 v109 = field<s32>(be0, 0x40);
                    if (v109 != 0 && field<u8>(v109, 0x7) != 0) {
                        changeState(cPlayerState_UseFruitDoron);
                        return;
                    }
                } else {
                    sSoundMgr->playSE(sead::SafeString("SE_S_NG"), NULL);
                }
            }
            if (mInput->isStopFruitPressed()) {
                s32 v113 = field<s32>(be0, 0x3C);
                if (v113 != 0 && field<u8>(v113, 0x7) != 0) {
                    changeState(cPlayerState_UseFruitDahlian);
                    return;
                }
            }
        }
    }
L4B6:;
    if (!checkFall()) {
        if (*mCarriedId != 0) mTargetAngle = mStickAngle;
        switch (state) {
        case cPlayerState_Wait:
            mJumpAngle = *mAngle;
            restoreModelScale();
            approach(mAngle, (u32)(degToAngle(22.5f) + mStickAngle) >> 0x1D << 0x1D, 0.5f);
            if (!mPlayer->canJumpOffLedge(&mJumpAngle, 0.8f)) {
                if (checkDrop() || !(mInput->mStickPower > 0.0f) || mStateMgr->mIsMoveBlocked) goto L729;
                goto L709;
            }
            break;
        case cPlayerState_Move:
            mJumpAngle = *mAngle;
            restoreModelScale();
            player4 = mPlayer;
            if (!(mInput->mStickPower > 0.0f)) {
                if (!player4->canJumpOffLedge(&mJumpAngle, 0.8f)) {
                    if (checkDrop()) goto L729;
                    PlayerMover* mover = mMover;
                    if ((mover->mGround.mCodes & 2) != 0 && mover->mGround.mMaterial == cMaterial_Ice) {
                        sead::Vector3f* velocity = mVelocity;
                        f32 x145 = velocity->x;
                        y = velocity->y;
                        z = velocity->z;
                        if (__builtin_sqrtf(x145 * x145 + y * y + z * z) >= 0.07f) {
                            changeState(cPlayerState_IceStagger);
                            goto L729;
                        }
                    }
                    changeState(cPlayerState_Wait);
                    goto L729;
                }
            } else if (!player4->canJumpOffLedge(&mJumpAngle, 0.8f)) {
                if (checkDrop()) goto L729;
                f32 walkSpeed = updateWalk(1.0f);
                if (!mStateMgr->mIsEatingApple) {
                    PlayerModel* model = mModel;
                    if ((model->mUpperAnim.mAnim != cPlayerAnim_ShieldUp || model->mUpperAnim.isFinished()) && mModel->mUpperAnim.mNextAnim != cPlayerAnim_ShieldUp) {
                        isUpperBodyBusy = 0;
                        goto L525;
                    }
                }
                isUpperBodyBusy = 1;
            L525:;
                playMoveAnim(isUpperBodyBusy, cPlayerAnim_Walk, walkSpeed);
                goto L729;
            }
            break;
        case cPlayerState_Jump:
            approach(mAngle, mJumpAngle, 0.1f);
            if (*mCarriedId == 0) {
                f32 jumpScale = 0.75f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
                if (jumpScale < 1.0f) jumpScale = 1.0f;
                mModel->mScaleRate = jumpScale;
            }
            if (!mMover->isOnGround() || (u32)mStateMgr->mStateTimer <= 0xF) goto L729;
            goto L57A;
        case cPlayerState_KokkoJump:
            input = mInput;
            if ((s32)(input->mPad->mPadTrig & 1) != 0) {
                sSoundMgr->playThrowSound(NULL, true);
                field<f32>(be0, 0x8) = 0.0f;
                field<f32>(be0, 0xC) = 0.0f;
                field<f32>(be0, 0x10) = 0.0f;
                mPlayer->throwCarried((sead::Vector3f*)((s32)be0 + 8), 0);
                changeState(cPlayerState_Landing);
                mMover->mIsJumping = false;
                goto L729;
            }
            glideAngle = input->getStickAngle(*mAngle);
            approach(mAngle, glideAngle, 0.5f);
            glideRate = mInput->mStickPower * 0.0005f;
            sinCos((f32*)((s32)be0 + 0xC), (f32*)((s32)be0 + 16), glideAngle);
            x173 = field<f32>(be0, 0xC);
            x174 = field<f32>(be0, 0x10);
            mover2 = mMover;
            mover2->mIsPushed = true;
            mover2->mAddedVelocity.x = glideRate * x173 + x173 * 0.002f;
            mover2->mAddedVelocity.y = 0.0f;
            mover2->mAddedVelocity.z = glideRate * x174 + x174 * 0.002f;
            glideScale = 0.75f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
            if (glideScale < 1.0f) glideScale = 1.0f;
            mModel->mScaleRate = glideScale;
            velocity2 = mVelocity;
            y2 = velocity2->y;
            if ((0.0f > y2 && (u32)mStateMgr->mStateTimer <= 0x3C) || y2 < 0.0f) velocity2->y = y2 + 0.024f;
            if (mMover->isOnGround()) goto L57A;
            goto L729;
        case cPlayerState_HammerJump: case cPlayerState_HammerJumpBig:
            approach(mAngle, mTargetAngle, 0.1f);
            mStickAngle = *mAngle;
            if (!mMover->isOnGround()) goto L729;
            stateMgr2 = mStateMgr;
            if ((u32)stateMgr2->mStateTimer <= 5) goto L729;
            if ((u16)stateMgr2->mState != 5) goto L5F7;
            changeState(cPlayerState_HammerJumpBigLanding);
            goto L729;
        case cPlayerState_HammerJumpBigLanding:
            restoreModelScale();
            if (mVelocity->y < -0.25f) mIsFallingFast = true;
            v145 = mMover->isOnGround();
            model2 = mModel;
            if (!v145) {
                model2->mAreAnimsPaused = 1;
                goto L729;
            }
            if (model2->mLowerAnim.getFrame() >= 3.0f) {
                if (!(mInput->mStickPower > 0.0f)) {
                    if (mModel->mLowerAnim.isFinished()) changeState(cPlayerState_Wait);
                } else {
                    changeState(cPlayerState_Move);
                }
            } else if (!mHasLanded) {
                sSoundMgr->playLandingSound();
            }
            if (!mMover->isOnGround()) goto L729;
            goto L672;
        case cPlayerState_Landing:
            restoreModelScale();
            if (mVelocity->y < -0.25f) mIsFallingFast = true;
            if (!mMover->isOnGround()) {
                mModel->mAreAnimsPaused = 1;
                sLightMgr->mIsBlendingToPlayer = true;
                goto L729;
            }
            if (!mHasLanded) {
                sSoundMgr->playLandingSound();
                xlink::UserInstanceELink* effects = mPlayer->mEventPlayer.mEffects;
                if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)be0 + 8), effects, "Land");
            }
            if (mModel->mLowerAnim.getFrame() < 3.0f) goto L672;
            if (mInput->mStickPower > 0.0f) {
                changeState(cPlayerState_Move);
                goto L672;
            }
            if (!mModel->mLowerAnim.isFinished()) goto L672;
            changeState(cPlayerState_Wait);
            goto L672;
        case cPlayerState_Flutter:
            if (mMover->isOnGround()) {
                changeState(cPlayerState_Wait);
                sSoundMgr->playLandingSound();
                sSoundMgr->stopSound(sead::SafeString("SE_PL_FALL"), 0);
                sSoundMgr->stopSound(sead::SafeString("SE_PL_FALL_UNDER"), 0);
                goto L729;
            }
            if ((u32)mStateMgr->mStateTimer < 5) {
                mVelocity->y = 0.0f;
                mStartHeight = mPosition->y;
            }
            if (mStateMgr->mStateTimer == 5) mVelocity->y = 0.4f;
            if (mStartHeight > mPosition->y + 0.25f) {
                sSoundMgr->playSystemSE("SE_PL_FALL_UNDER", NULL);
                changeState(cPlayerState_Wait);
            }
            if (mStateMgr->mStateTimer == 1) {
                PlayerModel* model3 = mModel;
                field<s32>(be0, 0x0) = 6;
                model3->mUpperAnim.play(cPlayerAnim_Fall, true, true, field<s32>(be0, 0x0));
                sSoundMgr->playSystemSE("SE_PL_FALL", NULL);
            }
            mModel->mScaleRate = 0.70000005f * (mPosition->y - mStartHeight - 0.0f) / 5.0f + 1.0f;
            mModel->mUpperAnim.setSpeed(1.0f);
            mModel->mLowerAnim.setSpeed(6.0f);
            velocity3 = mVelocity;
            velocity3->x *= 0.9f;
            velocity4 = mVelocity;
            velocity4->z *= 0.9f;
            goto L729;
        case cPlayerState_DashStagger:
            updateWalk(0.8f);
            if (!mModel->mUpperAnim.isFinished()) goto L729;
            if (!(mInput->mStickPower > 0.0f)) goto L6FD;
            goto L6FB;
        case cPlayerState_IceStagger:
            if (mInput->mStickPower > 0.0f) goto L709;
            mover3 = mMover;
            if ((mover3->mGround.mCodes & 2) == 0 || mover3->mGround.mMaterial != cMaterial_Ice) goto L6FD;
            if (!mModel->mUpperAnim.isFinished()) {
                sSoundMgr->playPlayerSE("SE_PL_SLIDE", NULL);
                goto L729;
            }
            if (!(mInput->mStickPower > 0.0f)) goto L6FD;
            goto L6FB;
        default:
            goto L729;
        }
        startLedgeJump();
        goto L729;
    L57A:;
        mMover->mIsJumping = false;
    L5F7:;
        changeState(cPlayerState_Landing);
        goto L729;
    L672:;
        mHasLanded = true;
        goto L729;
    L6FD:;
        walkState = 0;
        goto L6FE;
    L6FB:;
        walkState = 1;
    L6FE:;
        changeState((PlayerStateId)walkState);
        goto L729;
    L709:;
        changeState(cPlayerState_Move);
    L729:;
        if (field<s32>(be0, 0x38) != 0 && mMover->isOnGround()) {
            s32 stickAngle4 = mInput->getStickAngle(*mAngle);
            mMover->setStick(stickAngle4, mInput->mStickPower);
        }
    }
}

PlayerStateMove::PlayerStateMove(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mHasLanded = false;
    mIsFallingFast = false;
    mGiverId = 0;
    mIsGetDemoWanted = false;
    mGetItem = (GetItem)-1;
    s32* angle = mAngle;
    mJumpAngle = *angle;
    unk84 = *angle;
    mStartHeight = 0.0f;
}

PlayerStateMove::~PlayerStateMove()
{
    mMover->mIsJumping = false;
}

bool PlayerColliders::findTargets()
{
    HitQuery query;
    s32 i = 0;
    if (mTargets.mPtrNum > 0) {
        do {
            PlayerTarget* p = mTargets.unsafeAt(i);
            i++;
            p->mActorId = (s32)mFreeTarget;
            mFreeTarget = p;
        } while (mTargets.mPtrNum > i);
    }
    mTargets.mPtrNum = 0;
    query.mCorrection = NULL;
    query.mCodeMask = 0xFF;
    query.mContactDelegate = NULL;
    query.mFilterDelegate = NULL;
    query.mOwnerId = 0;
    query.mRoom = -1;
    query.mHitAttr = NULL;
    query.mShape = NULL;
    query.unk20 = 0;
    s32 ownerId = mBodyCollider.mOwnerId;
    query.mShape = &mTargetShape;
    query.mOwnerId = ownerId;
    query.mContactDelegate = (ContactDelegate*)&mTargetDelegate;
    sCollisionMgr->checkHitInRoom(&query, 0x2000);
    s32 ptrNum = mTargets.mPtrNum;
    if (ptrNum > 1) sortPtrArray((sead::PtrArrayImpl*)&mTargets, (void*)&compareTargetDistance);
    return ptrNum > 0 ? 1 : 0;
}

bool PlayerColliders::checkMoveContact()
{
    HitQuery query;
    mHasMoveContact = false;
    query.mCorrection = NULL;
    query.mContactDelegate = NULL;
    query.mFilterDelegate = NULL;
    query.mCodeMask = 0xFF;
    query.mOwnerId = 0;
    query.mRoom = -1;
    query.mHitAttr = NULL;
    query.mShape = NULL;
    query.unk20 = 0;
    s32 ownerId = mBodyCollider.mOwnerId;
    query.mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    query.mShape = &mMoveCheckShape;
    query.mOwnerId = ownerId;
    sCollisionMgr->checkHitInRoom(&query, 0x2000);
    return mHasMoveContact;
}

bool PlayerPathCheck::check(sead::Vector3f* start, sead::Vector3f* end)
{
    sead::Vector3f stepEnd;
    s32 sweep[12];
    sead::Vector3f corrected;
    s32 query[15];
    sead::Vector3f step;
    sead::Vector3f stepStart;
    f32 x;
    f32 radius = mRadius;
    field<s32>(sweep, 0x0) = 0;
    field<s32>(sweep, 0x14) = 0xFF;
    field<s32>(sweep, 0x4) = 0;
    field<s32>(sweep, 0x8) = 0;
    field<s32>(sweep, 0xC) = 0;
    field<s16>(sweep, 0x10) = -1;
    field<s32>(sweep, 0x18) = 0;
    field<s32>(sweep, 0x1C) = 0;
    field<s32>(sweep, 0x20) = 0;
    field<f32>(sweep, 0x24) = 0.0f;
    field<u8>(sweep, 0x28) = 0;
    field<u8>(sweep, 0x29) = 1;
    memcpy(query, sweep, 0x2A);
    field<f32>(query, 0x2C) = radius;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = radius;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0x4) = (s32)&mContactDelegate;
    field<s32>(query, 0xC) = mOwnerId;
    field<s32>(query, 0x14) = 0x5BF;
    step.setSub(*end, *start);
    f32 x5 = step.x;
    f32 y = step.y;
    f32 z = step.z;
    f32 distance = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    f32 stepLength = mRadius * 2.0f;
    if (distance > 0.0f) {
        f32 scale = stepLength / distance;
        step.x = x5 * scale;
        step.y = y * scale;
        step.z = z * scale;
    }
    stepStart = *start;
    stepEnd.setAdd(stepStart, step);
    corrected = stepEnd;
    if (distance > 0.0f) {
        for (;;) {
            if (distance <= stepLength) {
                stepEnd = *end;
                corrected = *end;
            }
            field<s32>(query, 0x20) = (s32)&stepStart;
            field<s32>(query, 0x1C) = (s32)&stepEnd;
            field<s32>(query, 0x0) = (s32)&corrected;
            if (sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f)) {
                f32 moveX = corrected.x - stepEnd.x;
                if (!(-1.1920929e-7f <= moveX) || !(moveX <= 1.1920929e-7f)) break;
                f32 moveY = corrected.y - stepEnd.y;
                if (!(-1.1920929e-7f <= moveY) || !(moveY <= 1.1920929e-7f)) break;
                f32 x19 = corrected.z - stepEnd.z;
                if (!(-1.1920929e-7f <= x19) || !(x19 <= 1.1920929e-7f)) break;
            }
            stepStart.setAdd(stepStart, step);
            stepEnd.setAdd(stepEnd, step);
            distance -= stepLength;
            f32 y2 = stepEnd.y;
            f32 z2 = stepEnd.z;
            corrected.x = stepEnd.x;
            corrected.y = y2;
            corrected.z = z2;
            if (!(distance > 0.0f)) return false;
        }
        return true;
    }
    return false;
}

void SoundMgr::playJumpSound()
{
    if (mPlayerActor) {
        ActorBase* playerActor = mPlayerActor;
        if (playerActor) ((Actor*)playerActor)->playSEFollowing("SE_PL_JUMP_COMMON", NULL);
        sead::FixedSafeString<64> string("SE_PL_JUMP");
        addMaterialToName(string);
        ActorBase* playerActor2 = mPlayerActor;
        if (playerActor2) ((Actor*)playerActor2)->playSE(string, NULL);
    }
}

void SoundMgr::setTalkByAction()
{
    mIsTalkByAction = true;
}

void MenuMgr::startGaugeFailure()
{
    MainGameScene* mainGameScene = mMainGameScene;
    if (!mainGameScene) return;
    mainGameScene->startGaugeFailure();
}

bool PlayerObject::canUseEscapeFruit()
{
    s32 v2;
    s32 v;
    if (mIsEscapeDisabled) {
        v = 0;
    } else {
        if ((u32)(sStageMgr->mLocation.mCourse - 9) <= 0xC) {
            v2 = 1;
            bool v3 = sEventMgr->isFlagOn(0xFA);
            EventMgr* sEventMgr2 = sEventMgr;
            if (v3) v2 = 0;
            if (sEventMgr2->isFlagOn(0x136)) v2 = 1;
        } else {
            v2 = 0;
        }
        v = v2;
    }
    return v;
}

bool PlayerObject::canLeaveWall()
{
    return bits(mWallScaleGoal) != 0x3F800000 && !mWallInfo.mIsLeavingForbidden ? 1 : 0;
}

bool PlayerObject::isDead()
{
    return mLife.mLife == 0 ? 1 : 0;
}

bool PlayerStateMgr::canTakeOutShield()
{
    PlayerObject* player = mPlayer;
    return player->mItems.mLevels[1] != 0 && bits(player->mWallInfo.mScale) == 0x3F800000 && mIsSwordPutAway ? 1 : 0;
}

bool PlayerMagic::canUseBomb()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseHammer()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canMerge()
{
    return mAmount > 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseBow()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseTornadeRod()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseFireRod()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseIceRod()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseSandRod()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseHookShot()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseBoomerang()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerMagic::canUseBowLight()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool PlayerState::isPathBlocked(PlayerPathCheck* check, s32* angle, f32 distance, f32 depth)
{
    sead::Vector3f pathStart2;
    sead::Vector3f pathStart;
    sead::Vector3f pathEnd;
    bool isBlocked;
    (f32&)check->mOwnerId = flt(mPlayer->mId);
    check->mRadius = 0.4f;
    sead::Vector3f* position = mPosition;
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    pathStart.x = x;
    pathStart.y = y;
    pathStart.z = z;
    f32 x2 = y + 0.01f;
    pathStart.y = x2;
    pathEnd.x = x;
    pathEnd.y = x2;
    pathEnd.z = z;
    moveByAngle(&pathEnd, *angle, distance);
    if (!check->check(&pathStart, &pathEnd)) {
        pathStart2 = pathEnd;
        pathEnd.y -= depth;
        isBlocked = check->check(&pathStart2, &pathEnd);
        if (!isBlocked) return isBlocked;
    }
    isBlocked = true;
    return isBlocked;
}

bool PlayerState::hasLandingAhead(s32* angle, f32 distance, f32 depth)
{
    PlayerPathCheck pathCheck(mPlayer->mId, false, false, 0.4f);
    return isPathBlocked(&pathCheck, angle, distance, depth);
}

PlayerStateId PlayerStateMove::checkCut(s32* outAngle, s32 angle)
{
    s32 cutState = 0;
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if ((flags & 1) != 0 || (flags & 8) != 0 || mover->mCountsAsOnGround) {
        s32 cutKind = mInput->checkCut(outAngle, angle, mWallInfo);
        if (cutKind != -1 && cutKind == 0) cutState = 0x2A;
    }
    return (PlayerStateId)cutState;
}

bool PlayerStateMove::hasFloorAhead(s32* angle, f32 distance, f32 depth)
{
    PlayerPathCheck pathCheck(mPlayer->mId, true, true, 0.2f);
    return isPathBlocked(&pathCheck, angle, distance, depth);
}

bool InteractDoorBase::isLocked()
{
    if ((!mIsLockedByFlag && isFlagOn(0)) || (mIsLockedByFlag == 1 && !isFlagOn(0))) return true;
    return false;
}

bool PlayerInput::isDashPressed()
{
    return (mPad->mPadTrig & 0x2000) >> 0xD;
}

s32 PlayerInput::getStickAngle(s32 defaultAngle)
{
    return !(mStickPower > 0.0f) ? defaultAngle : mStickAngle + sStickAngleOffset;
}

bool PlayerInput::isShieldHeld()
{
    u32 padHold = mPad->mPadHold;
    return (s32)(padHold & 0x4000) != 0 && (s32)(padHold & 0x2000) == 0 ? 1 : 0;
}

bool PlayerInput::isAnyItemPressed()
{
    s32 v2;
    u32 padTrig = mPad->mPadTrig;
    if ((s32)(padTrig & 16) == 0) {
        s32 v = (0 != 0);
        if ((s32)(padTrig & 8) == 0) {
            v2 = padTrig & 2;
            if (v2 == 0) return v2;
        }
    }
    v2 = 1;
    return v2;
}

bool PlayerInput::isShieldPressed()
{
    s32 v2;
    s32 v = getItemButtonMask(cItem_Shield) | 0x4000;
    if (v == 0) {
        v2 = 0;
    } else {
        v2 = mPad->mPadTrig & v;
        if (v2 != 0) v2 = 1;
    }
    return v2;
}

bool PlayerInput::isBowPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Bow);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

s32 PlayerInput::checkCut(s32* outAngle, s32 angle, PlayerWallInfo* wallInfo)
{
    s32 cutKind;
    if ((s32)(mPad->mPadTrig & 2) == 0) {
        cutKind = -1;
        *outAngle = angle;
    } else {
        if (bits(wallInfo->mScale) == 0x3F800000 && mStickPower > 0.0f) angle = sStickAngleOffset + mStickAngle;
        cutKind = 0;
        *outAngle = angle;
    }
    return cutKind;
}

bool PlayerInput::isEscapeFruitPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_EscapeFruit);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isHammerPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Hammer);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isIceRodPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_IceRod);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isSandRodPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_SandRod);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isTornadeRodPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_TornadeRod);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isBottlePressed(s32 index)
{
    s32 itemButtonMask = getItemButtonMask((ItemId)(s8)(index + 0x12));
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isBombPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Bomb);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isFireRodPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_FireRod);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isStopFruitPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_StopFruit);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isBowLightPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_BowLight);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isInsectNetPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_InsectNet);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isKandelaarPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_Kandelaar);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isHintGlassesPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_HintGlasses);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

bool PlayerInput::isItem2Pressed()
{
    return (mPad->mPadTrig & 8) >> 3;
}

bool PlayerInput::isItem1Pressed()
{
    return (mPad->mPadTrig & 16) >> 4;
}

s32 PlayerStateMove::getCameraTarget(sead::Vector3f* outPosition)
{
    s16 state = mStateMgr->mState;
    if (state == 2 || state == 3) {
        sead::Vector3f* position2 = mPosition;
        if (!(position2->y > mStartHeight)) return PlayerState::getCameraTarget(outPosition);
        outPosition->x = position2->x;
        outPosition->y = position2->y;
        outPosition->z = position2->z;
        outPosition->y = mStartHeight;
        return 0;
    }
    s32 carriedId = mPlayer->mCarriedId;
    if (carriedId != 0) {
        s32 carriedCameraTarget = getCarriedCameraTarget(carriedId);
        if (carriedCameraTarget == 6) {
            sead::Vector3f* position = mPosition;
            outPosition->x = position->x;
            outPosition->y = position->y;
            outPosition->z = position->z;
            return carriedCameraTarget;
        }
    }
    return PlayerState::getCameraTarget(outPosition);
}

// The table's flags say whether an action needs or allows being merged, in the air, or carrying something.
bool PlayerStateMove::canDoAction(PlayerActionKind kind)
{
    s32 isMerged;
    if (kind != cPlayerAction_None) {
        if (kind == cPlayerAction_EnterWall) return mPlayer->canEnterWall(false);
        if (kind == cPlayerAction_LeaveWall) return mPlayer->canLeaveWall();
        PlayerActionInfo* action = &sActionInfos[kind];
        u32 flags = action->mFlags;
        isMerged = bits(mPlayer->mWallInfo.mScale) != 0x3F800000 ? 1 : 0;
        if ((s32)(flags & 1) == 0) {
            if ((s32)(flags & 2) == 0 && isMerged != 0) goto L3B;
        } else if (isMerged == 0) {
            return isMerged;
        }
        s32 isInAir = mMover->isOnGround() ^ 1;
        u32 flags_ = action->mFlags;
        if ((s32)(flags_ & 4) == 0) {
            if ((s32)(flags_ & 8) == 0 && isInAir != 0) goto L3B;
        } else if (isInAir == 0) {
            goto L3B;
        }
        s32 carriedId = *mCarriedId;
        if (carriedId != 0) carriedId = 1;
        if ((s32)(flags_ & 16) == 0) {
            if ((s32)(flags_ & 32) == 0 && carriedId != 0) goto L3B;
        } else if (carriedId == 0) {
            goto L3B;
        }
        return true;
    }
L3B:;
    isMerged = 0;
    return isMerged;
}
