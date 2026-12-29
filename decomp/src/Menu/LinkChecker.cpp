#include "Menu/LinkCheckerParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MapMarker.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void LinkChecker::updateLayout()
{
    s32 flags = mFlags;
    if (flags << 0x1D >= 0 && mIsShown) {
        updatePosition();
        mIsShown = false;
    }
    MapMarker::updateLayout();
}

void LinkChecker::startIn()
{
    InOutWidget::startIn();
    mWaitAnim.play(1.0f);
    bool isMapStateShown = mIsMapStateShown;
    mIsWarping = false;
    mMapStateAnim.mMode = 0;
    if (!isMapStateShown) {
        mMapStateAnim.showFirstFrame();
    } else {
        mMapStateAnim.showLastFrame();
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return;
    s32 itemLevel = sPlayerMgr2->getItemLevel(0x1F);
    mLinkColorAnim.setFrame(itemLevel == 3 ? 1.0f : (itemLevel == 4 ? 2.0f : 0.0f));
}

void LinkChecker::setPlace(sead::Vector3f* position)
{
    f32 x = position->x;
    f32 y = position->y;
    mPlayerPosition.z = position->z;
    mPlayerPosition.x = x;
    mPlayerPosition.y = y;
    mIsShown = true;
    if (!mIsInAnimPlayed) {
        ((LayoutAnim*)&mInMode)->play(1.0f);
        mIsInAnimPlayed = true;
    }
}

void LinkChecker::showMapState()
{
    if (!mIsMapStateShown) {
        mMapStateAnim.mMode = 0;
        mMapStateAnim.play(1.0f);
        mIsMapStateShown = true;
    }
}

void LinkChecker::updatePosition()
{
    s32 direction;
    f32 y;
    nw::lyt::Pane* areaMapPane = mAreaMapPane;
    f32 scale = areaMapPane->mScale.x;
    f32 mapX = 1.90625f * (mPlayerPosition.x * scale) - -areaMapPane->mTranslate.x + -15.0f;
    f32 mapY = 16.0f - (1.90625f * (mPlayerPosition.z * scale) - areaMapPane->mTranslate.y);
    if (mapX <= -107.0f || mapX >= 77.0f || mapY >= 108.0f || mapY <= -76.0f) {
        f32 edgeX = mapX;
        if (edgeX < -83.0f) {
            edgeX = -83.0f;
        } else if (edgeX > 53.0f) {
            edgeX = 53.0f;
        }
        mPosition.x = edgeX;
        f32 edgeY = mapY;
        f32 roundedX = (f32)toInt(edgeX >= 0.0f ? edgeX + 0.5f : edgeX - 0.5f);
        mPosition.x = roundedX;
        if (edgeY < -52.0f) {
            edgeY = -52.0f;
        } else if (edgeY > 84.0f) {
            edgeY = 84.0f;
        }
        mPosition.y = edgeY;
        mIsOutside = true;
        f32 roundedY = (f32)toInt(edgeY >= 0.0f ? edgeY + 0.5f : edgeY - 0.5f);
        mPosition.y = roundedY;
        mVisibleAnim.showLastFrame();
        if (mapX - roundedX != 0.0f) {
            f32 x12 = -(mapX - roundedX);
            if (mapY - roundedY == 0.0f && x12 == 0.0f) {
                direction = 0;
            } else if (!(mapY - roundedY >= 0.0f)) {
                if (!(x12 >= 0.0f)) {
                    if (!(mapY - roundedY <= x12)) {
                        direction = (s32)(s32)0xC0000000 - atanTable((mapY - roundedY) / x12);
                    } else {
                        direction = atanTable(x12 / (mapY - roundedY)) + (s32)(s32)0x80000000;
                    }
                } else {
                    f32 x19 = -(mapY - roundedY);
                    if (!(-(mapY - roundedY) >= x12)) {
                        direction = atanTable(x19 / x12) + 0x40000000;
                    } else {
                        direction = (s32)(s32)0x80000000 - atanTable(x12 / x19);
                    }
                }
            } else if (!(x12 >= 0.0f)) {
                if (!(mapY - roundedY >= -x12)) {
                    direction = atanTable((mapY - roundedY) / -x12) + (s32)(s32)0xC0000000;
                } else {
                    direction = -atanTable(-x12 / (mapY - roundedY));
                }
            } else if (!(mapY - roundedY >= x12)) {
                direction = 0x40000000 - atanTable((mapY - roundedY) / x12);
            } else {
                direction = atanTable(x12 / (mapY - roundedY));
            }
            mAngle = direction;
        } else if (!(mapY - roundedY > 0.0f)) {
            mAngle = (s32)(s32)0x80000000;
        } else {
            mAngle = 0;
        }
        s32 angle = mAngle;
        nw::lyt::Pane* pane = mPane;
        pane->mRotate.x = 0.0f;
        f32 degrees = (f32)(u32)angle * 8.381903e-8f;
        if (angle < 0) degrees -= 360.0f;
        pane->mRotate.y = 0.0f;
        pane->mRotate.z = degrees;
        pane->mFlags = pane->mFlags & 0xEF | 16;
        nw::lyt::Pane* paneS = mPaneS;
        paneS->mRotate.x = 0.0f;
        paneS->mRotate.y = 0.0f;
        paneS->mRotate.z = degrees;
        paneS->mFlags = paneS->mFlags & 0xEF | 16;
    } else {
        mPosition.x = mapX;
        mPosition.y = mapY;
        mIsOutside = false;
        mVisibleAnim.showFirstFrame();
    }
    f32 x43 = mPosition.x;
    y = mPosition.y;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mTranslate.x = (f32)toInt(x43 >= 0.0f ? x43 + 0.5f : x43 - 0.5f);
    rootPane->mTranslate.y = (f32)toInt(y >= 0.0f ? y + 0.5f : y - 0.5f);
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
}

void LinkChecker::setPlaceToPlayer()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        f32 x = playerPosition->x;
        f32 y = playerPosition->y;
        mPlayerPosition.z = playerPosition->z;
        mPlayerPosition.x = x;
        mPlayerPosition.y = y;
        mIsShown = true;
        if (!mIsInAnimPlayed) {
            ((LayoutAnim*)&mInMode)->play(1.0f);
            mIsInAnimPlayed = true;
        }
        if (sPlayerMgr2->isWarpingByMenu()) mIsWarping = true;
    }
}

