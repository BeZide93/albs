#include "Actor/Player/PlayerStateMgrNextRoom.hpp"

#include "Actor/AreaChangeClip.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerStateMgr::setNextRoom(RoomExit* exit, sead::Vector3f* position)
{
    sead::Vector3f direction;
    f32 exitSine;
    f32 exitCosine;
    sead::Vector3f toExit;
    f32 x;
    if (canLeave(false)) {
        sinCos(&exitSine, &exitCosine, exit->mAngle);
        toExit.setSub(exit->mPosition, mPlayer->mPosition);
        f32 distance = exitSine * toExit.x + 0.0f * toExit.y + exitCosine * toExit.z;
        if (!(distance > 0.0f)) distance = -distance;
        direction.setSub(exit->mPosition, *position);
        direction.y = 0.0f;
        direction.normalize();
        mHasNextRoom = true;
        mIsNextRoomInStage = true;
        mNextRoom.mPosition = exit->mPosition;
        field<s32>(this, 0xE8) = field<s32>(exit, 0xC);
        field<s32>(this, 0xEC) = field<s32>(exit, 0x10);
        field<s32>(this, 0xF0) = field<s32>(exit, 0x14);
        mNextRoom.mAngle = exit->mAngle;
        mNextRoom.unk1C = exit->unk1C;
        mNextRoom.mRoom = (u16)exit->mRoom;
        mNextRoom.unk20 = exit->unk20;
        mNextRoom.unk22 = exit->unk22;
        mNextRoom.unk24 = exit->unk24;
        mNextRoomDirection = direction;
        mNextRoomDistance = distance;
    }
}

void PlayerMgr::damageWithElectricity(s32 damage)
{
    mStateMgr->damageWithElectricity(damage);
}

bool PlayerStateMgr::damageWithElectricity(s32 damage)
{
    if (mModelEffect.mIsInvincible || mPlayer->isDead() || (sPlayerStateInfos[mState].mFlags & 0x100) != 0) return false;
    PlayerState* currentState = mCurrentState;
    currentState->onDamage();
    s32 lifeChange = mPlayer->getDamage(damage);
    mPlayer->addLife(lifeChange, 1);
    mCurrentState->changeState(cPlayerState_DamageBiriBiri);
    return true;
}

bool PlayerMgr::startDamageGrab()
{
    return mStateMgr->startDamageGrab();
}

bool PlayerStateMgr::startDamageGrab()
{
    s32 isStarted;
    if (!mPlayer->isDead() && sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_StageChange && bits(mPlayer->mWallInfo.mScale) == 0x3F800000 && mCurrentState->changeState(cPlayerState_DamageGrab)) {
        isStarted = 1;
    } else {
        isStarted = 0;
    }
    return isStarted;
}
