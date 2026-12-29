#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerBoomerang.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateBoomerang.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

bool PlayerObject::shootBoomerang(s32 angle)
{
    s32 param[177];
    sead::Vector3f shotPosition;
    f32 x;
    f32 z;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (mItems.mLevels[3] == 3) {
        s32 i = 0;
        ActorBase** boomerang = sActorMgr2->findNextActor(cActorId_ObjBoomerangHypha, sActorMgr2->mTable.mActors);
        if (sActorMgr->mTable.mEnd != boomerang) {
            do {
                i++;
                boomerang = sActorMgr->findNextActor(cActorId_ObjBoomerangHypha, &boomerang[1]);
            } while (sActorMgr->mTable.mEnd != boomerang);
            if (i >= 3) return false;
        }
    } else if (sActorMgr2->mTable.findById(mBoomerangId)) {
        return false;
    }
    sead::Matrix34f* leftHandMatrix = mModel->getLeftHandMatrix();
    f32 m = leftHandMatrix->m[0][3];
    shotPosition.x = m;
    shotPosition.y = leftHandMatrix->m[1][3];
    f32 m2 = leftHandMatrix->m[2][3];
    shotPosition.z = m2;
    f32 differenceX = m - mPosition.x;
    f32 differenceZ = m2 - mPosition.z;
    makeVector(&shotPosition, angle, __builtin_sqrtf(differenceX * differenceX + differenceZ * differenceZ));
    shotPosition.y = 0.0f;
    shotPosition.setAdd(shotPosition, mPosition);
    f32 x19 = mPosition.y + 0.8f;
    s32 levels = mItems.mLevels[3];
    s32 cActorId_ObjBoomerang2 = cActorId_ObjBoomerang;
    if (levels == 1) {
        cActorId_ObjBoomerang2 = cActorId_ObjBoomerangRental;
    } else if (levels == 3) {
        cActorId_ObjBoomerang2 = cActorId_ObjBoomerangHypha;
    }
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBoomerang2);
    f32 x20 = shotPosition.x;
    z = shotPosition.z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x20;
    ((ActorParam*)param)->mPosition.y = x19;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mParentId = mId;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    mBoomerangId = actorBase->mId;
    return true;
}

void PlayerStateBoomerang::enter(PlayerStateChange* change)
{
    s16 state = change->mState;
    if (state == 0x4A) {
        mTargetAngle = mInput->getStickAngle(*mAngle);
        return;
    }
    if (state == 0x4B) {
        mTargetAngle = mInput->getStickAngle(*mAngle);
        sSoundMgr->playSystemSE("SE_PL_Boomerang_SHOT", NULL);
    }
}

void PlayerStateBoomerang::execute(PlayerStateId state, bool isInEvent)
{
    s32 nextState;
    if (mPlayer->hasItemOnButton(cItem_Boomerang)) {
        if (state == cPlayerState_BoomerangWait) {
            if (!checkFall()) {
                PlayerMover* mover = mMover;
                u8 flags = mover->mGround.mFlags;
                if ((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) {
                    changeState(cPlayerState_Wait);
                    return;
                }
                moveByStick(1.0f);
                approach(mAngle, mTargetAngle, 0.15f);
                if (mInput->isBoomerangPressed() && (u32)mStateMgr->mStateTimer >= 0xA) {
                    changeState(cPlayerState_BoomerangShot);
                    return;
                }
            }
        } else if (state == cPlayerState_BoomerangShot) {
            approach(mAngle, mTargetAngle, 0.2f);
            if (mStateMgr->mStateTimer == 5) {
                mPlayer->shootBoomerang(mTargetAngle);
                mPlayer->mMagic->useBoomerang();
            }
            if (mModel->mUpperAnim.isFinished()) {
                if (!(mInput->mStickPower > 0.0f)) goto L1E;
                goto L1C;
            }
        }
        return;
    }
    if (mInput->mStickPower > 0.0f) goto L1C;
L1E:;
    nextState = 0;
    goto L1F;
L1C:;
    nextState = 1;
L1F:;
    changeState((PlayerStateId)nextState);
}

PlayerStateBoomerang::PlayerStateBoomerang(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mBoomerang = (PlayerBoomerang*)mPlayer->mParts[9];
}

PlayerStateBoomerang::~PlayerStateBoomerang()
{

}

s32 PlayerStateBoomerang::getCameraTarget(sead::Vector3f* outPosition)
{
    return PlayerState::getCameraTarget(outPosition);
}

bool PlayerStateBoomerang::showsBoomerang()
{
    PlayerStateMgr* stateMgr = mStateMgr;
    return (u16)stateMgr->mState == 0x4B && (u32)stateMgr->mStateTimer >= 5 ? 0 : 1;
}
