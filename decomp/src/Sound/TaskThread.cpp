#include "Sound/TaskThread.hpp"

#include "Sound/AudioRenderer.hpp"
#include "Sound/TaskManager.hpp"

void nw::snd::internal::TaskThread::run()
{
    while (!mIsFinishing) {
        nw::snd::internal::TaskManager::getInstance()->waitForTask();
        if (mIsFinishing) break;
        mLock.enter();
        nw::snd::internal::TaskManager::getInstance()->executeTasks();
        mLock.leave();
        nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->recvCommandReply();
    }
}
