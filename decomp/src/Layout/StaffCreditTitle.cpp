#include "Layout/StaffCreditTitle.hpp"

#include "Layout/LayoutWidget.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void StaffCreditTitle::updateWait()
{
    if (mInOutAnim.isPlaying()) return;
    requestOut();
}

void StaffCreditTitle::startIn()
{
    LayoutWidget::startIn();
    mInOutAnim.play(1.0f);
}

StaffCreditTitle::StaffCreditTitle()
{
    s32 layoutName[2];
    mInOutAnim.mMode = 0;
    mInOutAnim.mIndex = -1;
    mInOutAnim.mFrame = 0.0f;
    mInOutAnim.mLayout = NULL;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Ed_StaffCreditMessageT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInOutAnim.mLayout = layout;
    mInOutAnim.mIndex = 0;
    mInOutAnim.mMode = 0;
    sAreTextCommandsDynamic = false;
}
