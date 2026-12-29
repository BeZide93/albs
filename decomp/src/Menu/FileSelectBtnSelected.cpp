#include "Menu/FileSelectBtnSelected.hpp"

#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Types.hpp"

void FileSelectBtn::executeSelected()
{

}

void FileSelectBtn::enterKeyOn()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 3;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::executeKeyOnCopy()
{

}

void FileSelectBtn::executeCopyCancel()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Selected);
}

void FileSelectBtn::executeCopyChoice()
{
    u16 flags = mTouchArea->mFlags;
    if ((flags & 8) == 0) {
        if ((flags & 16) == 0) {
            if ((mTouchArea->mFlags & 32) != 0) goto L26;
        } else {
            mStateMachine.change(cState_CopyChoiced);
        }
    } else {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 9;
        mAnim.mMode = 0;
        mAnim.showLastFrame();
        nw::lyt::Pane* pane = mLayout->findPane(sFileSelectFramePaneName);
        sFileSelectLayoutMgr->moveCursor(pane);
        if ((u8)mStateMachine.mState != cState_Wait) {
            if ((mTouchArea->mFlags & 32) != 0) goto L26;
        } else {
            sFileSelectLayoutMgr->showFile(mFile);
            if ((mTouchArea->mFlags & 32) != 0) goto L26;
        }
    }
    return;
L26:;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 9;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void FileSelectBtn::executeCopyDecide()
{

}
