#include "Sound/SndObjState.hpp"
#include "Sound/SoundSource.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

SoundGroup* SoundGroupMgr::create(s32 soundId, SndObj* sound)
{
    SoundGroup* result = (SoundGroup*)mFree.mCount;
    if (result) {
        sead::ListNode* listNode = ((sead::ListImpl*)&mFree)->popFront();
        SoundGroup* group = listNode ? (SoundGroup*)((u8*)listNode + -mFree.mOffset) : NULL;
        mUsed.mStartEnd.insertFront((sead::ListNode*)((u8*)group + mUsed.mOffset));
        mUsed.mCount++;
        group->mSoundId = soundId;
        group->add(sound);
        result = group;
    }
    return result;
}
