#include "Sound/SoundThreadProfile.hpp"

#include "Library/SndVoiceManager.hpp"
#include "Library/Sound/SoundThreadLoadRecord.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThread::recordProfile(nn::os::Tick* ticks)
{
    if (mIsProfiling == 1) {
        s32 v = field<s32>(ticks, 0x0);
        s32 v2 = field<s32>(this, 0x0);
        s32 v3 = field<s32>(ticks, 0x4) + field<s32>(this, 0x4) + ((u32)(v + v2) < (u32)v2);
        field<s32>(this, 0x0) = v + v2;
        field<s32>(this, 0x4) = v3;
        mProfiledFrameCount++;
        s32 dspCycles = nn::snd::getDspCycles();
        mTotalDspCycles = dspCycles + mTotalDspCycles;
        if (mIsLoadMeasured == 1) {
            s32 v5 = field<s32>(ticks, 0x0);
            s32 v6 = field<s32>(ticks, 0x4);
            s32 v7 = (s32)(((s64)((u64)(u32)v5 * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v8 = (s32)((s64)((u64)(u32)v6 * (u32)(s32)(s32)0xBAD34AEE));
            s32 v9 = v6 * 0 + ((v6 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v6 * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
            s32 v10 = (s32)(join(v8, v9) + (s64)((u64)(u32)3 * (u32)v5));
            s32 v11 = (s32)((join(v8, v9) + (s64)((u64)(u32)3 * (u32)v5)) >> 32) + ((s32)((s64)((u64)(u32)v6 * (u32)3)) + ((u32)(v7) < (u32)v7)) + ((u32)(v10 + v7) < (u32)v7);
            s32 v12 = (s32)((s64)((u64)(u32)v11 * (u32)(s32)(s32)0xE353F7CF));
            s32 v13 = (v10 + v7) * 0 + (0 * (s32)0xE353F7CF + (s32)(((s64)((u64)(u32)(v10 + v7) * (u32)(s32)(s32)0xE353F7CF)) >> 32));
            s32 v14 = v11 * 0 + ((v11 >> 0x1F) * (s32)0xE353F7CF + (s32)(((s64)((u64)(u32)v11 * (u32)(s32)(s32)0xE353F7CF)) >> 32)) + ((u32)(v12 + v13) < (u32)v13);
            s32 v15 = (s32)((s64)((u64)(u32)v11 * (u32)0x20C49BA5));
            s32 v16 = (v10 + v7) * 0 + (0 * 0x20C49BA5 + (s32)(((s64)((u64)(u32)(v10 + v7) * (u32)0x20C49BA5)) >> 32)) + ((u32)(v12 + v13 + (s32)((s64)((u64)(u32)(v10 + v7) * (u32)0x20C49BA5))) < (u32)(s32)((s64)((u64)(u32)(v10 + v7) * (u32)0x20C49BA5)));
            s32 v17 = (v16 >> 0x1F) + (v14 >> 0x1F) + ((u32)(v16 + v14) < (u32)v14) + (v11 * 0 + ((v11 >> 0x1F) * 0x20C49BA5 + (s32)(((s64)((u64)(u32)v11 * (u32)0x20C49BA5)) >> 32))) + ((u32)(v16 + v14 + v15) < (u32)v15);
            s32 v18 = (u32)(v16 + v14 + v15) >> 7 | v17 << 0x19;
            f32 load = flt(__aeabi_l2f(join(v18 + ((u32)v11 >> 0x1F), (v17 >> 7) + ((u32)(v18 + ((u32)v11 >> 0x1F)) < (u32)((u32)v11 >> 0x1F))))) * 0.02045408f;
            if (load < 0.0f || load > 100.0f) mInvalidLoadCount++;
            f32 maxLoad = mMaxLoad;
            if (maxLoad < load) maxLoad = load;
            mMaxLoad = maxLoad;
            if (toInt(load) < 0x65) {
                s32 histogramSlot = (s32)((u8*)this + toInt(load) * 4 + 0x10);
                field<s32>(histogramSlot, 0x8)++;
            }
            mLoadSampleCount++;
            mTotalLoad += load;
            nw::snd::internal::driver::SoundThreadLoadRecord* loadRecords = mLoadRecords;
            if (loadRecords) {
                s32 loadRecordCount = mLoadRecordCount;
                if (mLoadRecordCapacity > loadRecordCount) {
                    nw::snd::internal::driver::SoundThreadLoadRecord* record = &loadRecords[loadRecordCount];
                    record->mVoiceCount = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getVoiceNum();
                    field<u8>(record, 0x5) = field<s32>(this, 0x1FC);
                    record->mLoad = load;
                    mLoadRecordCount++;
                }
            }
            field<s32>(this, 0x1FC) = 0;
        }
    }
}
