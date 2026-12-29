#include "Menu/TitleB.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

TitleB::TitleB()
    : LayoutWindow(0)
{
    s32 layoutName[3];
    mShowAnim.mMode = 0;
    mShowAnim.mIndex = -1;
    mShowAnim.mFrame = 0.0f;
    mShowAnim.mLayout = NULL;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Mn_TitleB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Wait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 1;
    mShowAnim.mLayout = layout;
    mShowAnim.mIndex = 0;
    mShowAnim.mMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
}
