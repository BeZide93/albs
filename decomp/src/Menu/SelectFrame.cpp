#include "Menu/SelectFrameParts.hpp"

#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SelectFrame.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

extern s32 data_006F1D18;

void SelectFrame::startWait()
{
    LayoutWidget::startWait();
    mWaitAnim.play(1.0f);
}

void FileSelectLayoutMgr::moveCursor(nw::lyt::Pane* pane)
{
    mCursor->setPane(pane);
}

// The frame takes the size and the place of the pane.
void SelectFrame::setPane(nw::lyt::Pane* pane)
{
    sead::Matrix34f matrix;
    f32 x;
    nw::lyt::Pane* cursorPane = mLayout->findPane(sSelectCursorPaneName);
    cursorPane->mSize = pane->mSize;
    cursorPane->mFlags = cursorPane->mFlags & 0xEF | 16;
    nn::math::MTX34Copy(&matrix, &pane->mGlobalMtx);
    f32 m = matrix.m[1][3];
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    rootPane->mTranslate.x = matrix.m[0][3];
    rootPane->mTranslate.y = m;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
}

SelectFrame::SelectFrame()
    : LayoutWindow(0)
{
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    ((void (*)(s32, s32, s32))data_006F1D18)((s32)this, (s32)&sSelectFrameName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Wait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
    mPriority = 0x13;
    mFlags |= 64;
}
