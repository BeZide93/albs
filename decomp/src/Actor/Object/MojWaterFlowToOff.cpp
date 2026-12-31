#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MojWaterFlow.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Types.hpp"

void MojWaterFlow::executeToOff()
{
    u32 time = mDelayTimer.mTime;
    if (time < mDelayTimer.mDuration) {
        mDelayTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Off);
}

void MojWaterFlow::enterOn()
{
    AnimRequest request;
    Animator* materialAnimator = mMaterialAnimator;
    mCollider.mIsEnabled = true;
    if (materialAnimator) {
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mMaterialAnimator->play(&request);
    }
}
