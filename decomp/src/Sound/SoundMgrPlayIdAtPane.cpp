#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Types.hpp"

bool SoundMgr::playSEAtWidget(s32 soundId, LayoutWidget* widget, SoundHandle* handle)
{
    nw::snd::Sound3DInfo sound3DInfo;
    s32 isStarted;
    s32 result;
    SoundHandle* usedHandle = handle;
    s32 isPanned = 1;
    if (soundId == -1) {
        result = 0;
    } else {
        if (mPlayer->mDataMgr->getArchive()->readSound3DInfo(soundId, &sound3DInfo) && (sound3DInfo.mFlags & 4) == 0) isPanned = 0;
        {
            SoundHandle ownHandle;
            SEPlayer* sEPlayer = mSEPlayer;
            if (!usedHandle) usedHandle = &ownHandle;
            SndObj* sndObj = sEPlayer->play(soundId);
            if (!sndObj) {
                isStarted = 0;
            } else {
                SoundHandle* soundHandle8 = usedHandle;
                if (soundHandle8) soundHandle8->set(sndObj);
                isStarted = 1;
            }
            if ((isStarted & isPanned) != 0 && widget) {
                AnimLayout* layout = widget->mLayout;
                if (layout) {
                    nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
                    if (rootPane) usedHandle->setPan(0, getPanePan(rootPane));
                }
            }
        }
        result = isStarted;
    }
    return result;
}
