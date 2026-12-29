#include "Sound/StreamSoundHandleDetach.hpp"

#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StreamSound.hpp"
#include "Types.hpp"

void nw::snd::StreamSoundHandle::detachSound()
{
    nw::snd::internal::StreamSound* sound = mSound;
    if (sound) {
        if (sound->mTempSpecialHandle == this) {
            sound->mTempSpecialHandle = NULL;
            if (!mSound) return;
        }
        mSound = NULL;
    }
}

nw::snd::StreamSoundHandle::StreamSoundHandle(nw::snd::SoundHandle* handle)
{
    mSound = NULL;
    if (handle) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) {
            void* runtimeTypeInfo = sound->getRuntimeTypeInfo();
            for (;;) {
                void* p = runtimeTypeInfo;
                if ((s32)p == (s32)&sStreamSoundTypeInfo) break;
                runtimeTypeInfo = (void*)field<s32>(runtimeTypeInfo, 0x0);
                if (!runtimeTypeInfo) return;
            }
            if (sound) {
                mSound = (nw::snd::internal::StreamSound*)sound;
                if (sound->isAttachedTempSpecialHandle()) {
                    nw::snd::internal::StreamSound* sound2 = mSound;
                    sound2->detachTempSpecialHandle();
                }
                mSound->mTempSpecialHandle = this;
            }
        }
    }
}
