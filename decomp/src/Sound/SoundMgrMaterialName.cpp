#include "Sound/SoundMgrMaterialName.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerState.hpp"
#include "Collision/Material.hpp"
#include "Collision/MaterialTable.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Appends the name of the ground's material if there is a sound of that name.
bool SoundMgr::addMaterialToName(const sead::SafeString& name)
{
    s32 playerActor = (s32)mPlayerActor;
    if (playerActor != 0) {
        const char* materialName_ = getMaterialName((Material)*sPlayerMgr->getGroundMaterial());
        if (materialName_) {
            sead::FixedSafeString<64> fullName;
            fullName.format("%s_%s", name.cstr(), materialName_);
            const char* fullText = fullName.cstr();
            if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(fullText) != -1) {
                ((sead::BufferedSafeString*)&name)->append("_", -1);
                ((sead::BufferedSafeString*)&name)->append(materialName_, -1);
                playerActor = 1;
                return playerActor;
            }
        }
        return false;
    }
    return playerActor;
}

s32 SoundMgr::playWallFootstep(f32 volume)
{
    s32 soundName[23];
    ActorBase* playerActor = mPlayerActor;
    if (playerActor) {
        if (!sPlayerMgr->isPlayerState(0x61) && !sPlayerMgr->isPlayerState(0x62)) {
            new (soundName) sead::FixedSafeString<64>();
            ((sead::BufferedSafeString*)soundName)->format("%s_InWall", data_00711F70);
            if ((field<u16>(field<s32>(mPlayerActor, 0x5F4), 0x3BAC) & 0x7E0) == 0x2E0) ((sead::BufferedSafeString*)soundName)->append("_Stone2", -1);
            const char* soundText = ((sead::SafeString*)soundName)->cstr();
            s32 firstId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(soundText);
            u32 variant = sPadMgr->mRandom.getU32(3);
            while ((s32)(firstId + variant) == mLastWallStepSound) {
                variant = sPadMgr->mRandom.getU32(3);
            }
            mLastWallStepSound = firstId + variant;
            ((sead::BufferedSafeString*)soundName)->format(mPlayer->mDataMgr->getArchive()->getItemLabel(firstId + variant));
            return playStepSound(*(sead::SafeString*)soundName, NULL, 0, volume);
        }
        playerActor = NULL;
    }
    return (s32)playerActor;
}
