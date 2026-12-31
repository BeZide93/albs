#include "Cutscene/DemoChangeFogColorCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void DemoChangeFogColorCommand::execute(DemoMgr* demoMgr)
{
    f32 frameNum = flt(mFrameNum);
    f32 color = field<f32>(this, 0x10);
    demoMgr->mFogFade.mIsActive = true;
    (f32&)demoMgr->mFogFade.mFrameNum = frameNum;
    field<f32>(demoMgr, 0x23BC) = color;
    demoMgr->mFogFade.mFrame = 0;
    Fog* fog = sFogMgr->mLastLoaded;
    if (fog) {
        s32 fogColor = field<s32>(fog->mData, 0x2C);
        field<s32>(demoMgr, 0x23B8) = fogColor << 0x18 | (u32)(fogColor << 16) >> 0x18 << 16 | (u32)(fogColor << 8) >> 0x18 << 8 | (u32)fogColor >> 0x18;
    }
}
