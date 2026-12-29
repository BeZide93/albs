#include "Raw.hpp"
#include "Sound/SoundTask.hpp"
#include "Sound/TaskState.hpp"
#include "Types.hpp"

nw::snd::internal::Task::Task()
{
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mFinishedEvent.unk0 = 0;
    field<s32>(this, 0x10) = 0;
    mFinishedEvent.initialize(true);
    mState = cTaskState_Free;
    mId = 0;
    mFinishedEvent.signal();
}

nw::snd::internal::Task::~Task()
{

}
