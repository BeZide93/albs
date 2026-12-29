#include "Cutscene/DemoStartFadeCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Menu/StringIterator.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoStartFadeCommand::execute(DemoMgr* demoMgr)
{
    s32 fadeInFrames = mFadeInFrames;
    s32 holdFrames = mHoldFrames;
    s32 color = (s32)(mIsBlack ? (void*)&sBlack : (void*)&sWhite);
    s32 fadeOutFrames = mFadeOutFrames;
    f32 green = field<f32>(color, 0x4);
    f32 blue = field<f32>(color, 0x8);
    f32 alpha = field<f32>(color, 0xC);
    demoMgr->mScreenColor.r = field<f32>(color, 0x0);
    demoMgr->mScreenColor.g = green;
    demoMgr->mScreenColor.b = blue;
    demoMgr->mScreenColor.a = alpha;
    demoMgr->mIsScreenFading = true;
    demoMgr->mScreenFade.mFadeInEnd = fadeInFrames;
    demoMgr->mScreenFade.mFadeOutStart = fadeInFrames + holdFrames;
    demoMgr->mScreenFade.mFadeOutEnd = fadeOutFrames + (fadeInFrames + holdFrames);
    demoMgr->mScreenFade.mFrame = 0;
}
