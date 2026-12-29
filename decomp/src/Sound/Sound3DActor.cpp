#include "Library/Sound/Sound3DActor_58.hpp"
#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/Sound3DActor.hpp"
#include "Sound/Sound3DActorFinalize.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StartInfo.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 data_006A8A5C;
extern s32 data_006A8A60;
extern nw::snd::Sound3DParam* data_006A8A64;
extern s32 data_006A8A68;

nw::snd::Sound3DActor::Sound3DActor()
{
    f32 x;
    mManager = NULL;
    mPlayer = NULL;
    mUserParam = 0;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsReset = true;
    mIs3DActive = false;
    mIs3DFinalized = true;
}

s32 nw::snd::Sound3DActor::setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, s32 setupArg)
{
    s32 param[20];
    s32 result;
    if (!mIs3DActive) {
        result = 16;
    } else {
        new (param) nw::snd::Sound3DParam();
        copy<3>(param, &mPosition);
        copy<3>((void*)((s32)param + 0xC), &mVelocity);
        field<s32>(param, 0x1C) = mUserParam;
        nw::snd::SoundArchivePlayer* player = mPlayer;
        if (player) {
            nw::snd::SoundArchive* soundArchive = player->mSoundArchive;
            bool v3 = soundArchive->readSound3DInfo(soundId, (nw::snd::Sound3DInfo*)((s32)param + 0x2C));
            if (v3) {
                field<s32>(param, 0x18) = field<s32>(param, 0x2C);
                field<s32>(param, 0x24) = field<s32>(param, 0x30);
                field<u8>(param, 0x29) = field<u8>(param, 0x35);
                u8 v5 = field<u8>(param, 0x34);
                if (v5 != 1 && v5 == 2) {
                    field<u8>(param, 0x28) = 2;
                } else {
                    field<u8>(param, 0x28) = 1;
                }
            }
            field<s32>(param, 0x20) = soundArchive->getSoundUserParam(soundId);
        }
        s32 v6 = data_006A8A5C;
        s32 v7 = data_006A8A60;
        nw::snd::Sound3DParam* sound3DParam = data_006A8A64;
        field<s32>(param, 0x48) = data_006A8A68;
        field<s32>(param, 0x3C) = v6;
        field<s32>(param, 0x40) = v7;
        field<s32>(param, 0x44) = (s32)sound3DParam;
        field<s32>(param, 0x38) = (s32)mManager;
        field<s32>(param, 0x3C) = (s32)&((nw::snd::Sound3DActor_58&)*this);
        nw::snd::Sound3DManager* manager = mManager;
        field<s32>(param, 0x40) = (s32)(manager ? &manager->unk4 : NULL);
        field<s32>(param, 0x44) = (s32)param;
        s32 v9 = nw::snd::SoundActor::setupSoundWithAmbient(handle, soundId, startInfo, (nw::snd::internal::AmbientInfo*)((s32)param + 0x38), setupArg);
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) sound->setPanCurve(3);
        result = (u8)v9;
    }
    return result;
}
