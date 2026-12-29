#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/EventBgm.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/EventSoundCommandsBgm.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EventSoundCommands::playSE(s32 index)
{
    if ((u32)index >= 0x47) return;
    sSoundMgr->mSEPlayer->play(sead::SafeString(sEventSENames[index]));
}

void EventSoundCommands::stopBgm(s32 fadeFrames)
{
    if (fadeFrames < 0) return;
    sSoundMgr->stopBgm(fadeFrames);
}

// 0 is the music of the place where the player is.
void EventSoundCommands::playBgm(s32 index)
{
    if ((u32)index >= 0xD) return;
    sead::FixedSafeString<64> name;
    if (index == 0) {
        if (!sSoundMgr->getLocationBgmName(&name)) return;
    } else {
        name.format(sEventBgms[index].mName);
    }
    if (!sSoundMgr->isBgmPlaying(name)) {
        EventBgm* eventBgm = &sEventBgms[index];
        if (sSoundMgr->isBgmPlayingOrStarting()) {
            s32 stopFrames = eventBgm->mStopFrames;
            if (stopFrames >= 0) sSoundMgr->stopBgm(stopFrames);
        }
        sSoundMgr->playBgm(name, eventBgm->mStartDelay);
    }
}
