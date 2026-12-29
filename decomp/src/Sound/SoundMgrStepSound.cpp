#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A sound of the player's or the Shadow Link's steps, each a little different in volume and pitch.
s32 SoundMgr::playStepSound(const sead::SafeString& name, SoundHandle* outHandle, s32 isShadowLink, f32 volume)
{
    s32 isPlayed;
    SoundHandle* soundHandle = outHandle;
    SoundHandle ownHandle;
    if (!soundHandle) soundHandle = &ownHandle;
    if (isShadowLink == 0) {
        ActorBase* playerActor = mPlayerActor;
        SoundHandle* soundHandle8 = soundHandle;
        if (playerActor) {
            isPlayed = ((Actor*)playerActor)->playSE(name, soundHandle8);
            goto L29;
        }
    } else {
        SoundHandle* soundHandle9 = soundHandle;
        if (mShadowLink) {
            {
                SoundHandle shadowHandle;
                if (!soundHandle9) soundHandle9 = &shadowHandle;
                soundHandle9->setPlayerId(0x4000008);
                isPlayed = mShadowLink->playSE(name, soundHandle9);
            }
            goto L29;
        }
    }
    isPlayed = 0;
    goto L4F;
L29:;
    if (isPlayed != 0) {
        f32 strength = volume * 0.5f;
        soundHandle->setVolume(0, (1.0f - sPadMgr->mRandom.getF32() * 0.2f) * (strength > 1.0f ? 1.0f : strength));
        soundHandle->setPitch_0025B824(sPadMgr->mRandom.getF32() * 0.1f + 0.9f + strength * 0.1f);
    }
L4F:;
    return isPlayed;
}

void SoundMgr::playPlayerSEAt(const sead::SafeString& name, sead::Vector3f* position)
{
    ActorBase* playerActor = mPlayerActor;
    if (!playerActor) return;
    ((Actor*)playerActor)->playSEAt(name, position, NULL);
}
