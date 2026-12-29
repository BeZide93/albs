#include "Menu/StoryDemo.hpp"

#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWindow.hpp"
#include "Types.hpp"

StoryDemo::StoryDemo()
    : MessageWindow("Mn_StoryDemoB", "T_Text_00", "")
{
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "InText", NULL);
    layout->addTrack(1, "OutText", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mPageWaitFrames = 0;
    mWritesAtOnce = true;
    mPriority = 0x12;
}
