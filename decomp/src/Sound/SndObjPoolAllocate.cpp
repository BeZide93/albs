#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

SndObj* SoundMgr::allocateSndObj()
{
    return mSndObjPool->allocate();
}

SndObj* SndObjPool::allocate()
{
    s32 count = mFree.mCount;
    if (count != 0) {
        sead::ListNode* listNode = ((sead::ListImpl*)&mFree)->popFront();
        if (listNode) {
            s32 offset = mFree.mOffset;
            if ((u32)(s32)listNode != (u32)offset) {
                mUsed.mStartEnd.insertFront((sead::ListNode*)((u8*)listNode + mUsed.mOffset - offset));
                mUsed.mCount++;
                count = (s32)((u8*)listNode + -offset);
                return (SndObj*)count;
            }
        }
        return NULL;
    }
    return (SndObj*)count;
}
