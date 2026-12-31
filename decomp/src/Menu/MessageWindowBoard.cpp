#include "Menu/MessageWindowBoard.hpp"

#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWindow.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sBoardLayoutName;
extern const char* sStoneLayoutName;
extern const char* sRBoardLayoutName;
extern const char* sBoardTextPaneName;
extern const char* sStoneTextPaneName;

void MessageWindowBoard::startIn()
{
    MessageWindow::startIn();
    sSoundMgr->playSE(sead::SafeString("SE_S_BOARD_START"), NULL);
    sSoundMgr->startTalk(false, 0);
}

void MessageWindowBoard::startOut()
{
    MessageWindow::startOut();
    sSoundMgr->endTalk_004EC8E8();
    sSoundMgr->playSE(sead::SafeString("SE_S_BOARD_END"), NULL);
}

MessageWindowBoard::MessageWindowBoard(s32 kind)
    : MessageWindow(kind == 0 ? sBoardLayoutName : kind == 1 ? sStoneLayoutName : sRBoardLayoutName, kind == 1 ? sStoneTextPaneName : sBoardTextPaneName, "L_Arrow_00")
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
    mPageWaitFrames = 0;
    mWritesAtOnce = true;
}
