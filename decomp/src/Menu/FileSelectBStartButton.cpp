#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

FileSelectBStartButton::FileSelectBStartButton(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mWaitInOutAnim.mMode = 0;
    mWaitInOutAnim.mIndex = -1;
    mWaitInOutAnim.mFrame = 0.0f;
    mWaitInOutAnim.mLayout = NULL;
    mIsKeyDecided = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(8);
    (layout)->addTrack(0, "In", NULL);
    (layout)->addTrack(1, "TouchOn", NULL);
    (layout)->addTrack(2, "KeyOn", NULL);
    (layout)->addTrack(3, "Decide", NULL);
    (layout)->addTrack(4, "Out", NULL);
    (layout)->addTrack(5, "InWait", NULL);
    (layout)->addTrack(6, "Wait", NULL);
    (layout)->addTrack(7, "OutWait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 4;
    mOutMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 6;
    mWaitAnim.mMode = 0;
    mReleaseAnim.mLayout = layout;
    mReleaseAnim.mIndex = 1;
    mReleaseAnim.mMode = 1;
    mTouchAnim.mLayout = layout;
    mTouchAnim.mIndex = 1;
    mTouchAnim.mMode = 3;
    mSelectAnim.mLayout = layout;
    mSelectAnim.mIndex = 2;
    mSelectAnim.mMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 3;
    mDecideAnim.mMode = 0;
    connectTouchArea();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
}
