#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"

void nw::snd::internal::driver::MultiVoiceManager::free(nw::snd::internal::driver::MultiVoice* voice)
{
    mPriorityList.erase(&voice->mLink);
    mFreeList.insert(&mFreeList.mNode, &voice->mLink);
}
