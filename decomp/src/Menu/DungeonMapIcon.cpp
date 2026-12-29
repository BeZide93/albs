#include "Menu/DungeonMapIconParts.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DungeonMapIcon.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DungeonMapIcon::updateWait()
{
    DungeonMapIcon* isUpdated = (DungeonMapIcon*)mIsUpdated;
    if (!isUpdated) {
        isUpdated = (DungeonMapIcon*)(u8)mState;
        if ((u32)(s32)isUpdated == (u32)3) {
            isUpdated = (DungeonMapIcon*)(u8)mNextState;
            if ((u32)(s32)isUpdated == (u32)3) {
                mLoopAnim.stop();
                mPictureAnim.stop();
                mKind = 0xE;
                mIndex = -1;
                isUpdated = this;
                mIsOn = false;
                isUpdated->requestOut();
            }
        }
    }
    mIsUpdated = false;
}

void DungeonMapIcon::startWait()
{
    LayoutWidget::startWait();
    u8 kind = mKind;
    if (kind == 3 || kind == 5) {
        mLoopAnim.showFirstFrame();
        return;
    }
    mLoopAnim.play(1.0f);
}

void DungeonMapIcon::updatePosition()
{
    f32 x = mPosition.x;
    if (mPrevPosition.x != x || mPrevPosition.y != mPosition.y) {
        f32 scale = mScale;
        f32 screenX = mMapCenter.x + x * scale;
        nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
        f32 screenY = mMapCenter.y - mPosition.y * scale;
        rootPane->mTranslate.x = (f32)toInt(screenX >= 0.0f ? screenX + 0.5f : screenX - 0.5f);
        rootPane->mTranslate.y = (f32)toInt(screenY >= 0.0f ? screenY + 0.5f : screenY - 0.5f);
        rootPane->mTranslate.z = 0.0f;
        rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
        mPrevPosition.x = mPosition.x;
        mPrevPosition.y = mPosition.y;
    }
}

void DungeonMapIcon::onHidden()
{
    InOutWidget::onHidden();
    clear();
}

void DungeonMapIcon::clear()
{
    mLoopAnim.stop();
    mPictureAnim.stop();
    mKind = 0xE;
    mIsOn = false;
    mIndex = -1;
    for (s32 i = 0; i < 8; i++) {
        nw::lyt::Pane* pane = mPanes[safeIndex(i, 8)];
        if (pane) {
            u8 flags = pane->mFlags;
            if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
        }
    }
    mFlags |= 4;
    if ((u8)mState != 0 || (u8)mNextState != 0) mNextState = 0;
}

void DungeonMapIcon::update()
{
    s32 flags = mFlags;
    if (flags << 0x1D >= 0) {
        u8 kind = mKind;
        if (kind == 0 || kind == 1 || kind == 2 || kind == 3) {
            updatePosition();
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
        }
        if (mKind != 0xB || !mIsOn) {
            mRotateAnim.stop();
        } else if (!mRotateAnim.isPlaying()) {
            mRotateAnim.play(1.0f);
        }
    }
    Widget::update();
}

DungeonMapIcon::DungeonMapIcon(AnimLayout* parent, const sead::SafeString& mapPane)
{
    f32 x;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mPictureAnim.mMode = 0;
    mPictureAnim.mIndex = -1;
    mPictureAnim.mFrame = 0.0f;
    mPictureAnim.mLayout = NULL;
    mRotateAnim.mMode = 0;
    mRotateAnim.mIndex = -1;
    mRotateAnim.mFrame = 0.0f;
    mRotateAnim.mLayout = NULL;
    mLinkAttentionAnim.mMode = 0;
    mLinkAttentionAnim.mIndex = -1;
    mLinkAttentionAnim.mFrame = 0.0f;
    mLinkAttentionAnim.mLayout = NULL;
    mKind = 0xE;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mMapCenter.x = 0.0f;
    mMapCenter.y = 0.0f;
    mScale = 0.0f;
    mIndex = -1;
    mIsOn = false;
    mPrevPosition.x = 300.0f;
    mPrevPosition.y = 300.0f;
    mIsUpdated = false;
    init(sDungeonIconBLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(9);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Loop", NULL);
    layout->addTrack(3, "Stair", NULL);
    layout->addTrack(4, "Compass", NULL);
    layout->addTrack(5, "Link", NULL);
    layout->addTrack(6, "Rotate", NULL);
    layout->addTrack(7, "InWarpPoint", NULL);
    layout->addTrack(8, "LinkAttention", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 2;
    mLoopAnim.mMode = 0;
    mRotateAnim.mLayout = layout;
    mRotateAnim.mIndex = 6;
    mRotateAnim.mMode = 0;
    mLinkAttentionAnim.mLayout = layout;
    mLinkAttentionAnim.mIndex = 8;
    mLinkAttentionAnim.mMode = 0;
    mPanes[0] = layout->findPane("P_Stair_00");
    mPanes[1] = layout->findPane("P_Compass_00");
    mPanes[2] = layout->findPane("P_Boss_00");
    mPanes[4] = layout->findPane("P_Valve_00");
    mPanes[3] = layout->findPane("P_Link_00");
    mPanes[5] = layout->findPane("P_Propeller_00");
    mPanes[6] = layout->findPane("P_WarpPoint_00");
    mPanes[7] = layout->findPane("P_Entrance_00");
    nw::lyt::Pane* pane = parent->findPane(mapPane);
    if (pane) {
        copy<2>(&mMapCenter, &pane->mTranslate);
        mScale = pane->mSize.x * 0.003125f;
    }
    clear();
}
