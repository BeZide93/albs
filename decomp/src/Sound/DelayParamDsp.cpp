#include "Sound/DelayParamDsp.hpp"


sead::DelayParamDsp::DelayParamDsp()
{
    mParam.mDelayTime = 0xFA;
    mParam.mFeedbackGain = 0.4f;
    mParam.mDamping = 0.5f;
    mParam.mIsSurround = false;
}
