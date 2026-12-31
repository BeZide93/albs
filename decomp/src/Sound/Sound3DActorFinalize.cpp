#include "Sound/Sound3DActorFinalize.hpp"

#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/Sound3DActor.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::Sound3DActor::finalize()
{
    nw::snd::SoundHandle handle;
    if (!mIs3DFinalized) {
        s32 i = 0;
        s32 v = i;
        do {
            s32 listBase = (s32)((u8*)this + i * 16);
            s32 node = field<s32>(listBase, 0xC);
            while (node != listBase + 0xC) {
                nw::snd::internal::BasicSound* basicSound = (nw::snd::internal::BasicSound*)(node - 0x10C);
                node = field<s32>(node, 0x0);
                handle.mSound = (nw::snd::internal::BasicSound*)v;
                handle.attachSoundAsTempHandle(basicSound);
                handle.clearAmbientInfo();
                handle.detachSound();
            }
            i++;
        } while (i < 4);
        nw::snd::SoundActor::finalize();
        mIs3DFinalized = true;
        mIs3DActive = v;
        mManager = (nw::snd::Sound3DManager*)v;
        mPlayer = (nw::snd::SoundArchivePlayer*)v;
    }
}

nw::snd::Sound3DParam::Sound3DParam()
{
    mControlFlags = 0;
    mActorUserParam = 0;
    mSoundUserParam = 0;
    mDecayRatio = 0.5f;
    mDecayCurve = 1;
    mDopplerFactor = 0;
}
