#include "Actor/Player/PlayerMoverSafePoint.hpp"

#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void PlayerMover::restoreOldSafePoint()
{
    mSafePoint.mPosition = mOldSafePoints[0].mPosition;
    mSafePoint.mPrevPosition = mOldSafePoints[0].mPrevPosition;
    mSafePoint.mLocation = mOldSafePoints[0].mLocation;
    mSafePoint.mIsInWater = mOldSafePoints[0].mIsInWater;
}

void PlayerMover::enterStage()
{
    sead::Vector3f sweepOffset;
    sead::Vector3f sweepStart;
    f32 z;
    f32 x;
    f32 y;
    if (bits(mWallInfo->mScale) == 0x3F800000) {
        PlayerObject* player = mPlayer;
        z = player->mPosition.z;
        x = player->mPosition.x;
        y = player->mPosition.y;
        mSafePoint.mPosition.z = z;
        mSafePoint.mPosition.x = x;
        mSafePoint.mPosition.y = y;
        f32 x2 = mSafePoint.mPosition.x;
        f32 y2 = mSafePoint.mPosition.y;
        mSafePoint.mPrevPosition.z = z;
        mSafePoint.mPrevPosition.x = x2;
        mSafePoint.mPrevPosition.y = y2;
        mSafePoint.mLocation = sStageMgr->mLocation;
        mSafePoint.mIsInWater = false;
        mFallbackPoint.mPosition = mSafePoint.mPosition;
        mFallbackPoint.mPrevPosition = mSafePoint.mPrevPosition;
        s32 i = 0;
        mFallbackPoint.mIsInWater = false;
        do {
            s32 oldPoint = (s32)((u8*)this + i * 40);
            field<f32>(oldPoint, 0x90) = mSafePoint.mPosition.x;
            i++;
            field<s32>(oldPoint, 0x94) = bits(mSafePoint.mPosition.y);
            field<s32>(oldPoint, 0x98) = bits(mSafePoint.mPosition.z);
            field<s32>(oldPoint, 0x9C) = bits(mSafePoint.mPrevPosition.x);
            field<s32>(oldPoint, 0xA0) = bits(mSafePoint.mPrevPosition.y);
            field<s32>(oldPoint, 0xA4) = bits(mSafePoint.mPrevPosition.z);
            copy<3>((void*)(oldPoint + 0xA8), &mSafePoint.mLocation);
            field<u8>(oldPoint, 0xB4) = 0;
        } while (i < 4);
    }
    mGrip = 0.0f;
    mGravityRate = 1.0f;
    mBodyCheckAhead = 0.0f;
    mFrescoAnimTimer = 0;
    mIsJumping = false;
    mIgnoresMaterial = false;
    mIsRadiusSmall = false;
    clearContacts();
    resetFrame();
    mPrevGround.reset();
    mGround.reset();
    PlayerObject* player2 = mPlayer;
    sweepOffset.x = 0.0f;
    sweepOffset.y = 0.5f;
    sweepOffset.z = 0.0f;
    sweepStart.setAdd(player2->mPosition, sweepOffset);
    mSweepStart = sweepStart;
}
