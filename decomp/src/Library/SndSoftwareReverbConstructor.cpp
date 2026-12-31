#include "Library/SndSoftwareReverbConstructorParts.hpp"

#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Types.hpp"

nn::snd::SoftwareReverb::SoftwareReverb()
{
    mParam.mEarlyReflectionTime = 0x3C;
    mParam.mFusedTime = 0xFA0;
    mParam.mPreDelayTime = 0x64;
    mParam.mColoration = 0.5f;
    mParam.mDamping = 0.4f;
    mParam.mFilterSize = &sDefaultReverbFilterSize;
    mParam.mEarlyGain = 0.6f;
    mParam.mFusedGain = 0.4f;
    mParam.mUsesHighPassDamping = false;
    mWorkBuffer = 0;
    s32 combLengths2 = sDefaultReverbFilterSize.mCombLengths[0];
    s32 combLengths = sDefaultReverbFilterSize.mCombLengths[1];
    s32 allPassLength = sDefaultReverbFilterSize.mAllPassLength;
    mEarlyGain = 0;
    mFilterSize.mAllPassLength = allPassLength;
    mFusedGain = 0;
    mInputCoef = 0;
    mDampingCoef = 0;
    mFilterSize.mCombLengths[0] = combLengths2;
    mFilterSize.mCombLengths[1] = combLengths;
    mMaxFilterSize.mCombLengths[0] = 0xBE0;
    mMaxFilterSize.mCombLengths[1] = 0xE60;
    mMaxFilterSize.mAllPassLength = 0x820;
    mIsInitialized = false;
    mEarlyLength = 0xA0;
    mEarlyPosition = 0;
    mPreDelayLength = 0xA0;
    mPreDelayPosition = 0;
    mCombLengths[0] = 0xA0;
    mCombPositions[0] = 0;
    mCombGains[0] = 0;
    mCombLengths[1] = 0xA0;
    mCombPositions[1] = 0;
    mCombGains[1] = 0;
    mAllPassLength = 0xA0;
    mAllPassPosition = 0;
    mAllPassGain = 0;
    mEarlyLines[0] = NULL;
    mPreDelayLines[0] = NULL;
    mCombLines[0][0] = NULL;
    mCombLines[0][1] = NULL;
    mAllPassLines[0] = NULL;
    unk8C = 0;
    mFilterStates[0] = 0;
    mEarlyLines[1] = NULL;
    mPreDelayLines[1] = NULL;
    mCombLines[1][0] = NULL;
    mCombLines[1][1] = NULL;
    mAllPassLines[1] = NULL;
    unk90 = 0;
    mFilterStates[1] = 0;
    mEarlyLines[2] = NULL;
    mPreDelayLines[2] = NULL;
    mCombLines[2][0] = NULL;
    mCombLines[2][1] = NULL;
    mAllPassLines[2] = NULL;
    unk94 = 0;
    mFilterStates[2] = 0;
    mEarlyLines[3] = NULL;
    mPreDelayLines[3] = NULL;
    mCombLines[3][0] = NULL;
    mCombLines[3][1] = NULL;
    mAllPassLines[3] = NULL;
    unk98 = 0;
    mFilterStates[3] = 0;
}
