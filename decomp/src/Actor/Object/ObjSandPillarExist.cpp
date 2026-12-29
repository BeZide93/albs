#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

void ObjSandPillar::executeExist()
{
    updateModel();
    if (mIsBreakRequested) {
        if (!mIsBreaking) {
            mIsBreaking = true;
            mBody->mShape = mBreakShape;
        }
        if (mHasBody) {
            Animator* animator = mAnimator;
            f32 frame = animator->mTracks->mFrame;
            if (frame < 60.0f) {
                AnimTrack* tracks = animator->mTracks;
                if (tracks->mIsLoop) goto L2E;
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (!(frame <= 0.0f)) goto L2E;
                } else if (frame != tracks->mEndFrame) {
                    goto L2E;
                }
            }
            removeBodies();
        }
    }
L2E:;
    if (mIsPlayers) {
        bool isInterrupted = mIsInterrupted;
        if ((u32)mFrameCounter >= 5) {
            if (isInterrupted && mHasBody) mIsInterrupted = false;
        } else if (!isInterrupted && !sPlayerMgr->isPlayerState(0x54) && !sPlayerMgr->isPlayerState(0x55)) {
            mIsInterrupted = true;
        }
    }
    if (mIsRisen && mIsInterrupted && !mHasBody) mStateMachine.change(cState_DestroyWait);
}
