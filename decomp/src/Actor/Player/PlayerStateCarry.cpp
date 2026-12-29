#include "Actor/Player/PlayerStateCarry.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRockUnit.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTalkParts.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/S_00725B50.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_00726838;

void PlayerStateCarry::enter(PlayerStateChange* change)
{
    s32 b50[11];
    s32 heavyActorId;
    s32 liftedActorId;
    s32 actorId;
    s32 z;
    f32 x29;
    f32 x30;
    f32 x;
    s32 throwerActorId;
    s32 v = (s32)&sActorMgr->mTable;
    switch (change->mState - 0x6B) {
    case 0:
        mTargetAngle = *mAngle;
        actorId = change->mArg[0];
        mActorId = actorId;
        if (actorId != 0) {
            Actor* actor = ((ActorTable*)v)->findById(actorId);
            v = (s32)data_00726A60;
            if ((v & 1) == 0) {
                v = __cxa_guard_acquire((s32*)&data_00726A60);
                if (v != 0) {
                    data_00726A64 = (S_00725B50*)data_006F5D5C;
                    v = (s32)&data_00726A60;
                }
            }
            InteractActor* interactActor = sead::DynamicCast<InteractActor>(actor);
            v = 1;
            if (interactActor) {
                if (field<u8>(change, 0x1C) != 0) {
                    s32 objectY = change->mArg[3];
                    f32 objectX = flt(change->mArg[2]);
                    f32 objectZ = flt(change->mArg[4]);
                    field<f32>(b50, 0x0) = objectX;
                    field<s32>(b50, 0x4) = objectY;
                    field<f32>(b50, 0x8) = objectZ;
                    sead::Vector3f* position = mPosition;
                    f32 distanceX = position->x - objectX;
                    f32 distanceZ = position->z - objectZ;
                    if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) >= 0.4f) mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(position, (sead::Vector3f*)b50, *mAngle)) >> 0x1D << 0x1D;
                }
                mIndex = change->mArg[1];
                copy<3>(&mTargetPosition, &change->mArg[2]);
                mPlayer->getHandsPosition((sead::Vector3f*)((s32)b50 + 16));
                v = (s32)b50 + 16;
                f32 x7 = mTargetPosition.x - field<f32>(b50, 0x10);
                f32 x8 = mTargetPosition.y - field<f32>(b50, 0x14);
                mHandOffset.z = mTargetPosition.z - field<f32>(b50, 0x18);
                mHandOffset.x = x7;
                mHandOffset.y = x8;
            }
        }
        break;
    case 3:
        *mAngle = mInput->getStickAngle(*mAngle);
        return;
    case 4:
        mTargetAngle = *mAngle;
        mMovesToTarget = false;
        sSoundMgr->playRandomVoice("SE_PV_NOT_MOVE", NULL);
        heavyActorId = change->mArg[0];
        mActorId = heavyActorId;
        if (heavyActorId != 0) {
            Actor* actor2 = sActorMgr->mTable.findById(heavyActorId);
            MassRock* massRock = sead::DynamicCast<MassRock>(actor2);
            if (!massRock) {
                s32 objectY2 = change->mArg[3];
                f32 objectX2 = flt(change->mArg[2]);
                f32 objectZ2 = flt(change->mArg[4]);
                field<f32>(b50, 0x0) = objectX2;
                field<s32>(b50, 0x4) = objectY2;
                field<f32>(b50, 0x8) = objectZ2;
                sead::Vector3f* position2 = mPosition;
                f32 distanceX2 = position2->x - objectX2;
                f32 distanceZ2 = position2->z - objectZ2;
                if (__builtin_sqrtf(distanceX2 * distanceX2 + distanceZ2 * distanceZ2) >= 0.4f) mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(position2, (sead::Vector3f*)b50, *mAngle)) >> 0x1D << 0x1D;
            } else {
                copy<3>((void*)((s32)b50 + 0x1C), mPosition);
                field<s32>(b50, 0x18) = *mAngle;
                massRock->getStandPosition((sead::Vector3f*)((s32)b50 + 0x1C), (s32*)((s32)b50 + 0x18), change->mArg[1]);
                mTargetAngle = field<s32>(b50, 0x18);
                mTargetPosition.x = field<f32>(b50, 0x1C);
                mTargetPosition.y = field<f32>(b50, 0x20);
                mTargetPosition.z = field<f32>(b50, 0x24);
                s32 objectY3 = change->mArg[3];
                f32 objectX3 = flt(change->mArg[2]);
                f32 objectZ3 = flt(change->mArg[4]);
                field<f32>(b50, 0x0) = objectX3;
                field<s32>(b50, 0x4) = objectY3;
                field<f32>(b50, 0x8) = objectZ3;
                sead::Vector3f* position3 = mPosition;
                f32 distanceX3 = position3->x - objectX3;
                f32 distanceZ3 = position3->z - objectZ3;
                if (__builtin_sqrtf(distanceX3 * distanceX3 + distanceZ3 * distanceZ3) >= 0.4f) mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(position3, (sead::Vector3f*)b50, *mAngle)) >> 0x1D << 0x1D;
                mMovesToTarget = true;
            }
            mIndex = change->mArg[1];
        }
        mModel->setFace(2);
        return;
    case 5:
        mTargetAngle = *mAngle;
        mModel->setFace(2);
        liftedActorId = change->mArg[0];
        mActorId = liftedActorId;
        if (liftedActorId != 0) {
            Actor* actor3 = sActorMgr->mTable.findById(liftedActorId);
            MassRock* massRock2 = sead::DynamicCast<MassRock>(actor3);
            if (!massRock2) {
                if (field<u8>(change, 0x1C) != 0) {
                    copy<3>((void*)((s32)b50 + 8), &change->mArg[2]);
                    mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(mPosition, (sead::Vector3f*)((s32)b50 + 8), *mAngle)) >> 0x1D << 0x1D;
                    mLiftPosition.x = field<f32>(b50, 0x8);
                    mLiftPosition.y = field<f32>(b50, 0xC);
                    mLiftPosition.z = field<f32>(b50, 0x10);
                    copy<3>(&mTargetPosition, &change->mArg[2]);
                }
            } else {
                sead::Vector3f* position4 = mPosition;
                z = bits(position4->z);
                copy<2>((void*)((s32)b50 + 8), position4);
                field<s32>(b50, 0x10) = z;
                field<s32>(b50, 0x4) = *mAngle;
                massRock2->getStandPosition((sead::Vector3f*)((s32)b50 + 8), (s32*)((s32)b50 + 4), change->mArg[1]);
                mTargetAngle = field<s32>(b50, 0x4);
                mTargetPosition.x = field<f32>(b50, 0x8);
                mTargetPosition.y = field<f32>(b50, 0xC);
                mTargetPosition.z = field<f32>(b50, 0x10);
                copy<3>((void*)((s32)b50 + 0x18), &change->mArg[2]);
                mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(mPosition, (sead::Vector3f*)((s32)b50 + 0x18), *mAngle)) >> 0x1D << 0x1D;
                mLiftPosition.x = field<f32>(b50, 0x18);
                mLiftPosition.y = field<f32>(b50, 0x1C);
                mLiftPosition.z = field<f32>(b50, 0x20);
                mMovesToTarget = true;
            }
            mIndex = change->mArg[1];
            return;
        }
        break;
    case 6:
        mModel->setFace(2);
        mPlayer->getHandsPosition((sead::Vector3f*)b50);
        x29 = mLiftPosition.y - field<f32>(b50, 0x4);
        x30 = mLiftPosition.z - field<f32>(b50, 0x8);
        mHandOffset.x = mLiftPosition.x - field<f32>(b50, 0x0);
        mHandOffset.y = x29;
        mHandOffset.z = x30;
        return;
    case 7:
        mAnimStep = 0;
        mTargetAngle = *mAngle;
        throwerActorId = change->mArg[0];
        mActorId = throwerActorId;
        if (throwerActorId != 0) {
            Actor* actor4 = ((ActorTable*)v)->findById(throwerActorId);
            InteractActor* interactActor2 = sead::DynamicCast<InteractActor>(actor4);
            if (interactActor2) {
                copy<3>((void*)((s32)b50 + 16), &change->mArg[2]);
                mTargetAngle = (u32)(degToAngle(22.5f) + getAngleTo(mPosition, (sead::Vector3f*)((s32)b50 + 16), *mAngle)) >> 0x1D << 0x1D;
                mIndex = change->mArg[1];
                copy<3>(&mTargetPosition, &change->mArg[2]);
                mPlayer->getHandsPosition((sead::Vector3f*)((s32)b50 + 4));
                f32 x31 = mTargetPosition.x - field<f32>(b50, 0x4);
                f32 x32 = mTargetPosition.y - field<f32>(b50, 0x8);
                mHandOffset.z = mTargetPosition.z - field<f32>(b50, 0xC);
                mHandOffset.x = x31;
                mHandOffset.y = x32;
            }
            Actor* actor5 = sActorMgr->mTable.findById(mActorId);
            InteractActor* interactActor3 = sead::DynamicCast<InteractActor>(actor5);
            v = (s32)interactActor3;
            if (v != 0) {
                PlayerStateMgr* stateMgr = mStateMgr;
                s32 itemId = stateMgr->mAction.mInfo.mItemId;
                s32 actorHandle = stateMgr->mAction.mInfo.mActorHandle;
                s32 z2 = bits(stateMgr->mAction.mInfo.mPosition.z);
                field<s32>(b50, 0x1C) = stateMgr->mAction.mInfo.mIndex;
                field<s32>(b50, 0x8) = itemId;
                field<s32>(b50, 0xC) = actorHandle;
                field<s32>(b50, 0x18) = z2;
                field<s32>(b50, 0x1C) = mIndex;
                vcall<void>(v, 0x50, (s32)b50 + 8);
                return;
            }
        }
        break;
    case 1: case 2: default:
        break;
    }
}

