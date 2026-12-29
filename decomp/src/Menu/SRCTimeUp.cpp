#include "Menu/SRCTimeUp.hpp"
#include "Menu/TimeUp.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SRCTimeUp::updateWait()
{

}

void SRCTimeUp::show(s16 index)
{
    TimeUp::show(index);
    if (index == 5) {
        sSoundMgr->playSE(sead::SafeString("SE_S_TIME_UP"), NULL);
        return;
    }
    sSoundMgr->playSE(sead::SafeString("SE_S_COUNT"), NULL);
}

SRCTimeUp::SRCTimeUp()
{

}

s32 SRCTimeUp::getAnimMode(s32 index)
{
    return 0;
}

s32 SRCTimeUp::getFramesLeft()
{
    return 0;
}
