#include "Sound/SoundHandle.hpp"

#include "Raw.hpp"
#include "Sound/SndObjState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

SoundHandle::SoundHandle()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mSndObj = NULL;
    mStartInfo.mEnableFlags = 0;
    mStartInfo.mSequenceSoundInfo.mSequenceFile = NULL;
    mStartInfo.mSequenceSoundInfo.mStartLabel = NULL;
    mStartInfo.mSequenceSoundInfo.mBankIds[0] = -1;
    mStartInfo.mSequenceSoundInfo.mBankIds[1] = -1;
    mStartInfo.mSequenceSoundInfo.mBankIds[2] = -1;
    mStartInfo.mStreamFilePath = NULL;
    mStartInfo.mSequenceSoundInfo.mBankIds[3] = -1;
    mStartInfo.mWaveFile = NULL;
    field<s32>(this, 0x4C) = 0;
    field<u8>(this, 0x50) = 0;
    field<u8>(this, 0x51) = -1;
    mStartInfo.mStopCallback = NULL;
}

SoundHandle::~SoundHandle()
{
    SndObj* sndObj = mSndObj;
    if (sndObj) {
        sndObj->detachHandle(this);
        mSndObj = NULL;
        mStartInfo.mEnableFlags = 0;
    }
}
