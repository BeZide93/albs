#include "Save/SaveFilePlayer.hpp"

#include "Menu/SRCSignBoardParts.hpp"
#include "Message/DefaultPlayerName.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void SaveFilePlayer::setHardMode()
{
    if (sSaveMgr->mSaveData.mIsHardModeUnlocked) mIsHardMode = true;
}

void SaveFilePlayer::setName(const char16* name, s32 length)
{
    s32 copiedLength = (u32)length > 0xA ? 0xA : length;
    const char16* p = name;
    s32 v2 = 0;
    if ((u32)(s32)p != (u32)v2) {
        p = (const char16*)copiedLength;
        v2 = 0;
    }
    if ((u32)(s32)p != (u32)v2) {
        memcpy(this, (void*)name, copiedLength << 1);
        mName[copiedLength] = 0;
    }
}

void SaveFilePlayer::fillEmptyName()
{
    s32 nameString[3];
    field<s32>(((sead::SafeString*)nameString), 0x0) = (s32)data_006F599C;
    ((sead::SafeString*)nameString)->mStringTop = (const char*)this;
    if (mName[0] == 0) {
        ((sead::SafeString*)nameString)->mStringTop = (const char*)getDefaultPlayerName();
        const char* defaultName = ((sead::SafeString*)nameString)->cstr();
        s32 length = ((sead::WSafeString*)((sead::SafeString*)nameString))->calcLength();
        s32 copiedLength = (u16)length;
        if ((u32)copiedLength > 0xA) copiedLength = 0xA;
        if (defaultName && copiedLength != 0) {
            memcpy(this, (void*)defaultName, copiedLength << 1);
            mName[copiedLength] = 0;
        }
    }
}

void GameAudioPlayer::setPlayerVolume(s32 playerId, s32 frames, f32 volume)
{
    if ((u32)playerId < 0x4000000 || (s32)nw::snd::SoundArchivePlayer::mSoundPlayerCount + 0x4000000 <= (u32)playerId) return;
    ((u32)mVolumes.mPtrNum > (u32)(playerId + (s32)(s32)0xFC000000) ? (Fader*)mVolumes.mPtrs[playerId - 67108864] : NULL)->set(frames, volume);
}
