#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDie.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void BgmMgr::lowerForRiddle()
{
    mFlags |= 4;
    (mVolumeFaders.at(3))->set(5, 0.7f);
}

// Waits for the end of the falling sound, then the game over music begins.
void BgmMgr::executePlayerDown()
{
    s32 isSoundOver;
    if (mIsPlayerDownEnding && !sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_PL_DOWN_END"))) {
        isSoundOver = 1;
    } else {
        isSoundOver = 0;
    }
    if (isSoundOver != 0) {
        play(sBgmNameGameOver, 0x1E, false, false);
        ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(0);
        mIsPlayerDownEnding = false;
    }
}
