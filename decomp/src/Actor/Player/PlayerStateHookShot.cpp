#include "Actor/Player/PlayerStateHookShotParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Item/PickupItem.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MojSwitchWater.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerHookShot.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/BillboardUpright.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Returns the id of the hookshot. Only Shadow Link's can be of level 0, which has a model of its own.
s32 ObjHookShot::create(s32 shadowLinkId, sead::Vector3f* position, s32 angle, s32 isLv2, s32 isLv0)
{
    s32 param[177];
    sead::Vector3f tiltOffset;
    sead::Matrix33f tilt;
    sead::Vector3f direction;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjHookShot);
    f32 x = 1.0f;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mParentId = shadowLinkId;
    makeVector(&direction, angle, x);
    f32 x6 = 0.0f;
    direction.y = x6;
    sWorldRenderer->makeTiltMatrix(&tilt, &direction, x, 0.5f);
    tiltOffset.x = x6;
    tiltOffset.y = x6;
    tiltOffset.z = x6;
    transformVector(&tiltOffset, &tilt, &tiltOffset);
    ((ActorParam*)param)->mPosition.setAdd(tiltOffset, *position);
    if (isLv2 == 0) x = x6;
    if (isLv0 != 0) x6 = 10.0f;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mFloatArg = x + x6;
    field<s32>(((ActorParam*)param), 0x2C0) |= 1;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    return actorBase->mId;
}

s32 ObjHookShot::createForPlayer(sead::Vector3f* position, s32 angle, s32 isLv2, s32 isLv0)
{
    return ObjHookShot::create(0, position, angle, isLv2, isLv0);
}

void PlayerMover::setVelocity(sead::Vector3f* velocity)
{
    sead::Vector3f* velocity2 = mVelocity;
    velocity2->x = velocity->x;
    velocity2->y = velocity->y;
    velocity2->z = velocity->z;
}

