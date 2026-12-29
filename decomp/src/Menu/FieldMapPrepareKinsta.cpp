#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Viewport.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MapArrowButton.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void FieldMap::resetPinBaseHidden()
{
    updatePinStock();
    TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
    s32 hasPane = 0;
    if (hasPane != 0) hasPane = 1;
    pinBaseTouchArea->mPane = NULL;
    u16 flags = pinBaseTouchArea->mFlags;
    pinBaseTouchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    mPinBaseTouchArea->reset();
    mPinStockAnim.mMode = 0;
    mPinStockAnim.showLastFrame();
    mPinValidAnim.mMode = 0;
    mPinValidAnim.showLastFrame();
    mBaseValidAnim.mMode = 0;
    mBaseValidAnim.showLastFrame();
}

void FieldMap::enterPrepareKinsta()
{
    f32 x;
    if ((u8)mStateMachine.mPrevState == cState_Area) {
        mZoomAnim.mMode = 2;
        mZoomAnim.play(1.0f);
        mAreaScroll = mScroll;
        mStartScroll.x = mScroll.x;
        mStartScroll.y = mScroll.y;
        mTargetScroll.x = 0.0f;
        mTargetScroll.y = 0.0f;
        mScrollFramesLeft = 24.0f;
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
    }
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    s32 i = 0;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    do {
        MapArrowButton* arrow = mArrows[safeIndex(i, 4)];
        if ((u8)arrow->mState == 3 && (u8)arrow->mNextState == 3) mArrows[safeIndex(i, 4)]->requestOut();
        i++;
    } while (i < 4);
    sMenuMgr->closeDestinationIcons();
    sMenuMgr->closeRaceGoalIcon();
    sMenuMgr->hidePins();
    for (s32 j = 0; j < 0x14; j++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        void* pin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
        if (field<u8>(pin, 0x6C) != 0) {
            void* shownPin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
            s8 pinState = field<s8>(shownPin, 0xD);
            if (pinState == 1 || (pinState == 3 && field<u8>(shownPin, 0xE) == 3)) ((u32)ptrNum > (u32)j ? (LayoutWidget*)mStuckPins.mPtrs[j] : NULL)->requestOut();
        }
    }
    updatePinStock();
    mScopeButton->setTouchable(false);
    mScopeInAnim.stop();
    mScopeOutAnim.play(1.0f);
    mKinStaButton->setTouchable(false, false);
    MapSwitchButton* mapSwitch = mMapSwitch;
    s8 state = mapSwitch->mState;
    if (state == 1 || (state == 3 && (u8)mapSwitch->mNextState == 3)) {
        mapSwitch->requestOut();
        mMapSwitch->setTouchable(false);
    }
    if ((u8)mPinStockNum != 0) hidePinBase();
    MapKinStaButton* kinStaButton = mKinStaButton;
    if (kinStaButton->mIsOn) return;
    kinStaButton->turnOn(true);
    kinStaButton->mOnAnim.play(1.0f);
}

void FieldMap::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    s32 v3;
    s32 v4;
    AnimLayout* layout;
    s32 v8;
    if (mLayout) {
        s32 flags = mFlags;
        if ((flags & 4) == 0 && (flags & 16) == 0) {
            updateTouchViewport();
            nw::lyt::Pane* fieldMapPane = mFieldMapPane;
            if ((fieldMapPane->mFlags & 1) == 0) {
                v3 = 0;
                v4 = 0;
                s32 v5 = mAreaMapPane->mFlags & 1;
                if (v5 == 0) {
                    layout = mLayout;
                    if (v5 == 0) goto L1F_1;
                    goto L20_1;
                }
            } else if (fieldMapPane->mAlpha != 0) {
                v3 = 1;
                v4 = 0;
                s32 v6 = mAreaMapPane->mFlags & 1;
                if (v6 == 0) {
                    layout = mLayout;
                    if (v6 == 0) goto L1F_1;
                    goto L20_1;
                }
            } else {
                v3 = 0;
                v4 = 0;
                s32 v7 = mAreaMapPane->mFlags & 1;
                if (v7 == 0) {
                    layout = mLayout;
                    if (v7 == 0) goto L1F_1;
                    goto L20_1;
                }
            }
            layout = mLayout;
            if (fieldMapPane->mAlpha != 0) goto L20_1;
        L1F_1:;
            v8 = 0;
            goto L21;
        L20_1:;
            v8 = 1;
        L21:;
            layout->setPaneVisible(fieldMapPane, v4);
            mLayout->setPaneVisible(mAreaMapPane, 0);
            AnimLayout* layout2 = mLayout;
            if (field<s32>(layout2, 0x10) == 0) {
                GameLayout* layout3 = layout2->mLayout;
                if (layout3) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout3, drawInfo));
            }
            sead::Viewport viewport(sCurrentFrameBuffer);
            mTouchViewport.applyScissor();
            if (v3 != 0) mLayout->setPaneVisible(mFieldMapPane, 1);
            if (v8 != 0) mLayout->setPaneVisible(mAreaMapPane, 1);
            AnimLayout* layout4 = mLayout;
            if (field<s32>(layout4, 0x10) == 0) {
                GameLayout* layout5 = layout4->mLayout;
                if (layout5) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout5, drawInfo));
            }
            viewport.applyScissor();
        }
    }
}
