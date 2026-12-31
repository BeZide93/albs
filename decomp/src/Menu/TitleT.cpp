#include "Menu/TitleT.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TitleT::startIn()
{
    mBlackOutAnim.showLastFrame();
}

TitleT::TitleT()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    mBlackOutAnim.mMode = 0;
    mBlackOutAnim.mIndex = -1;
    mBlackOutAnim.mFrame = 0.0f;
    mBlackOutAnim.mLayout = NULL;
    mCopyrightInAnim.mMode = 0;
    mCopyrightInAnim.mIndex = -1;
    mCopyrightInAnim.mFrame = 0.0f;
    mCopyrightInAnim.mLayout = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Mn_TitleT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BGBlack_00"))->cstr()));
    layout->addTrack(1, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BGBlack_00"))->cstr()));
    layout->addTrack(2, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Copyright_00"))->cstr()));
    layout->addTrack(3, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Copyright_00"))->cstr()));
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 3;
    mBlackOutAnim.mLayout = layout;
    mBlackOutAnim.mIndex = 1;
    mBlackOutAnim.mMode = 0;
    mCopyrightInAnim.mLayout = layout;
    mCopyrightInAnim.mIndex = 2;
    mCopyrightInAnim.mMode = 0;
    mOutLayout = layout;
    mOutAnim = 3;
    mOutMode = 0;
}
