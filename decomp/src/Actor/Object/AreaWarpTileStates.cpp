#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/AreaWarpTile.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Types.hpp"

void AreaWarpTile::executeEntrance()
{
    if (!mIsArmed) {
        if (getPlayerDistanceSq_00521238() > 1.0f) mIsArmed = true;
    } else {
        checkHitInRoom(mShape, (ContactDelegate*)&mPlayerContactDelegate, 0x100, NULL, NULL);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void AreaWarpTile::enterExit()
{
    s32 effect[2];
    if (getPlayerDistanceSq_00521238() < 1.0f) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Come");
    }
}

void AreaWarpTile::enterEntrance()
{
    AnimRequest animRequest;
    mIsArmed = false;
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    registerEventReceiver();
}