void PlayerStateCarry::pickUp()
{
    ActionInfo action;
    s32* carriedId;
    s32 actorId = mActorId;
    if (actorId == 0) {
        carriedId = mCarriedId;
    } else {
        Actor* actor = sActorMgr->mTable.findById(actorId);
        InteractActor* interactActor = sead::DynamicCast<InteractActor>(actor);
        if (interactActor) {
            ActionInfo* actionInfo = &mStateMgr->mAction.mInfo;
            f32 actorHandle = flt(actionInfo->mActorHandle);
            f32 x = actionInfo->mPosition.x;
            f32 y = actionInfo->mPosition.y;
            f32 z = actionInfo->mPosition.z;
            f32 index = flt(actionInfo->mIndex);
            (f32&)action.mItemId = flt(actionInfo->mItemId);
            (f32&)action.mActorHandle = actorHandle;
            action.mPosition.x = x;
            action.mPosition.y = y;
            action.mPosition.z = z;
            (f32&)action.mIndex = index;
            action.mIndex = mIndex;
            s32 result = interactActor->startAction(&action);
            if (result != 4 && result != 5) {
                *mCarriedId = 0;
            } else {
                *mCarriedId = action.mActorHandle != 0 ? action.mActorHandle : interactActor->mId;
            }
            return;
        }
        carriedId = mCarriedId;
    }
    *carriedId = 0;
}

