#include "Actor/Npc/NpcShopManRentalStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Npc/NpcShopManRental.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void NpcShopManRental::enterItemSaleMove()
{
    playAnim(3, -1);
}

void NpcShopManRental::enterItemSaleWait()
{
    playAnim(0, -1);
}

void NpcShopManRental::enterEvAppearStart()
{
    playAnim(0xA, -1);
    mModel->mTiltBackRate = 0.0f;
    mAppearOffset = sNpcShopManRentalAppearOffset;
    mStateWaitFrames = 0x3C;
    mAppearWaitFrames = 0x3C;
}

void NpcShopManRental::executeEvOpenLookAtPlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    u8 talkPhase = mTalkPhase;
    if (talkPhase != 0 && talkPhase == 1) {
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        if (chaseRate(&mAngle, getAngle(toPlayer.x, toPlayer.z), 0x38E38E3, 0x7FFFFFFF, 0.1f)) mTalkPhase++;
    }
}

void NpcShopManRental::enterEvOpenSurprise()
{
    sead::Vector3f toPlayer;
    f32 x;
    playAnim(0, -1);
    mSurprisePosition = mPosition;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    moveByAngle(&mSurprisePosition, getAngle(toPlayer.x, toPlayer.z), -0.25f);
    mSpeed = 0.01f;
    mStateWaitFrames = 0x78;
}

void NpcShopManRental::executeEvOpenApproachPlayer()
{
    sead::Vector3f direction;
    f32 x;
    u8 talkPhase = mTalkPhase;
    if (talkPhase == 0) {
        direction.setSub(mSurprisePosition, mPosition);
        if (chaseRate(&mAngle, getAngle(direction.x, direction.z), 0x38E38E3, 0x7FFFFFFF, 0.1f)) mTalkPhase++;
    } else if (talkPhase == 1 && isAnimEnd()) {
        playAnim(5, -1);
    }
}

void NpcShopManRental::enterEvOpenLookAtPlayer()
{
    playAnim(0, -1);
    mNpcFlags &= ~4;
}

void NpcShopManRental::enterEvOpenApproachPlayer()
{
    playAnim(3, -1);
    playAnim(4, -1);
    mSpeed = 0.0f;
    mSurprisePosition = mPosition;
    mSurprisePosition.z += 1.0f;
    mNpcFlags |= 4;
}
