#include "Sound/SoundSourceMgrFree.hpp"

#include "Sound/SoundSource.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void SoundSourceMgr::free(SoundSource* source)
{
    source->stopAll();
    ((sead::ListNode*)((u8*)source + mUsed.mOffset))->erase();
    mUsed.mCount--;
    mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)source + mFree.mOffset));
    mFree.mCount++;
}

void SoundSourceFxSendSetter::set(f32 value)
{
    SoundSourceMgr* mgr = mMgr;
    SoundSource** p = mgr->mSources.ptrs();
    SoundSource** end = &p[mgr->mSources.mPtrNum];
    while (p != end) {
        (*p)->setFxSend(value);
        p = &p[1];
    }
}
