#include "Library/Sound/FxDelayParam.hpp"
#include "Raw.hpp"
#include "Sound/FxDelay.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool nw::snd::FxDelay::setParam(nw::snd::FxDelayParam* param)
{
    f32 damping = param->mDamping;
    if (!(damping < 0.0f) && damping <= 1.0f) {
        f32 feedbackGain = param->mFeedbackGain;
        if (!(feedbackGain < 0.0f) && feedbackGain <= 1.0f && (mIsInitialized != 1 || (param->mDelayTime <= mMaxDelayTime && (mIsMaxSurround || param->mIsSurround != 1)))) {
            s32 v = (s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(param->mDelayTime * 0x3E8))) >> 32);
            mDelayFrames = (u32)v >> 0xC;
            if ((s32)((u32)v >> 0xC) == 0) mDelayFrames = 1;
            mChannelNum = !param->mIsSurround ? 2 : 4;
            mFeedbackCoef = toInt(param->mFeedbackGain * 128.0f);
            f32 damping2 = param->mDamping;
            if (damping2 > 0.95f) damping2 = 0.95f;
            mInputCoef = toInt((1.0f - damping2) * 128.0f);
            mDampingCoef = toInt(damping2 * 128.0f);
            memcpy(&mParam, param, 0xD);
            return true;
        }
    }
    return false;
}
