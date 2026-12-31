#include "Sound/StreamSoundLoaderRequest.hpp"

#include "Raw.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/TaskManager.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundLoader::requestLoadData(void** bufferAddresses, u32 blockIndex, s32 startOffset, s32 priority)
{
    void* memory = mLoadTaskPool.allocImpl();
    nw::snd::internal::driver::StreamDataLoadTask* task = NULL;
    if (memory) {
        __aeabi_memclr(memory, sizeof(nw::snd::internal::driver::StreamDataLoadTask));
        task = new (memory) nw::snd::internal::driver::StreamDataLoadTask();
    }
    task->mLoader = this;
    task->mId = (u32)this;
    task->mBlockIndex = blockIndex;
    task->mStartOffset = startOffset;
    for (u32 channel = 0; channel < mChannelCount; channel++) task->mBuffers[channel] = bufferAddresses[channel];
    mLoadTasks.insert(&mLoadTasks.mNode, &task->mLoaderLink);
    nw::snd::internal::TaskManager::getInstance()->appendTask(task, (u8)priority);
}
