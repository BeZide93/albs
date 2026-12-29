#include "Actor/AreaSwitchCheck.hpp"

#include "Collision/ContactDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

bool AreaSwitchCheck::onPlayerTouch()
{
    mIsPlayerInside = true;
    if (!isFlagOn(0)) {
        s16 soundKind = mSoundKind;
        if (soundKind != 0 || mSoundParam != 0) sSoundMgr->runCommand(soundKind, (s16)mSoundParam);
    }
    setFlag(0, true);
    if (!mIsReusable) mIsDead = true;
    return false;
}

void AreaSwitchCheck::calc()
{
    if (isFlagOn(1)) {
        mIsPlayerInside = false;
        checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x100, NULL, NULL);
    }
}

AreaSwitchCheck::~AreaSwitchCheck()
{

}

// this is the first of the 17.
void EventSoundCommands::run(s32 kind, s32 param)
{
    if ((u32)kind >= 0x11) return;
    mCommands[kind].invoke(param);
}

void SoundMgr::runCommand(s32 kind, s32 param)
{
    mEventSoundCommands->run(kind, param);
}
