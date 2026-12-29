#include "Library/Sound/FxReverbParam.hpp"
#include "Library/Sound/ReverbFilterSize.hpp"
#include "Sound/FxReverb.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool nw::snd::FxReverb::setParam(nw::snd::FxReverbParam* param, s32 unused1, s32 unused2)
{
    f32 coloration = param->mColoration;
    if (!(coloration < 0.0f) && coloration <= 1.0f) {
        f32 damping = param->mDamping;
        if (!(damping < 0.0f) && damping <= 1.0f) {
            f32 earlyGain = param->mEarlyGain;
            if (!(earlyGain < 0.0f) && earlyGain <= 1.0f) {
                f32 fusedGain = param->mFusedGain;
                if (!(fusedGain < 0.0f) && fusedGain <= 1.0f) {
                    nn::snd::ReverbFilterSize* filterSize = param->mFilterSize;
                    if ((!filterSize || (filterSize->mCombLengths[0] != 0 && filterSize->mCombLengths[1] != 0 && filterSize->mAllPassLength != 0)) && (mIsInitialized != 1 || (param->mEarlyReflectionTime <= mMaxEarlyReflectionTime && param->mPreDelayTime <= mMaxPreDelayTime && (!filterSize || ((u32)filterSize->mCombLengths[0] <= (u32)mMaxFilterSize.mCombLengths[0] && (u32)filterSize->mCombLengths[1] <= (u32)mMaxFilterSize.mCombLengths[1] && (u32)filterSize->mAllPassLength <= (u32)mMaxFilterSize.mAllPassLength)) && (mIsMaxSurround || param->mIsSurround != 1)))) {
                        mChannelNum = !param->mIsSurround ? 2 : 4;
                        memcpy(&mParam, param, 0x22);
                        nn::snd::ReverbFilterSize* filterSize2 = mParam.mFilterSize;
                        if (filterSize2) {
                            s32 combLengths = filterSize2->mCombLengths[0];
                            s32 combLengths2 = filterSize2->mCombLengths[1];
                            mFilterSize.mAllPassLength = filterSize2->mAllPassLength;
                            mParam.mFilterSize = &mFilterSize;
                            mFilterSize.mCombLengths[0] = combLengths;
                            mFilterSize.mCombLengths[1] = combLengths2;
                        }
                        if (mIsInitialized == 1) updateCoefs();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
