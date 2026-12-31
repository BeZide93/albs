#include "Sound/SoundThreadCallbacks.hpp"

#include "Sound/SoundLink.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThread::userCallback(nw::snd::internal::driver::SoundThread* thread)
{
    if (thread->mUserCallback == 0) return;
    ((void (*)(s32))thread->mUserCallback)(thread->mUserCallbackArg);
}

void nw::snd::internal::driver::SoundThread::registerUpdateCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback)
{
    mUpdateCallbacks.insert(&mUpdateCallbacks.mNode, &callback->mPlayerCallbackLink);
}
