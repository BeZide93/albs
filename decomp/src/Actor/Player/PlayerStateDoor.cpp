#include "Actor/Player/PlayerStateDoor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTalkParts.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/S_00725B50.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void PlayerStateDoor::enter(PlayerStateChange* change)
{
    sead::Vector3f endPosition;
    sead::Vector3f endOffset;
    sead::Vector3f startOffset2;
    sead::Vector3f startPosition2;
    sead::Vector3f startOffset;
    sead::Vector3f startPosition;
    f32 x;
    f32 y;
    f32 z;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->z = 0.0f;
    InteractActor* state = (InteractActor*)change->mState;
    if ((u32)(s32)state == (u32)0x78) {
        s32 doorId = change->mArg[0];
        mDoorId = doorId;
        Actor* actor = sActorMgr->mTable.findById(doorId);
        state = data_00726A60;
        if (((s32)state & 1) == 0) {
            state = (InteractActor*)__cxa_guard_acquire((s32*)&data_00726A60);
            if (state) {
                data_00726A64 = (S_00725B50*)data_006F5D5C;
                state = (InteractActor*)&data_00726A60;
            }
        }
        if (actor) {
            state = (InteractActor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726A64);
            if (state) goto L3B;
        }
        actor = NULL;
    L3B:;
        if (actor) {
            mDoorAngle = actor->mAngle + (s32)(s32)0x80000000;
            makeVector(&startOffset, actor->mAngle, 0.7f);
            startOffset.y = 0.0f;
            startPosition.setAdd(actor->mPosition, startOffset);
            state = (InteractActor*)bits(startPosition.x);
            y = startPosition.y;
            z = startPosition.z;
            mStartPosition.x = flt((s32)state);
            mStartPosition.y = y;
            mStartPosition.z = z;
        }
    } else if ((u32)(s32)state == (u32)0x79) {
        mDoorId = change->mArg[0];
        sSoundMgr->playSE(sead::SafeString("SE_PL_OPEN_DOOR_NG"), NULL);
        Actor* actor2 = sActorMgr->mTable.findById(mDoorId);
        state = data_00726A60;
        if (((s32)state & 1) == 0) {
            state = (InteractActor*)__cxa_guard_acquire((s32*)&data_00726A60);
            if (state) {
                data_00726A64 = (S_00725B50*)data_006F5D5C;
                state = (InteractActor*)&data_00726A60;
            }
        }
        if (actor2) {
            state = (InteractActor*)actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726A64);
            if (state) goto L77;
        }
        actor2 = NULL;
    L77:;
        if (actor2) {
            mDoorAngle = actor2->mAngle + (s32)(s32)0x80000000;
            makeVector(&startOffset2, actor2->mAngle, 0.7f);
            startOffset2.y = 0.0f;
            startPosition2.setAdd(actor2->mPosition, startOffset2);
            f32 y2 = startPosition2.y;
            f32 z2 = startPosition2.z;
            mStartPosition.x = startPosition2.x;
            mStartPosition.y = y2;
            mStartPosition.z = z2;
        }
    } else if ((u32)(s32)state == (u32)0x7A) {
        Actor* actor3 = sActorMgr->mTable.findById(mDoorId);
        state = data_00726A60;
        if (((s32)state & 1) == 0) {
            state = (InteractActor*)__cxa_guard_acquire((s32*)&data_00726A60);
            if (state) {
                data_00726A64 = (S_00725B50*)data_006F5D5C;
                state = (InteractActor*)&data_00726A60;
            }
        }
        if (actor3) {
            state = (InteractActor*)actor3->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726A64);
            if (state) goto L9F;
        }
        actor3 = NULL;
    L9F:;
        if (actor3) {
            makeVector(&endOffset, actor3->mAngle + (s32)(s32)0x80000000, 3.0f);
            endOffset.y = 0.0f;
            endPosition.setAdd(actor3->mPosition, endOffset);
            f32 y3 = endPosition.y;
            f32 z3 = endPosition.z;
            mEndPosition.x = endPosition.x;
            mEndPosition.y = y3;
            mEndPosition.z = z3;
            mIsMoving = false;
            mDoorAngle = actor3->mAngle + (s32)(s32)0x80000000;
            mMoveFrames = 0;
        }
    }
}

