#include "Actor/Enemy/EnemyLikeLikeBaseMove.hpp"

#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyLikeLike.hpp"
#include "Actor/Enemy/EnemyLikeLikeBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

f32 EnemyLikeLikeBase::updateWalk(f32 speed)
{
    f32 x;
    chaseRate(&mAngle, mTargetAngle, 0xB60B60 >> 2, 0xB60B60, 0.05f);
    mWalkPhase += 0x71C71C7;
    s32 phase = absAngle(&mWalkPhase);
    mWalkPhase = phase;
    f32* phaseEntry = &sSinCosTable[((u32)phase >> 0x18) * 4];
    s32 angle = mAngle;
    f32* angleEntry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    f32 walkSpeed = speed * (*phaseEntry + phaseEntry[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f));
    mVelocity.x = (*angleEntry + angleEntry[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * walkSpeed;
    mVelocity.z = (angleEntry[2] + angleEntry[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * walkSpeed;
    return walkSpeed;
}

bool EnemyLikeLikeBase::isNearHome(sead::Vector3f* position, f32 range)
{
    f32 offsetX = position->x - mStartPosition.x;
    f32 offsetZ = position->z - mStartPosition.z;
    return range * range < offsetX * offsetX + offsetZ * offsetZ ? 0 : 1;
}

void EnemyLikeLikeBase::turnHome()
{
    sead::Vector3f toStart;
    f32 x;
    toStart.setSub(mStartPosition, mPosition);
    s32 startAngle = getAngle(toStart.x, toStart.z);
    u32 randomAngle = sPadMgr->mRandom.getU32(0xE38E38E);
    if ((s32)(randomAngle & 1) != 0) randomAngle = -randomAngle;
    mTargetAngle = randomAngle + startAngle;
    mTurnTimer = 0x96;
}

// Spits the player out; clearsEater also gives up the claim that only one Like Like may eat at a time.
void EnemyLikeLike::releasePlayer(bool clearsEater)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->belchByLikeLike();
    if (clearsEater) {
        ActorStageWork* stageWork = sActorMgr->mStageWork;
        s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
        sPlayerMgr2 = (PlayerMgr*)&stageWork->mEatingLikeLikeId;
        if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) sPlayerMgr2->unk0 = 0;
    }
}

// Counts the buttons and directions pressed this frame.
void EnemyLikeLikeBase::countStruggles()
{
    s32 pressedNum = 0;
    u32 buttons = sPadMgr->mPads[2].mBase.mPadTrig;
    if ((s32)(buttons & 1) != 0) pressedNum = 1;
    if ((s32)(buttons & 2) != 0) pressedNum++;
    if ((s32)(buttons & 16) != 0) pressedNum++;
    if ((s32)(buttons & 0x2000) != 0) pressedNum++;
    if ((s32)(buttons & 0x4000) != 0) pressedNum++;
    if ((s32)(buttons & 0x10000) != 0) pressedNum++;
    if ((s32)(buttons & 0x20000) != 0) pressedNum++;
    if ((s32)(buttons & 0x40000) != 0) pressedNum++;
    if ((s32)(buttons & 0x80000) != 0) pressedNum++;
    if ((s32)(buttons & 0x100000) != 0) pressedNum++;
    if ((s32)(buttons & 0x200000) != 0) pressedNum++;
    if ((s32)(buttons & 0x400000) != 0) pressedNum++;
    if ((s32)(buttons & 0x800000) != 0) pressedNum++;
    mIsStruggling = pressedNum != 0 ? 1 : 0;
    mStruggleNum = pressedNum + mStruggleNum;
}