void PlayerStateCarry::execute(PlayerStateId state, bool isInEvent)
{
    s32 b5c[14];
    PlayerStateMgr* stateMgr;
    bool isAnimEnd3;
    bool isAnimEnd4;
    bool isAnimEnd;
    bool isAnimEnd6;
    s32 animStep;
    bool isAnimEnd2;
    s32 nextState;
    bool isAnimEnd5;
    switch (state - 0x6B) {
    case 0:
        approach(mAngle, mTargetAngle, 0.3f);
        isAnimEnd = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd) return;
        pickUp();
        if (*mCarriedId == 0) {
            changeState(cPlayerState_ReverseGrab);
            return;
        }
        changeState(cPlayerState_Lift);
        return;
    case 1:
        isAnimEnd2 = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd2) return;
        if (mInput->mStickPower > 0.0f) goto L3D;
        break;
    case 2:
        field<f32>(b5c, 0x4) = 0.0f;
        field<f32>(b5c, 0x8) = 0.0f;
        field<f32>(b5c, 0xC) = 0.0f;
        chaseRate(&mHandOffset, *(sead::Vector3f*)((s32)b5c + 4), 0.2f, 0.01f, 3.40282347e38f);
        stateMgr = mStateMgr;
        if ((u32)stateMgr->mStateTimer >= 0xA) {
            stateMgr->mAction.mKind = cPlayerAction_Throw;
            if ((s32)(mInput->mPad->mPadTrig & 1) != 0 && changeState(cPlayerState_Throw)) return;
        }
        isAnimEnd3 = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd3) return;
        changeState((PlayerStateId)(!(mInput->mStickPower > 0.0f) ? 0 : 1));
        return;
    case 3:
        isAnimEnd4 = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd4) {
            bool isReleased = mModel->mLowerAnim.hasPassedFrame(2.0f);
            if (!isReleased) return;
            field<f32>(b5c, 0x0) = 0.0f;
            field<f32>(b5c, 0x4) = 0.0f;
            field<f32>(b5c, 0x8) = 0.0f;
            makeVector((sead::Vector3f*)b5c, *mAngle, 0.25f);
            field<f32>(b5c, 0x4) = 0.0f;
            mPlayer->throwCarried((sead::Vector3f*)b5c, 0);
            return;
        }
        if (mInput->mStickPower > 0.0f) goto L3D;
        break;
    case 4:
        if (mMovesToTarget) {
            sead::Vector3f* position = mPosition;
            copy<3>(b5c, &mTargetPosition);
            ((sead::Vector3f*)((s32)b5c + 0x2C))->setSub(*(sead::Vector3f*)b5c, *position);
            copy<3>((void*)((s32)b5c + 0x1C), (void*)((s32)b5c + 0x2C));
            ((sead::Vector3f*)((s32)b5c + 0x28))->setMul(*(sead::Vector3f*)((s32)b5c + 0x1C), 0.15f);
            copy<3>((void*)((s32)b5c + 16), (void*)((s32)b5c + 0x28));
            position->setAdd(*position, *(sead::Vector3f*)((s32)b5c + 16));
        }
        approach(mAngle, mTargetAngle, 0.3f);
        isAnimEnd5 = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd5) return;
        if (mInput->mStickPower > 0.0f) goto L3D;
        break;
    case 5:
        if (mMovesToTarget) {
            sead::Vector3f* position2 = mPosition;
            copy<3>((void*)((s32)b5c + 0xC), &mTargetPosition);
            ((sead::Vector3f*)((s32)b5c + 0x2C))->setSub(*(sead::Vector3f*)((s32)b5c + 0xC), *position2);
            copy<3>((void*)((s32)b5c + 0x18), (void*)((s32)b5c + 0x2C));
            ((sead::Vector3f*)((s32)b5c + 0x28))->setMul(*(sead::Vector3f*)((s32)b5c + 0x18), 0.15f);
            copy<3>(b5c, (void*)((s32)b5c + 0x28));
            position2->setAdd(*position2, *(sead::Vector3f*)b5c);
        }
        approach(mAngle, mTargetAngle, 0.3f);
        if ((u32)mStateMgr->mStateTimer < 0xF) return;
        changeState(cPlayerState_GrabHeavyUp);
        return;
    case 6:
        if (mStateMgr->mStateTimer == 1) pickUp();
        if ((u32)mStateMgr->mStateTimer >= 0x37) {
            field<f32>(b5c, 0x4) = 0.0f;
            field<f32>(b5c, 0x8) = 0.0f;
            field<f32>(b5c, 0xC) = 0.0f;
            chaseRate(&mHandOffset, *(sead::Vector3f*)((s32)b5c + 4), 0.2f, 0.01f, 3.40282347e38f);
        }
        isAnimEnd6 = mModel->mLowerAnim.isFinished();
        if (!isAnimEnd6) return;
        if (mInput->mStickPower > 0.0f) goto L3D;
        break;
    case 7:
        approach(mAngle, mTargetAngle, 0.2f);
        animStep = mAnimStep;
        if (animStep == 0) {
            bool isAnimEnd7 = mModel->mLowerAnim.isFinished();
            if (!isAnimEnd7) return;
            PlayerModel* model = mModel;
            mAnimStep = 1;
            model->mUpperAnim.play(cPlayerAnim_GrabThrow, true, true, 6);
            model->mLowerAnim.play(cPlayerAnim_GrabThrow, true, true, 6);
            return;
        }
        if (animStep != 1 || !mModel->mLowerAnim.isFinished()) return;
        if (mInput->mStickPower > 0.0f) goto L3D;
        break;
    default:
        return;
    }
    nextState = 0;
    goto L40;
