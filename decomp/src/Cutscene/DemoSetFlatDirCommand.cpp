#include "Cutscene/DemoSetFlatDirCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetFlatDirCommand::execute(DemoMgr* demoMgr)
{
    s32 paintingIndex = mPaintingIndex;
    bool isMirrored = mIsMirrored;
    DemoPainting* painting = demoMgr->mPaintings[safeIndex(paintingIndex, 4)];
    if (painting) painting->mIsMirrored = isMirrored;
}
