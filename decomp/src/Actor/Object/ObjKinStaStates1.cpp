#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjKinSta::executeBound()
{
    f32 x;
    mPosition.setAdd(mPosition, mVelocity);
    f32 x5 = mVelocity.x;
    mVelocity.x = x5 + -x5 * 0.045f;
    f32 z = mVelocity.z;
    mVelocity.z = z + -z * 0.045f;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void ObjKinSta::executeErase()
{

}

void ObjKinSta::executeWater()
{
    if (!checkHitInRoom(mTouchShape, (ContactDelegate*)&mTouchDelegate, 0x100, NULL, NULL)) {
        playSE2(sead::SafeString("SE_KinSta_CHIRP_IN_WATER"), NULL);
        return;
    }
    mStateMachine.change(cState_WaitGetDemo);
}

void ObjKinSta::executeHarden()
{
    mIsHit = false;
    checkHitInRoom(mHitShape, (ContactDelegate*)&mTouchDelegate, 0x1600, NULL, NULL);
    if (mIsHit) mStateMachine.change(cState_Harden);
    if (sPlayerMgr->isPlayerState(0xAA)) mStateMachine.change(cState_HardenHand);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        playSE(sead::SafeString("SE_KinSta_HARDEN"), NULL);
        mStateMachine.change(cState_Stop);
    }
}

s32 ObjKinSta::collideWithGround()
{
    sead::Vector3f offset;
    f32 radius = field<f32>(mTouchShape, 0x58);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    mNormalSum.x = 0.0f;
    mNormalSum.y = 0.0f;
    mNormalSum.z = 0.0f;
    s32 isTouching = moveAndCollide(&offset, 0xD9F, radius);
    mPosition.setAdd(mPosition, mGroundMove);
    return isTouching;
}
