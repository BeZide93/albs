#include "Sound/NewSoundList.hpp"

#include "Sound/NewSoundListIsPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void NewSoundList::pushFront(SndObj* sound)
{
    ((sead::ListNode*)this)->insertFront((sead::ListNode*)((u8*)sound + mOffset));
    mList.mCount++;
}