L3D:;
    nextState = 1;
L40:;
    changeState((PlayerStateId)nextState);
    return;
}

PlayerStateCarry::PlayerStateCarry(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mActorId = 0;
    mIndex = 0;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mHandOffset.x = 0.0f;
    mHandOffset.y = 0.0f;
    mHandOffset.z = 0.0f;
    mLiftPosition.x = 0.0f;
    mLiftPosition.y = 0.0f;
    mLiftPosition.z = 0.0f;
    mMovesToTarget = false;
    mAnimStep = 0;
}

PlayerStateCarry::~PlayerStateCarry()
{

}

void PlayerObject::getHandsPosition(sead::Vector3f* out)
{
    sead::Vector3f handsPosition;
    sead::Vector3f middle;
    sead::Vector3f center;
    sead::Vector3f sum;
    sead::Vector3f rightHand;
    sead::Vector3f carryOffset;
    sead::Vector3f leftHand;
    sead::Vector3f handSum;
    f32 x;
    sead::Matrix34f* rightHandMatrix_ = mModel->getRightHandMatrix();
    sead::Matrix34f* leftHandMatrix_ = mModel->getLeftHandMatrix();
    rightHand.x = rightHandMatrix_->m[0][3];
    rightHand.y = rightHandMatrix_->m[1][3];
    rightHand.z = rightHandMatrix_->m[2][3];
    leftHand.x = leftHandMatrix_->m[0][3];
    leftHand.y = leftHandMatrix_->m[1][3];
    leftHand.z = leftHandMatrix_->m[2][3];
    carryOffset.x = 0.0f;
    carryOffset.y = 0.0f;
    carryOffset.z = 0.0f;
    mStateMgr->getCarryOffset(&carryOffset);
    handSum.setAdd(rightHand, leftHand);
    sum = handSum;
    middle.setDiv(sum, 2.0f);
    center = middle;
    handsPosition.setAdd(center, carryOffset);
    *out = handsPosition;
}