void PlayerStateDoor::execute(PlayerStateId state, bool isInEvent)
{
    f32 sinAngle;
    f32 cosAngle;
    sead::Vector3f pathPosition;
    sead::Vector3f startPart;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f goal;
    sead::Vector3f endPart;
    bool isAnimEnd2;
    f32 y;
    f32 x;
    s32 nextState;
    if (state == cPlayerState_OpenDoorSuccess) {
        approach(mAngle, mDoorAngle, 0.2f);
        bool isAnimEnd = mModel->mUpperAnim.isFinished();
        if (!isAnimEnd) {
            bool isHandAtDoor = mModel->mUpperAnim.hasPassedFrame(10.0f);
            if (!isHandAtDoor) return;
            Actor* actor = sActorMgr->mTable.findById(mDoorId);
            InteractActor* interactActor = sead::DynamicCast<InteractActor>(actor);
            if (!interactActor) return;
            ActionInfo info;
            info.mIndex = -1;
            info.mActorHandle = 0;
            info.mItemId = 0;
            mActionResult = interactActor->startAction(&info);
            *mCarriedId = 0;
            return;
        }
        Actor* actor2 = sActorMgr->mTable.findById(mDoorId);
        DoorBase* doorBase = sead::DynamicCast<DoorBase>(actor2);
        if (doorBase) {
            s32 actorId = doorBase->getActorId();
            if (actorId != cActorId_MojDoorBoss) {
                s32 actorId2 = doorBase->getActorId();
                if (actorId2 != cActorId_MojDoorBossGanon) goto L54;
            }
            if (!sEventMgr->mCurrent) goto L68;
            return;
        }
    L54:;
        if (mActionResult != 2 || sEventMgr->mCurrent) {
            if (!(mInput->mStickPower > 0.0f)) goto L62;
            goto L60;
        }
    L68:;
        changeState(cPlayerState_DoorMove);
        return;
    }
    if (state != cPlayerState_OpenDoorFailure) {
        if (state != cPlayerState_DoorMove) return;
        Actor* actor3 = sActorMgr->mTable.findById(mDoorId);
        DoorBase* doorBase2 = sead::DynamicCast<DoorBase>(actor3);
        if (doorBase2 && doorBase2->mIsOpened) mIsMoving = true;
        if (!mIsMoving) {
            PlayerModel* model = mModel;
            (s32&)vector2.x = 6;
            model->mUpperAnim.play(cPlayerAnim_Wait, true, true, bits(vector2.x));
            (s32&)vector2.x = 6;
            model->mLowerAnim.play(cPlayerAnim_Wait, true, true, bits(vector2.x));
            return;
        }
        approach(mAngle, mDoorAngle, 0.1f);
        f32 moveRate = (f32)mMoveFrames * 0.06666667f;
        if (moveRate > 1.0f) moveRate = 1.0f;
        endPart.setMul(mEndPosition, moveRate);
        y = endPart.y;
        f32 z = endPart.z;
        vector2.x = endPart.x;
        vector2.y = y;
        vector2.z = z;
        startPart.setMul(mStartPosition, 1.0f - moveRate);
        f32 y2 = startPart.y;
        f32 z2 = startPart.z;
        vector.x = startPart.x;
        vector.y = y2;
        vector.z = z2;
        pathPosition.setAdd(vector2, vector);
        f32 x29 = pathPosition.x;
        f32 y3 = pathPosition.y;
        f32 z3 = pathPosition.z;
        goal.x = x29;
        goal.y = y3;
        goal.z = z3;
        sead::Vector3f* position = mPosition;
        f32 moveSpeed = 0.1f;
        s32 hasArrived = 0;
        s32 angle = *mAngle;
        f32 distanceX = position->x - x29;
        f32 distanceZ = position->z - z3;
        s32 v16 = angle;
        if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) <= 0.1f) {
            moveSpeed = 0.0f;
            hasArrived = 1;
        } else {
            angle = getAngleTo(position, &goal, v16);
        }
        sinCos(&sinAngle, &cosAngle, angle);
        mVelocity->y = 0.0f;
        mMoveInput->x = moveSpeed * sinAngle;
        mMoveInput->z = moveSpeed * cosAngle;
        playMoveAnim(false, cPlayerAnim_Walk, moveSpeed);
        if (hasArrived == 0 || mMoveFrames < 0xF) {
            mMoveFrames++;
            return;
        }
        changeState((PlayerStateId)(0.0f < mInput->mStickPower ? 1 : 0));
        return;
    }
    approach(mAngle, mDoorAngle, 0.2f);
    isAnimEnd2 = mModel->mUpperAnim.isFinished();
    if (!isAnimEnd2) return;
    if (mInput->mStickPower > 0.0f) goto L60;
L62:;
    nextState = 0;
    goto L63;
L60:;
    nextState = 1;
L63:;
    changeState((PlayerStateId)nextState);
    return;
}

PlayerStateDoor::PlayerStateDoor(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mDoorId = 0;
    mActionResult = 0;
    mDoorAngle = *mAngle;
    mEndPosition.x = 0.0f;
    mEndPosition.y = 0.0f;
    mEndPosition.z = 0.0f;
    mStartPosition.x = 0.0f;
    mStartPosition.y = 0.0f;
    mStartPosition.z = 0.0f;
    mIsMoving = false;
    mMoveFrames = 0;
}

PlayerStateDoor::~PlayerStateDoor()
{

}
