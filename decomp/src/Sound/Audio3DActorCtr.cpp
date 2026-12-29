#include "Sound/Audio3DActorCtr.hpp"

#include "Library/Sound/ExternalSoundPlayer.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/Audio3DMgr.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioPlayerSetupArg.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/AudioTaskParts.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/Sound3DActor.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern u8 data_007275E4[];

void nw::snd::SoundActor::initialize(nw::snd::SoundArchivePlayer* player)
{
    if (!mIsActive) {
        s32 i = 0;
        mSoundArchivePlayer = player;
    L16:;
        for (;;) {
            s32 v = 0x7FFFFFFF;
            for (;;) {
                mActorPlayers[i].setPlayableSoundCount(v);
                i++;
                if (i >= 4) break;
                if (i == 0) goto L16;
                v = 1;
            }
            mIsActive = true;
            mIsFinalized = false;
            return;
        }
        mIsActive = true;
        mIsFinalized = false;
    }
}

void nw::snd::Sound3DActor::initialize(nw::snd::SoundArchivePlayer* player, nw::snd::Sound3DManager* manager)
{
    if (!mIs3DActive) {
        nw::snd::SoundActor::initialize(player);
        mIs3DActive = true;
        mManager = manager;
        mIs3DFinalized = false;
        mPlayer = player;
    }
}

void sead::Audio3DActorCtr::setPosition(sead::Vector3f* position)
{
    mActor.setPosition(position);
}

// The way from the last position is the speed that the Doppler effect works with.
void nw::snd::Sound3DActor::setPosition(sead::Vector3f* position)
{
    f32 x;
    f32 y;
    if (!mIsReset) {
        mVelocity.x = position->x - mPosition.x;
        mVelocity.y = position->y - mPosition.y;
        mVelocity.z = position->z - mPosition.z;
    }
    x = position->x;
    y = position->y;
    mPosition.z = position->z;
    mPosition.x = x;
    mPosition.y = y;
    mIsReset = false;
}

void sead::Audio3DActorCtr::resetPosition()
{
    mActor.resetPosition();
}

void nw::snd::Sound3DActor::resetPosition()
{
    mIsReset = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
}

void nw::snd::SoundHandle::clearAmbientInfo()
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (sound) sound->mAmbientInfo.mArgUpdateCallback = NULL;
}

void sead::Audio3DActorCtr::finalize()
{
    mActor.finalize();
}

void nw::snd::internal::ExternalSoundPlayer::setPlayableSoundCount(s32 count)
{
    mPlayableSoundCount = count;
    while ((s32)mSoundList.mCount > mPlayableSoundCount) {
        nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
        s32 lowestPriority = 128;
        s32 lowestSound = 0;
        while (next != &mSoundList.mNode) {
            s32 priority = usat<7>(field<s32>(next, -0xBC) + field<u8>(next, -0x73));
            s32 lastLowestPriority = lowestPriority;
            if (lastLowestPriority > priority) lowestSound = (s32)((u8*)next + -0x10C);
            next = next->mNext;
            if (lastLowestPriority > priority) lowestPriority = priority;
        }
        vcall<void>(lowestSound, 0x10);
    }
}

void sead::Audio3DActorCtr::initialize(GameAudio3DMgr* mgr)
{
    GameAudio3DMgr* gameAudio3DMgr;
    sead::AudioPlayer* player;
    sead::AudioPlayer* audioPlayer;
    sead::RuntimeTypeInfo::Interface* interface;
    bool v;
    nw::snd::Sound3DManager* manager;
    s64 q1;
    gameAudio3DMgr = mgr;
    player = sAudioSystem->mPlayer;
    audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
    interface = (sead::RuntimeTypeInfo::Interface*)sead::Audio3DMgr::getRuntimeTypeInfoStatic();
    if (gameAudio3DMgr) {
        q1 = gameAudio3DMgr->checkDerivedRuntimeTypeInfo(interface);
        v = (s32)q1;
        interface = (sead::RuntimeTypeInfo::Interface*)(s32)(q1 >> 32);
        if (v) goto L35;
    }
    gameAudio3DMgr = NULL;
L35:;
    manager = gameAudio3DMgr->mManager;
    if (audioPlayer) interface = (sead::RuntimeTypeInfo::Interface*)&((nw::snd::SoundArchivePlayer&)*audioPlayer);
    if (!audioPlayer) interface = NULL;
    mActor.initialize((nw::snd::SoundArchivePlayer*)interface, manager);
}
