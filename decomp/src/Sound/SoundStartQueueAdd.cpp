#include "Sound/SoundStartQueueAdd.hpp"

#include "Sound/SndObjState.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void SoundStartQueue::add(SndObj* sound)
{
    ((sead::ListNode*)this)->insertFront((sead::ListNode*)((u8*)sound + mSoundsOffset));
    mSounds.mCount++;
}
