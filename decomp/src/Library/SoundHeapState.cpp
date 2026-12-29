#include "Library/AudioDataHeap.hpp"
#include "Library/SoundHeap.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nw::snd::SoundHeap::loadState(s32 level)
{
    mLock.enter();
    mFrameHeap.loadState(level);
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->waitCommandReply(instance->flushCommand(true));
    mLock.leave();
}

s32 sead::AudioDataHeap::getCurrentLevel()
{
    mLock.enter();
    s32 level = mFrameHeap.saveState();
    mLock.leave();
    return level;
}
