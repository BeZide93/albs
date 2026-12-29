#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

// 0 if the player doesn't have it.
s32 PlayerMgr::getItemLevel(s32 item)
{
    return mPlayer->mItems.mLevels[item];
}

u8 PlayerMgr::getBossKeyNum()
{
    return mPlayer->mItems.mBossKeyNum;
}

bool PlayerMgr::isBlinking()
{
    s32 blinkFrames = mStateMgr->mBlinkFrames;
    if (blinkFrames != 0) blinkFrames = 1;
    return blinkFrames;
}

void PlayerMgr::getMove(sead::Vector3f* outMove)
{
    PlayerObject* player = mPlayer;
    outMove->setSub(player->mPosition, player->mPrevPosition);
}

bool PlayerMgr::isEnteringWall()
{
    return (u16)mStateMgr->mState == 0x67 ? 1 : 0;
}

bool PlayerMgr::isGuarded(sead::Vector3f* attackDirection, sead::Vector3f* hitPosition, s32 flags, ColliderAttr* attr)
{
    return mStateMgr->isGuarded(attackDirection, hitPosition, flags, attr);
}

u8* PlayerMgr::getGroundMaterial()
{
    return (u8*)&mMover->mGround.mMaterial;
}

s32 PlayerMgr::getSmallKeyNum()
{
    return mPlayer->mItems.mSmallKeyNum;
}

bool PlayerMgr::isPreparingWallOut()
{
    s16 state = mStateMgr->mState;
    return state != 0x68 && state != 0x69 && state != 0x6A ? 0 : 1;
}

u8 PlayerMgr::getKinStaTotal()
{
    return mPlayer->mItems.mKinStaTotal;
}
