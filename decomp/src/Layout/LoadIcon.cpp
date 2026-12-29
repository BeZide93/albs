#include "Layout/LoadIcon.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "Types.hpp"

extern s32 data_006F1A20;

void LoadIcon::startIn()
{
    InOutWidget::startIn();
    mLoopAnim.play(1.0f);
}

void LoadIcon::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

LoadIcon::LoadIcon()
    : LayoutWindow(3)
{
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    ((void (*)(s32, s32, s32))data_006F1A20)((s32)this, (s32)&sLoadIconLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "Loop", NULL);
    layout->addTrack(1, "In", NULL);
    layout->addTrack(2, "Out", NULL);
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 0;
    mLoopAnim.mMode = 0;
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mPriority = 0;
}
