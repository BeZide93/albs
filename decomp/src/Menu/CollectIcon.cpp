#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/CollectIcon.hpp"
#include "System/Heap.hpp"
#include "System/StaticArrays20.hpp"
#include "Types.hpp"

void CollectIcon::updateWait()
{
    u16 flags;
    mIsTouched = false;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L15;
    } else if (touchArea->mTouchFrames != 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L15;
    } else {
        mDecideAnim.stop();
        mReleaseAnim.stop();
        mTouchAnim.showLastFrame();
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L15;
    }
    if ((flags & 32) == 0) return;
    mDecideAnim.stop();
    mReleaseAnim.stop();
    mTouchAnim.showFirstFrame();
    return;
L15:;
    mTouchAnim.stop();
    mReleaseAnim.stop();
    mDecideAnim.play(1.0f);
    mIsTouched = true;
    mIsSelected = true;
}

void CollectIcon::startWait()
{
    LayoutWidget::startWait();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    mTouchArea->reset();
    mIsSelected = false;
}

void CollectIcon::onHidden()
{
    LayoutWidget::onHidden();
    mLayout = NULL;
}

CollectIcon::CollectIcon(AnimLayout* parent, s32 item)
{
    AnimLayout* layout;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mReleaseAnim.mMode = 0;
    mReleaseAnim.mIndex = -1;
    mReleaseAnim.mFrame = 0.0f;
    mReleaseAnim.mLayout = NULL;
    mIconAnim.mMode = 0;
    mIconAnim.mIndex = -1;
    mIconAnim.mFrame = 0.0f;
    mItem = -1;
    mIconAnim.mLayout = NULL;
    mIsTouched = false;
    mIsSelected = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, sMainSystemCollectBPartsNames[item]);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(4);
    (layout)->addTrack(0, "TouchOnOff", NULL);
    (layout)->addTrack(1, "TouchDecide", NULL);
    (layout)->addTrack(2, "OnOff", NULL);
    (layout)->addTrack(3, "Icon", NULL);
    mTouchAnim.mLayout = layout;
    mTouchAnim.mIndex = 0;
    mTouchAnim.mMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 1;
    mDecideAnim.mMode = 0;
    mReleaseAnim.mLayout = layout;
    mReleaseAnim.mIndex = 2;
    mReleaseAnim.mMode = 0;
    mIconAnim.mLayout = layout;
    mIconAnim.mIndex = 3;
    mIconAnim.mMode = 5;
    mItem = item;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~64;
    mTouchArea->reset();
    TouchArea* touchArea3 = mTouchArea;
    touchArea3->mFlags &= ~2;
}
