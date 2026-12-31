#include "Layout/PlayRecordWindow.hpp"

#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageText.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Types.hpp"

void MessageText::setLineNum(u16 lineNum)
{
    mWriter->mLineNum = lineNum;
}

PlayRecordWindow::PlayRecordWindow()
    : MessageWindow("Ed_InfoWindowT", "T_Message_00", "L_Arrow_00")
{
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mText.setLineNum(5);
    mPageWaitFrames = 0x1E;
    mWritesAtOnce = true;
    mClosesAtEnd = true;
}
