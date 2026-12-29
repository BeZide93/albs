#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/Sound/ReverbFilterSize.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxSoftwareReverb.hpp"
#include "Types.hpp"

bool nn::snd::SoftwareReverb::setParam(nn::snd::ReverbParam* param)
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
                    if (!filterSize || (filterSize->mCombLengths[0] != 0 && filterSize->mCombLengths[1] != 0 && filterSize->mAllPassLength != 0)) {
                        bool isInitialized = mIsInitialized;
                        if (isInitialized != 1 || ((u32)param->mEarlyReflectionTime <= (u32)mMaxEarlyReflectionTime && (u32)param->mPreDelayTime <= (u32)mMaxPreDelayTime && (!filterSize || ((u32)filterSize->mCombLengths[0] <= (u32)mMaxFilterSize.mCombLengths[0] && (u32)filterSize->mCombLengths[1] <= (u32)mMaxFilterSize.mCombLengths[1] && (u32)filterSize->mAllPassLength <= (u32)mMaxFilterSize.mAllPassLength)))) {
                            s32 earlyReflectionTime = param->mEarlyReflectionTime;
                            s32 fusedTime = param->mFusedTime;
                            s32 preDelayTime = param->mPreDelayTime;
                            f32 coloration2 = param->mColoration;
                            f32 damping2 = param->mDamping;
                            f32 earlyGain2 = param->mEarlyGain;
                            mParam.mFilterSize = filterSize;
                            mParam.mEarlyReflectionTime = earlyReflectionTime;
                            mParam.mFusedTime = fusedTime;
                            mParam.mPreDelayTime = preDelayTime;
                            mParam.mColoration = coloration2;
                            mParam.mDamping = damping2;
                            mParam.mEarlyGain = earlyGain2;
                            mParam.mFusedGain = fusedGain;
                            field<s32>(this, 0x24) = field<s32>(param, 0x20);
                            if (filterSize) {
                                s32 combLengths = filterSize->mCombLengths[0];
                                s32 combLengths2 = filterSize->mCombLengths[1];
                                mFilterSize.mAllPassLength = filterSize->mAllPassLength;
                                mParam.mFilterSize = &mFilterSize;
                                mFilterSize.mCombLengths[0] = combLengths;
                                mFilterSize.mCombLengths[1] = combLengths2;
                            }
                            if (isInitialized == 1) updateCoefs();
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
