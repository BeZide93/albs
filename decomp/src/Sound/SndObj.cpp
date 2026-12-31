#include "Library/CameraActivate.hpp"
#include "Raw.hpp"
#include "Sound/Fader.hpp"
#include "Sound/FaderCallback.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_0010D0C0();
extern s32 data_006A44DC;
extern s32 data_006A44E0;
extern s32 data_006A44E4;
extern s32 data_006A44E8;
extern s32 data_006A44EC;
extern s32 data_006A44F0;
extern s32 data_006A44F4;
extern s32 data_006A44F8;
extern s32 data_006A44FC;
extern s32 data_006A4500;

SndObj::SndObj()
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    mOwnHandle.mSound = NULL;
    mHandle = &mOwnHandle;
    mSource = NULL;
    mOwner = NULL;
    mStartResult = 0xFF;
    mStartInfo.mEnableFlags = 0;
    mStartInfo.mSequenceSoundInfo.mSequenceFile = NULL;
    mStartInfo.mSequenceSoundInfo.mBankIds[0] = -1;
    mStartInfo.mSequenceSoundInfo.mStartLabel = NULL;
    mStartInfo.mSequenceSoundInfo.mBankIds[1] = -1;
    mStartInfo.mSequenceSoundInfo.mBankIds[2] = -1;
    mStartInfo.mSequenceSoundInfo.mBankIds[3] = -1;
    mStartInfo.mStreamFilePath = NULL;
    mStartInfo.mWaveFile = NULL;
    field<s32>(this, 0x6C) = 0;
    field<u8>(this, 0x70) = 0;
    field<u8>(this, 0x71) = -1;
    mStartInfo.mStopCallback = NULL;
    mParamFaders.mPtrNum = 0;
    mParamFaders.mPtrNumMax = 0;
    mParamFaders.ptrs() = NULL;
    field<s32>(this, 0x88) = 0;
    field<s32>(this, 0x8C) = 0;
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x90, (void*)&func_0010D0C0, 16, 5);
    mSoundId = -1;
    mBaseSoundId = -1;
    mStartDelay = 0;
    mBaseStartDelay = 0;
    mGroupDelay = 0;
    mStopDelay = 0xFFFFFF;
    mStopFadeFrames = 0;
    mPlayFrames = 0;
    mVolume = 1.0f;
    mAppliedVolume = 1.0f;
    mIsStarted = false;
    mIsWaiting = false;
    mIsStartSuspended = false;
    mIsPrepared = false;
    mIsPaused = false;
    mIsHeld = false;
    mIsGroupHandled = false;
    unk10F = 0;
    mUsesOtherHandle = false;
    mIsSoundIdChanged = false;
    mStartable = NULL;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLowPassFilterFrequency = 0.0f;
    mMainSend = 0.0f;
    mFxSendA = 0.0f;
    mFxSendB = 0.0f;
    mTempoRatio = 1.0f;
    s32 v2 = data_006A44DC;
    s32 v3 = data_006A44E0;
    field<s32>(this, 0x94) = (s32)this;
    field<s32>(this, 0x98) = v2;
    field<s32>(this, 0x9C) = v3;
    s32 v4 = data_006A44E4;
    s32 v5 = data_006A44E8;
    field<s32>(this, 0xA4) = (s32)this;
    field<s32>(this, 0xA8) = v4;
    field<s32>(this, 0xAC) = v5;
    s32 v6 = data_006A44EC;
    s32 v7 = data_006A44F0;
    field<s32>(this, 0xB4) = (s32)this;
    field<s32>(this, 0xB8) = v6;
    field<s32>(this, 0xBC) = v7;
    s32 v8 = data_006A44F4;
    s32 v9 = data_006A44F8;
    field<s32>(this, 0xC4) = (s32)this;
    field<s32>(this, 0xC8) = v8;
    field<s32>(this, 0xCC) = v9;
    s32 v10 = data_006A44FC;
    s32 v11 = data_006A4500;
    field<s32>(this, 0xD4) = (s32)this;
    field<s32>(this, 0xD8) = v10;
    field<s32>(this, 0xDC) = v11;
    void* p2 = operator new[](0x8C, NULL, 4);
    if (p2) {
        s32 v13 = 0;
        s32 i = 4;
        field<s32>(this, 0x88) = (s32)p2;
        do {
            i--;
            field<s32>(p2, v13 * 4) = (s32)((u8*)p2 + v13 * 4 + 0x18);
            v13 += 6;
        } while (i != 0);
        field<s32>(p2, 0x60) = 0;
        field<s32>(this, 0x8C) = (s32)p2;
        ((sead::PtrArrayImpl*)&mParamFaders)->setBuffer(5, (u8*)p2 + 0x78);
    }
    bool v15 = sead::isRoomInPtrArray((sead::PtrArrayImpl*)&mParamFaders, 0, 5);
    if (v15) {
        s32 ptrNum = mParamFaders.mPtrNum;
        if (ptrNum > 0) {
            Fader** p3 = mParamFaders.ptrs();
            memmove(&p3[5], p3, ptrNum << 2);
        }
        s32 j = 0;
        do {
            Fader* fader = (Fader*)field<s32>(this, 0x88);
            if (fader) {
                field<s32>(this, 0x88) = field<s32>(fader, 0x0);
                new (fader) Fader(1.0f);
            }
            s32 v18 = j;
            j++;
            mParamFaders.ptrs()[v18] = fader;
        } while (j < 5);
        mParamFaders.mPtrNum += 5;
    }
    for (s32 k = 0; k < 5; k++) {
        (mParamFaders.at(k))->set(0, 0.0f);
    }
    s32 m = 0;
    do {
        Fader* fader4 = mParamFaders.at(m);
        s32 v21 = (s32)((u8*)this + safeIndex(m, 5) * 16 + 0x90);
        m++;
        fader4->mCallback = (FaderCallback*)v21;
    } while (m < 5);
}

void GameSound3DEngine::startScreenBased()
{
    mIsScreenBased = true;
}
