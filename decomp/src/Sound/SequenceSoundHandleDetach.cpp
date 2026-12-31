#include "Sound/SequenceSoundHandleDetach.hpp"

#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/SequenceSound.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::SequenceSoundHandle::detachSound()
{
    nw::snd::internal::SequenceSound* sound = mSound;
    if (sound) {
        if (sound->mTempSpecialHandle == this) {
            sound->mTempSpecialHandle = NULL;
            if (!mSound) return;
        }
        mSound = NULL;
    }
}

nw::snd::SequenceSoundHandle::SequenceSoundHandle(nw::snd::SoundHandle* handle)
{
    mSound = NULL;
    if (handle) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) {
            void* runtimeTypeInfo = sound->getRuntimeTypeInfo();
            for (;;) {
                void* p = runtimeTypeInfo;
                if ((s32)p == (s32)&sSequenceSoundTypeInfo) break;
                runtimeTypeInfo = (void*)field<s32>(runtimeTypeInfo, 0x0);
                if (!runtimeTypeInfo) return;
            }
            if (sound) {
                mSound = (nw::snd::internal::SequenceSound*)sound;
                if (sound->isAttachedTempSpecialHandle()) {
                    nw::snd::internal::SequenceSound* sound2 = mSound;
                    sound2->detachTempSpecialHandle();
                }
                mSound->mTempSpecialHandle = this;
            }
        }
    }
}
