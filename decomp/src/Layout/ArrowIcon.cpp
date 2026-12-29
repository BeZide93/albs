#include "Layout/ArrowIcon.hpp"

#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AnimLayout::stop(s32 index)
{
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)mTrackNum <= (u32)index ? mTracks : &mTracks[index];
        nw::lyt::AnimTransformBasic* transform = animLayoutTrack->mTransform;
        transform->setEnabled(false);
        animLayoutTrack->mIsPlaying = false;
    }
}

void ArrowIcon::startIn()
{
    InOutWidget::startIn();
    mLoopAnim.showFirstFrame();
}

void LayoutAnim::showFirstFrame()
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            layout->play(index, 0.0f, 0.0f);
            AnimLayout* layout2 = mLayout;
            s16 index2 = mIndex;
            AnimLayoutTrack* tracks = layout2->mTracks;
            if ((u32)layout2->mTrackNum > (u32)index2) tracks = &tracks[index2];
            tracks->mFrame = 0.0f;
            layout = (AnimLayout*)tracks->mTransform;
            field<f32>(layout, 0x10) = 0.0f;
        }
    }
}

void func_00231444(LayoutAnim* a0)
{
    a0->stop();
}

void LayoutAnim::stop()
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) layout->stop(index);
    }
}

void ArrowIcon::updateWait()
{
    if (mTouchArea->canBeTouched() && (mTouchArea->mFlags & 4) != 0) {
        mLoopAnim.stop();
        requestOut();
        playSE(sead::SafeString("SE_S_TALK_NEXT"), NULL);
    }
}

void ArrowIcon::startWait()
{
    LayoutWidget::startWait();
    TouchArea* touchArea = mTouchArea;
    s32 v2 = touchArea->mFlags | 64;
    touchArea->mFlags = v2;
    mTouchArea->mFlags = v2 | 2;
    mLoopAnim.play(1.0f);
}

void Widget::setTouchButtons(s32 buttons)
{
    mTouchArea->mButtons = buttons;
}

void ArrowIcon::onHidden()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
}

ArrowIcon::ArrowIcon(AnimLayout* parent, const sead::SafeString& partName)
{
    AnimLayout* p2;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    p2 = new AnimLayout();
    (p2)->createPart(parent, partName);
    mLayout = p2;
    mFlags |= 16;
    (p2)->createTracks(3);
    (p2)->addTrack(0, "In", NULL);
    (p2)->addTrack(1, "Out", NULL);
    (p2)->addTrack(2, "Loop", NULL);
    mInLayout = p2;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = p2;
    mOutAnim = 1;
    mOutMode = 0;
    mLoopAnim.mLayout = p2;
    mLoopAnim.mIndex = 2;
    mLoopAnim.mMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    TouchArea* p3 = new TouchArea();
    mTouchArea = p3;
    (p3)->connect(this, p2);
}
