#include "Menu/SRCJudgeParts.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCJudge.hpp"
#include "System/StaticArrays7.hpp"
#include "Types.hpp"

extern s32 data_006F10B8;

SRCJudge::SRCJudge()
    : LayoutWindow(3)
{
    ((void (*)(s32, s32, s32))data_006F10B8)((s32)this, (s32)&sSRCJudgeLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    for (s32 i = 0; i < 3; i++) {
        layout->addTrack(i, sSRCJudgeTAnimNames[i], NULL);
    }
}
