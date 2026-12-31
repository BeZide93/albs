#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojSwitchWater.hpp"
#include "Event/WaitEvent.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojSwitchWater::executeEvent()
{
    f32 speed;
    AnimTrack* levelTrack;
    if ((s32)mStateMachine.mTimer == 0x4B) {
        if (mIsAtLimit) return;
        s32 waterLevel = mWaterLevel;
        if (!mIsRaising) {
            if (waterLevel == 0) {
                AnimTrack* tracks = mLevelAnimator->mTracks;
                if (tracks->mFrame != 15.0f) {
                    tracks->mFrame = 15.0f;
                    tracks->mIsFrameSet = true;
                }
                playSE(sead::SafeString("SE_SwitchWatter_SHINE_Lv0"), NULL);
            } else if (waterLevel == 1) {
                AnimTrack* tracks2 = mLevelAnimator->mTracks;
                if (tracks2->mFrame != 35.0f) {
                    tracks2->mFrame = 35.0f;
                    tracks2->mIsFrameSet = true;
                }
                playSE(sead::SafeString("SE_SwitchWatter_SHINE_Lv1"), NULL);
            }
            speed = -1.0f;
            levelTrack = mLevelAnimator->mTracks;
        } else {
            if (waterLevel == 1) {
                AnimTrack* tracks4 = mLevelAnimator->mTracks;
                if (tracks4->mFrame != 0.0f) {
                    tracks4->mFrame = 0.0f;
                    tracks4->mIsFrameSet = true;
                }
                playSE(sead::SafeString("SE_SwitchWatter_SHINE_Lv1"), NULL);
            } else if (waterLevel == 2) {
                AnimTrack* tracks5 = mLevelAnimator->mTracks;
                if (tracks5->mFrame != 15.0f) {
                    tracks5->mFrame = 15.0f;
                    tracks5->mIsFrameSet = true;
                }
                playSE(sead::SafeString("SE_SwitchWatter_SHINE_Lv2"), NULL);
            }
            speed = 1.0f;
            levelTrack = mLevelAnimator->mTracks;
        }
        levelTrack->mSpeed = speed;
    }
    if ((s32)mStateMachine.mTimer >= 0x78) {
        mWaitEvent->requestEnd();
        if (!mIsAtLimit && mFlagNums[0] != 0 && mFlagNums[1] != 0) setFlag(!mIsRaising ? 1 : 0, true);
        mStateMachine.change(cState_Move);
    }
}

void MojSwitchWater::executeReset()
{
    f32 x;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        setup(1, mPosition.x, mPosition.y, mPosition.z, 1.2f, 0.015f);
        mStateMachine.change(cState_Wait);
    }
}
