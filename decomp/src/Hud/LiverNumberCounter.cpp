#include "Hud/LiverNumberCounterParts.hpp"

#include "Hud/CounterDisplayStates.hpp"
#include "Hud/LiverNumberCounter.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Types.hpp"

void LiverNumberCounter::playEndSE(s32 soundId)
{
    playEndSEAtPane(soundId, mPane);
}

void LiverNumberCounter::playEndSEAtPane(s32 soundId, nw::lyt::Pane* pane)
{
    if (soundId != -1) {
        if (!pane) {
            playEndSE(soundId);
            return;
        }
        SoundHandle handle;
        sSoundMgr->playSEAtPane(soundId, pane, &handle);
        handle.addPan(0.4f);
    }
}

s32 LiverNumberCounter::isHeld()
{
    s32 isHeldFlag = sMenuMgr->mCounterDisplay->mFlags & 32;
    if (isHeldFlag != 0) isHeldFlag = 1;
    return isHeldFlag;
}

bool SoundMgr::playSEAtPane(s32 soundId, nw::lyt::Pane* pane, SoundHandle* handle)
{
    nw::snd::Sound3DInfo info;
    s32 isPlaying;
    s32 result;
    SoundHandle* usedHandle = handle;
    s32 isPanned = 1;
    if (soundId == -1) {
        result = 0;
    } else {
        if (mPlayer->mDataMgr->getArchive()->readSound3DInfo(soundId, &info) && (info.mFlags & 4) == 0) isPanned = 0;
        {
            SoundHandle ownHandle;
            SEPlayer* sEPlayer = mSEPlayer;
            if (!usedHandle) usedHandle = &ownHandle;
            SndObj* sndObj = sEPlayer->play(soundId);
            if (!sndObj) {
                isPlaying = 0;
            } else {
                SoundHandle* soundHandle8 = usedHandle;
                if (soundHandle8) soundHandle8->set(sndObj);
                isPlaying = 1;
            }
            if ((isPlaying & isPanned) != 0) usedHandle->setPan(0, getPanePan(pane));
        }
        result = isPlaying;
    }
    return result;
}
