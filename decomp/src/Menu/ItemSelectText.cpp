#include "Menu/ItemSelectText.hpp"

#include "Layout/LayoutWidget.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemSelectText::startWait()
{
    LayoutWidget::startWait();
    mLoopAnim.play(1.0f);
}

ItemSelectText::ItemSelectText()
{
    s32 layoutName[3];
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ItemSelectTextB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "InOut", NULL);
    layout->addTrack(1, "Loop", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
}
