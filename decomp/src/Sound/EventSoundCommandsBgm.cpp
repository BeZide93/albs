#include "Sound/EventSoundCommandsBgm.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmEvent.hpp"
#include "Sound/EventBgm.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_007120EC[];

void EventSoundCommands::runBgmEvent(s32 event)
{
    sSoundMgr->runBgmEvent((BgmEvent)event);
}

void EventSoundCommands::prepareBgm(s32 index)
{
    if ((u32)index >= 0xD) return;
    sead::FixedSafeString<64> name;
    if (index == 0) {
        if (!sSoundMgr->getLocationBgmName(&name)) return;
    } else {
        name.format(sEventBgms[index].mName);
    }
    sSoundMgr->prepareBgm(name);
}

void EventSoundCommands::interruptBgm(s32 index)
{
    if (index != 0) return;
    sSoundMgr->interruptBgm(sInterruptingBgm);
}

void EventSoundCommands::prepareInterruptingBgm(s32 index)
{
    if (index != 0) return;
    sSoundMgr->prepareBgm_004EA120(sInterruptingBgm);
}

void EventSoundCommands::setTalkEndSound(s32 isPlayed)
{
    EventSoundCommands* self = this;
    s32 v;
    if (isPlayed >= 0) self = (EventSoundCommands*)&sSoundMgr;
    if (isPlayed == 0) {
        v = 0;
        if (isPlayed < 0) return;
    } else {
        if (isPlayed <= 0) return;
        v = 1;
    }
    field<u16>(field<s32>(self, 0x0), 0x76) = v;
}

void EventSoundCommands::stopStageBgm(s32 param)
{
    sSoundMgr->stopStageBgm();
}

void EventSoundCommands::addBgmFlag100(s32 index)
{
    if ((u32)index >= 0xD) return;
    sead::FixedSafeString<64> name;
    if (index == 0) {
        if (!sSoundMgr->getLocationBgmName(&name)) return;
    } else {
        name.format(sEventBgms[index].mName);
    }
    sSoundMgr->addBgmFlag100(name);
}

void EventSoundCommands::setTalkStartSound(s32 isPlayed)
{
    EventSoundCommands* self = this;
    s32 v;
    if (isPlayed >= 0) self = (EventSoundCommands*)&sSoundMgr;
    if (isPlayed == 0) {
        v = 0;
        if (isPlayed < 0) return;
    } else {
        if (isPlayed <= 0) return;
        v = 1;
    }
    field<u16>(field<s32>(self, 0x0), 0x74) = v;
}

void EventSoundCommands::playLocationBgm(s32 fadeFrames)
{
    if (fadeFrames < 0) fadeFrames = 0;
    sSoundMgr->playLocationBgm(fadeFrames, true);
}

void EventSoundCommands::keepBgmVolumeInTalk(s32 param)
{
    sSoundMgr->keepBgmVolumeInTalk();
}

void EventSoundCommands::enableSwordPutInSound(s32 param)
{
    sSoundMgr->mPlaysSwordPutInSound = true;
}

void EventSoundCommands::disableSwordPutInSound(s32 param)
{
    sSoundMgr->mPlaysSwordPutInSound = false;
}

void EventSoundCommands::playBgmAfterEvent(s32 index)
{
    if ((u32)index >= 0xD) return;
    s32 offset = index * 3;
    sead::FixedSafeString<64> name;
    if (index == 0) {
        if (!sSoundMgr->getLocationBgmName(&name)) return;
    } else {
        name.format((const char*)((s32*)&sEventBgms)[offset]);
    }
    sSoundMgr->playBgmAfterEvent(&name, data_007120EC[offset]);
}

void EventSoundCommands::stopSE(s32 index)
{
    if ((u32)index >= 0x47) return;
    sSoundMgr->mSEPlayer->stop(sead::SafeString(sEventSENames[index]), 0);
}
