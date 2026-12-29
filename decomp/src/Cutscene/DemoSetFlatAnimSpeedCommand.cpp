#include "Cutscene/DemoSetFlatAnimSpeedCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetFlatAnimSpeedCommand::execute(DemoMgr* demoMgr)
{
    s32 paintingIndex = mPaintingIndex;
    f32 speed = mSpeed;
    DemoPainting* painting = demoMgr->mPaintings[safeIndex(paintingIndex, 4)];
    if (!painting) return;
    painting->setBaseAnimSpeed(speed);
}