void PlayerStateMgr::getCarryOffset(sead::Vector3f* out)
{
    f32 z;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    PlayerState* currentState = mCurrentState;
    z = data_00726838;
    PlayerStateCarry* playerStateCarry = sead::DynamicCast<PlayerStateCarry>(currentState);
    if (playerStateCarry) {
        out->x = playerStateCarry->mHandOffset.x;
        out->y = playerStateCarry->mHandOffset.y;
        z = playerStateCarry->mHandOffset.z;
        out->z = z;
    }
}

s32 PlayerStateCarry::getCameraTarget(sead::Vector3f* outPosition)
{
    s32 carriedCameraTarget = getCarriedCameraTarget(mActorId);
    if (carriedCameraTarget != 6) return PlayerState::getCameraTarget(outPosition);
    sead::Vector3f* position = mPosition;
    outPosition->x = position->x;
    outPosition->y = position->y;
    outPosition->z = position->z;
    return carriedCameraTarget;
}

void MassRock::getStandPosition(sead::Vector3f* position, s32* angle, s32 index)
{
    sead::Vector3f playerPosition;
    sead::Vector3f offset;
    f32 x;
    if (!position) return;
    MassRockUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = &buffer[index];
    CollisionShape* shape = buffer->mCollider.mShape;
    if (shape->mType == cCollisionShapeType_Box) {
        playerPosition = *position;
        offset.setSub(playerPosition, shape->mPosition);
        f32 x5 = field<f32>(shape, 0x58);
        f32 offsetX = offset.x;
        f32 halfSizeX = x5 * 0.5f;
        f32 halfSizeZ = field<f32>(shape, 0x60) * 0.5f;
        f32 standDistanceX = halfSizeX + 0.5f;
        f32 standDistanceZ = halfSizeZ + 0.5f;
        if (!(offsetX > -(x5 * 0.5f)) || !(offsetX < halfSizeX)) {
            f32 offsetZ = offset.z;
            if (offsetZ > -halfSizeZ && offsetZ < halfSizeZ) {
                if (!(offsetX > 0.0f)) {
                    offset.x = -standDistanceX;
                } else {
                    offset.x = standDistanceX;
                }
            }
        } else if (!(offset.z > 0.0f)) {
            offset.z = -standDistanceZ;
        } else {
            offset.z = standDistanceZ;
        }
        position->setAdd(shape->mPosition, offset);
    }
}
