#include "Menu/ItemSelectFrame.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemSelectFrame::startWait()
{
    LayoutWidget::startWait();
    mLoopAnim.play(1.0f);
}

ItemSelectFrame::ItemSelectFrame()
{
    s32 layoutName[2];
    mBalloonAnim.mMode = 0;
    mBalloonAnim.mIndex = -1;
    mBalloonAnim.mFrame = 0.0f;
    mBalloonAnim.mLayout = NULL;
    mPatternAnim.mMode = 0;
    mPatternAnim.mIndex = -1;
    mPatternAnim.mFrame = 0.0f;
    mPatternAnim.mLayout = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mLoopButtonYAnim.mMode = 0;
    mLoopButtonYAnim.mIndex = -1;
    mLoopButtonYAnim.mFrame = 0.0f;
    mLoopButtonYAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mAttentionPane = NULL;
    mPattern = 3;
    mShowsAttention = false;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ItemSelectFrame");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xA);
    layout->addTrack(0, "OnOff", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_00"))->cstr()));
    layout->addTrack(1, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Wait_00"))->cstr()));
    layout->addTrack(2, "LoopYBtn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Btn_00"))->cstr()));
    layout->addTrack(3, "OnOffBaloon", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Baloon_00"))->cstr()));
    layout->addTrack(4, "Pattern", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Pattern_00"))->cstr()));
    layout->addTrack(5, "DecideX", NULL);
    layout->addTrack(6, "DecideY", NULL);
    layout->addTrack(7, "Decide2X", NULL);
    layout->addTrack(8, "Decide2Y", NULL);
    layout->addTrack(9, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_00"))->cstr()));
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 9;
    mOutMode = 0;
    mPatternAnim.mLayout = layout;
    mPatternAnim.mIndex = 4;
    mPatternAnim.mMode = 0;
    mBalloonAnim.mLayout = layout;
    mBalloonAnim.mIndex = 3;
    mBalloonAnim.mMode = 2;
    mBalloonAnim.showLastFrame();
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    mLoopButtonYAnim.mLayout = layout;
    mLoopButtonYAnim.mIndex = 2;
    mLoopButtonYAnim.mMode = 0;
    mAttentionPane = layout->findPane("P_Attention_00");
    mPriority = 0x17;
}