void PlayerStateHookShot::enter(PlayerStateChange* change)
{
    Actor* actor;
    PullSwitchBase* pullSwitchBase;
    PlayerPart* hookShot;
    PlayerHookShot* playerHookShot;
    s32 arg;
    SoundMgr* sSoundMgr2 = sSoundMgr;
    switch (change->mState - 0x4C) {
    case 0:
        hookShot = mHookShot;
        playerHookShot = sead::DynamicCast<PlayerHookShot>(hookShot);
        playerHookShot->showHook();
        mTargetAngle = (u32)(degToAngle(22.5f) + mInput->getStickAngle(*mAngle)) >> 0x1D << 0x1D;
        sSoundMgr->playSystemSE("SE_PL_HookShot_SET", NULL);
        return;
    case 1:
        sSoundMgr2->playSystemSE("SE_PL_HookShot_SHOT", NULL);
        return;
    case 3:
        arg = change->mArg[0];
        if (arg != 0) mSwitchId = field<s32>(arg, 0x2CC);
        mPullFrames = 0;
        mIsLettingGo = false;
        return;
    case 4:
        mHasHookShotEnded = false;
        sSoundMgr2->playRandomVoice("SE_PV_PUSH_PULL", NULL);
        return;
    case 5:
        sCameraMgr->shake(7);
        sSoundMgr->playSystemSE("SE_PL_HIT_WALL", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        mModel->setFace(2);
        return;
    case 6:
        mIsPullDone = false;
        actor = sActorMgr->mTable.findById(mSwitchId);
        pullSwitchBase = sead::DynamicCast<PullSwitchBase>(actor);
        if (pullSwitchBase) mSwitchMoves = pullSwitchBase->canPull();
        sSoundMgr->playRandomVoice("SE_PV_PUSH_PULL", NULL);
        return;
    case 2: default:
        return;
    }

}

void PlayerStateHookShot::onHookShotEnd(sead::Vector3f* position, s32 material, s32 code)
{
    s32 nextState;
    PlayerStateMgr* stateMgr = mStateMgr;
    s16 state = stateMgr->mState;
    if (state != 0x52) {
        if (state != 0x50) {
            if (!stateMgr->mWasOnRaft) {
                sead::Vector3f* position2 = mPosition;
                f32 deltaX = position->x - position2->x;
                f32 deltaZ = position->z - position2->z;
                if (deltaX * deltaX + deltaZ * deltaZ < 0.1f && material == 3 && code == 3) {
                    sead::Vector3f* velocity = mVelocity;
                    velocity->x = 0.0f;
                    velocity->y = 0.0f;
                    velocity->z = 0.0f;
                    changeState(cPlayerState_HookShotAttachWall);
                    return;
                }
                sCameraMgr->mCamera->release();
                if (mInput->mStickPower > 0.0f) goto L1C;
            } else {
                mHasHookShotEnded = true;
                sCameraMgr->mCamera->release();
                if (mInput->mStickPower > 0.0f) goto L1C;
            }
            nextState = 0;
            goto L1F;
        L1C:;
            nextState = 1;
        L1F:;
            changeState((PlayerStateId)nextState);
            return;
        }
        mHasHookShotEnded = true;
    }
}

void PlayerStateHookShot::moveByHookShot(sead::Vector3f* move)
{
    sead::Vector3f offset;
    sead::Vector3f vector;
    sead::Vector3f velocity;
    f32 x;
    s16 state = mStateMgr->mState;
    if (state != 0x51) {
        if (state == 0x4E) {
            f32 gravity2 = mMover->getGravity();
            offset.x = 0.0f;
            offset.y = gravity2;
            offset.z = 0.0f;
            velocity.setAdd(*move, offset);
            vector = velocity;
            mMover->setVelocity(&vector);
            return;
        }
        changeState(cPlayerState_HookShotHooked);
    }
}

void PlayerStateHookShot::execute(PlayerStateId state, bool isInEvent)
{
    sead::Vector3f vector3;
    sead::Vector2f vector2;
    sead::Vector3f vector;
    bool isPressed;
    s32 v32;
    s32 v33;
    s32 v34;
    PlayerAnim* playerAnim;
    s32 v31;
    f32 x29;
    s32 nextState;
    PlayerModel* model;
    Actor* actor2;
    PullSwitchBase* pullSwitchBase2;
    bool v2;
    f32 x;
    PlayerMover* mover;
    u8 flags;
    PlayerStateMgr* stateMgr;
    bool v41;
    bool v7;
    PlayerModel* model5;
    PlayerModel* model6;
    bool v9;
    sead::Matrix34f* leftHandMatrix;
    bool hasHookShot = mPlayer->hasItemOnButton(cItem_HookShot);
    if (hasHookShot) {
        switch (state - 0x4C) {
        case 0:
            v2 = checkFall();
            if (v2 || checkDrop()) return;
            moveByStick(1.0f);
            approach(mAngle, mTargetAngle, 0.15f);
            v7 = mInput->isHookShotReleased();
            if (!v7 || (u32)mStateMgr->mStateTimer < 0xA) return;
            changeState(cPlayerState_HookShotShot);
            return;
        case 1:
            v9 = checkFall();
            if (v9) return;
            approach(mAngle, mTargetAngle, 0.15f);
            if (mStateMgr->mStateTimer != 2) return;
            leftHandMatrix = mModel->getLeftHandMatrix();
            vector.x = leftHandMatrix->m[0][3];
            vector.y = leftHandMatrix->m[1][3];
            vector.z = leftHandMatrix->m[2][3];
            mHookShotId = ObjHookShot::createForPlayer(&vector, mTargetAngle, (u32)mPlayer->mItems.mLevels[11] >= 3 ? 1 : 0, 0);
            mPlayer->mMagic->useHookShot();
            sead::DynamicCast<PlayerHookShot>(mHookShot)->hideHook();
            return;
        case 2:
            mMover->mIsBodyCheckEnabled = false;
            return;
        case 3:
            isPressed = mInput->isHookShotPressed();
            if (isPressed) mIsLettingGo = true;
            if (mInput->mStickPower > 0.0f && !mIsLettingGo) {
                Actor* actor = sActorMgr->mTable.findById(mSwitchId);
                PullSwitchBase* pullSwitchBase = sead::DynamicCast<PullSwitchBase>(actor);
                if (pullSwitchBase) {
                    s32 isPulling = 0;
                    sead::Vector3f* position = mPosition;
                    sead::Vector2f* vector2f = &mInput->mPad->mLeftStick;
                    vector2.x = pullSwitchBase->mPosition.x - position->x;
                    vector2.y = position->z - pullSwitchBase->mPosition.z;
                    normalizeVector(&vector2);
                    f32 stickX = vector2f->x;
                    f32 stickZ = vector2f->y;
                    f32 x28 = stickX;
                    if (stickX * vector2.x + stickZ * vector2.y < -0.7f) isPulling = 1;
                    if (x28 != 0.0f || stickZ != 0.0f) {
                        if (!(stickX >= 0.0f)) {
                            if (!(stickZ >= 0.0f)) {
                                if (!(stickX <= stickZ)) goto L110;
                            } else {
                                stickX = -stickX;
                                if (!(stickX >= stickZ)) goto L110;
                            }
                        } else if (!(stickZ >= 0.0f)) {
                            stickZ = -stickZ;
                            if (!(stickX >= stickZ)) goto L110;
                        } else if (!(stickX >= stickZ)) {
                            goto L110;
                        }
                        x29 = stickZ / stickX;
                        goto LED;
                    L110:;
                        x29 = stickX / stickZ;
                    LED:;
                        atanTable(x29);
                    }
                    if (isPulling != 0) {
                        if (pullSwitchBase->mHandlePosition.x == pullSwitchBase->mEndPosition.x && pullSwitchBase->mHandlePosition.z == pullSwitchBase->mEndPosition.z) {
                            PlayerModel* model3 = mModel;
                            model3->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                            v31 = 1;
                            v32 = 6;
                            v33 = 0x61;
                            v34 = v31;
                            playerAnim = &model3->mLowerAnim;
                            break;
                        }
                        PlayerModel* model2 = mModel;
                        mPullFrames++;
                        model2->mUpperAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                        model2->mLowerAnim.play(cPlayerAnim_WalkPull, true, true, 6);
                        if (mPullFrames <= 0xA) return;
                        if (sead::IsDerivedFrom<MojSwitchWater>(pullSwitchBase)) {
                            changeState(cPlayerState_HookShotWaterSwitchPull);
                            return;
                        }
                        changeState(cPlayerState_HookShotWaitPull);
                        return;
                    }
                }
            }
            model = mModel;
            model->mUpperAnim.play(cPlayerAnim_WaitPushPull, true, true, 6);
            model->mLowerAnim.play(cPlayerAnim_WaitPushPull, true, true, 6);
            mPullFrames = 0;
            return;
        case 4:
            actor2 = sActorMgr->mTable.findById(mSwitchId);
            pullSwitchBase2 = sead::DynamicCast<PullSwitchBase>(actor2);
            if (pullSwitchBase2) {
                if (pullSwitchBase2->mHandlePosition.x != pullSwitchBase2->mEndPosition.x || pullSwitchBase2->mHandlePosition.z != pullSwitchBase2->mEndPosition.z) {
                    pullSwitchBase2->getMove(&vector3);
                    sead::Vector3f* velocity = mVelocity;
                    velocity->setAdd(*velocity, vector3);
                } else if (!mHasHookShotEnded) {
                    PlayerModel* model4 = mModel;
                    model4->mUpperAnim.play(cPlayerAnim_WaitPushPull, true, true, 6);
                    model4->mLowerAnim.play(cPlayerAnim_WaitPushPull, true, true, 6);
                    mIsLettingGo = true;
                } else {
                    changeState((PlayerStateId)(mInput->mStickPower > 0.0f ? 1 : 0));
                }
            }
            mover = mMover;
            flags = mover->mGround.mFlags;
            if (((flags & 1) != 0 || (flags & 8) != 0 || mover->mCountsAsOnGround) && mover->mPrevCarryMove.x == 0.0f && mover->mPrevCarryMove.y == 0.0f && mover->mPrevCarryMove.z == 0.0f) return;
            onDamage();
            mIsLettingGo = true;
            mIsPullDone = true;
            changeState(cPlayerState_Wait);
            return;
        case 5:
            mMover->mIsBodyCheckEnabled = false;
            mVelocity->y = 0.0f;
            if (mMover->mTouchesWall) {
                sead::Vector3f* velocity2 = mVelocity;
                velocity2->x = 0.0f;
                velocity2->y = 0.0f;
                velocity2->z = 0.0f;
            }
            stateMgr = mStateMgr;
            if ((u32)stateMgr->mStateTimer <= 0xF) return;
            v41 = mPlayer->canEnterWall(true);
            if (v41) stateMgr->mAction.mKind = cPlayerAction_EnterWall;
            if ((s32)(mInput->mPad->mPadTrig & 1) != 0 && stateMgr->mAction.mKind == cPlayerAction_EnterWall && mPlayer->enterOrLeaveWall(false, true)) {
                sCameraMgr->mCamera->release();
                return;
            }
            if (mStateMgr->mStateTimer != 0x2D) return;
            sCameraMgr->mCamera->release();
            changeState(cPlayerState_Landing);
            return;
        case 6:
            model5 = mModel;
            if (mSwitchMoves) {
                bool v53 = model5->mUpperAnim.isFinished();
                if (v53) {
                    PlayerModel* model7 = mModel;
                    if (model7->mUpperAnim.mAnim != cPlayerAnim_HookshotPullSt) {
                        if (!(mInput->mStickPower > 0.0f)) goto L24;
                        goto L22;
                    }
                    model7->mUpperAnim.play(cPlayerAnim_HookshotPullEd, true, false, 6);
                    model7->mLowerAnim.play(cPlayerAnim_HookshotPullEd, true, false, 6);
                }
                if ((u32)mStateMgr->mStateTimer > 0x6E) mIsPullDone = true;
                return;
            }
            if (model5->mUpperAnim.mAnim != cPlayerAnim_HookshotPullSt) {
                bool v51 = model5->mUpperAnim.isFinished();
                if (!v51) return;
                if (!(mInput->mStickPower > 0.0f)) goto L24;
                goto L22;
            }
            if (mStateMgr->mStateTimer != 0x1E) return;
            model6 = mModel;
            mIsPullDone = true;
            model6->mUpperAnim.play(cPlayerAnim_HookshotPullEd, true, true, 6);
            v31 = 1;
            v32 = 6;
            v33 = 0x31;
            v34 = v31;
            playerAnim = &model6->mLowerAnim;
            break;
        default:
            return;
        }
        playerAnim->play((PlayerAnimId)v33, v34, v31, v32);
        return;
    }
    if (mInput->mStickPower > 0.0f) goto L22;
L24:;
    nextState = 0;
    goto L25;
L22:;
    nextState = 1;
L25:;
    changeState((PlayerStateId)nextState);
}

void PlayerStateHookShot::onDamage()
{
    Actor* actor = sActorMgr->mTable.findById(mHookShotId);
    if (actor) {
        ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
        if (objHookShot) objHookShot->cancel();
    }
}

PlayerStateHookShot::PlayerStateHookShot(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mHookShot = mPlayer->mParts[8];
    mSwitchId = 0;
    mPullFrames = 0;
    mIsLettingGo = false;
    mIsPullDone = false;
    mHasHookShotEnded = false;
    mSwitchMoves = false;
    mHookShotId = 0;
}

PlayerStateHookShot::~PlayerStateHookShot()
{
    Actor* actor = sActorMgr->mTable.findById(mSwitchId);
    PullSwitchBase* pullSwitchBase = sead::DynamicCast<PullSwitchBase>(actor);
    if (pullSwitchBase) pullSwitchBase->onPullEnd();
    sCameraMgr->mCamera->release();
    mMover->mIsBodyCheckEnabled = true;
}

void PlayerHookShot::showHook()
{
    mModel->setMeshVisible(true, mHookMesh);
}

void PlayerHookShot::hideHook()
{
    mModel->setMeshVisible(false, mHookMesh);
}

bool PlayerInput::isHookShotReleased()
{
    s32 itemButtonMask = getItemButtonMask(cItem_HookShot);
    if (itemButtonMask != 0) itemButtonMask = (s32)(itemButtonMask & mPad->mPadHold) == 0 && !sSceneMgr->mIsJustUnpaused && !sEventMgr->mCurrent ? 1 : 0;
    return itemButtonMask;
}

bool PlayerInput::isHookShotPressed()
{
    s32 itemButtonMask = getItemButtonMask(cItem_HookShot);
    s32 v = itemButtonMask;
    if (v != 0) {
        itemButtonMask &= mPad->mPadTrig;
        if (itemButtonMask != 0) itemButtonMask = 1;
    }
    return itemButtonMask;
}

// 0 if the item is on neither of the two item buttons.
s32 PlayerInput::getItemButtonMask(ItemId item)
{
    PlayerItemSlot* items = &mPlayer->mItemSlots[0];
    return field<s8>(items, 0x11) == item ? 16 : (field<s8>(items, 0x1D) == item ? 8 : 0);
}

s32 PlayerStateHookShot::getCameraTarget(sead::Vector3f* outPosition)
{
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return 4;
}

bool PlayerStateHookShot::isLettingGo()
{
    return mIsLettingGo;
}
