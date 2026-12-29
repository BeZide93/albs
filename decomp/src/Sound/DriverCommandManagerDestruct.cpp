#include "Sound/AudioRenderer.hpp"

nw::snd::internal::DriverCommandManager* nw::snd::internal::DriverCommandManager::destruct()
{
    mReplyQueue.finalize();
    mReplyQueue.destruct();
    ((sead::BlockingQueue*)this)->finalize();
    ((sead::BlockingQueue*)this)->destruct();
    return this;
}

void sead::BlockingQueue::destruct()
{
    mLock.mLockCount = -1;
}