void LinkChecker::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    if (!mIsInAnimPlayed) return;
    LayoutWidget::draw(drawer, drawInfo);
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)next + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if ((field<s32>(widget, 0x18) & 2) != 0) vcall<void>(widget, 0x10, (s32)drawer, (s32)drawInfo);
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
}

void LinkChecker::hideMapState()
{
    if (mIsMapStateShown) {
        mMapStateAnim.mMode = 2;
        mMapStateAnim.play(1.0f);
        mIsMapStateShown = false;
    }
}

void LinkChecker::update()
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
            s32 stage = sStageMgr2->mLocation.mStage;
            if ((u32)(course - 2) > 3 && (u32)(course - 0x16) > 1 && (u32)(course - 0x18) > 2) {
                if (course == cCourse_FieldLight) {
                    if (stage == 0x21 || stage == 0x25 || stage == 0x26 || stage == 0x28 || stage == 0x29 || stage == 0x2A || stage == 0x2B || stage == 0x2C) goto L41;
                } else if (course == cCourse_FieldDark && stage == 0x26) {
                    goto L41;
                }
                if (!mIsWarping) {
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (sPlayerMgr2) {
                        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                        f32 x = playerPosition->x;
                        f32 y = playerPosition->y;
                        mPlayerPosition.z = playerPosition->z;
                        mPlayerPosition.x = x;
                        mPlayerPosition.y = y;
                        mIsShown = true;
                        if (!mIsInAnimPlayed) {
                            ((LayoutAnim*)&mInMode)->play(1.0f);
                            mIsInAnimPlayed = true;
                        }
                        if (sPlayerMgr2->isWarpingByMenu()) mIsWarping = true;
                    }
                }
            }
        }
    }
L41:;
    mIsShown = true;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        Widget* widget = (Widget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)widget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if (widget->isActive()) widget->update();
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    Widget::update();
}

LinkChecker::LinkChecker()
{
    f32 x;
    mVisibleAnim.mMode = 0;
    mVisibleAnim.mIndex = -1;
    mVisibleAnim.mFrame = 0.0f;
    mVisibleAnim.mLayout = NULL;
    mMapStateAnim.mMode = 0;
    mMapStateAnim.mIndex = -1;
    mMapStateAnim.mFrame = 0.0f;
    mMapStateAnim.mLayout = NULL;
    mLinkColorAnim.mMode = 0;
    mLinkColorAnim.mIndex = -1;
    mLinkColorAnim.mFrame = 0.0f;
    mLinkColorAnim.mLayout = NULL;
    mIsInAnimPlayed = false;
    mPlayerPosition.x = 0.0f;
    mPlayerPosition.y = 0.0f;
    mPlayerPosition.z = 0.0f;
    mAngle = 0;
    mIsOutside = false;
    mPane = NULL;
    mPaneS = NULL;
    mIsMapStateShown = false;
    mIsWarping = false;
    init(sLinkCheckerName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(6);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Visible", NULL);
    layout->addTrack(3, "Wait", NULL);
    layout->addTrack(4, "MapState", NULL);
    layout->addTrack(5, "LinkColor", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mVisibleAnim.mLayout = layout;
    mVisibleAnim.mIndex = 2;
    mVisibleAnim.mMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 3;
    mWaitAnim.mMode = 0;
    mMapStateAnim.mLayout = layout;
    mMapStateAnim.mIndex = 4;
    mMapStateAnim.mMode = 0;
    mLinkColorAnim.mLayout = layout;
    mLinkColorAnim.mIndex = 5;
    mLinkColorAnim.mMode = 5;
    mPane = layout->findPane("P_LinkChecker_00");
    mPaneS = layout->findPane("P_LinkCheckerS_00");
    mPriority = 0x4B;
}
