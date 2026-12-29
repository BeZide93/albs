#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/StaffCreditFade.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void StaffCreditFade::startIn()
{
    InOutWidget::startIn();
    ((LayoutAnim*)&mInMode)->setRate(mRate);
}

void LayoutAnim::setRate(f32 rate)
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mRate = rate;
    }
}

void StaffCreditFade::startOut()
{
    InOutWidget::startOut();
    ((LayoutAnim*)&mOutMode)->setRate(mRate);
}

void StaffCreditFade::setRate(f32 rate)
{
    mRate = rate;
}

StaffCreditFade::StaffCreditFade()
    : LayoutWindow(0)
{
    s32 layoutName[3];
    mRate = 0.5f;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Ed_StaffCreditFadeT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "FadeOut", NULL);
    layout->addTrack(1, "FadeIn", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mPriority = 0xC0;
    sAreTextCommandsDynamic = false;
}
