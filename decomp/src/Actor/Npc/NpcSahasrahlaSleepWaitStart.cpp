#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void NpcSahasrahla::enterSleepWait()
{
    playAnim(4, 0);
    startWait(false);
}

// Stops and sets the times until the next walk and the next idle animation.
void NpcSahasrahla::startWait(bool playsAnim)
{
    s32 waitFrames;
    mSpeed = 0.0f;
    if (playsAnim) playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitFrames = 0;
    } else {
        waitFrames = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitFrames;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
}
