#include "Menu/FieldMapField.hpp"

#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FieldMap::executeField()
{
    f32 x;
    updateIcons(true);
    s32 doubleTapTimer = mDoubleTapTimer;
    if (doubleTapTimer != 0) mDoubleTapTimer = doubleTapTimer - 1;
    s32 isOtherWorld = updateOtherWorld();
    if (isOtherWorld == 0) {
        if (!mIsWarpRequested) {
            MapScopeButton* scopeButton = mScopeButton;
            if (!scopeButton->mIsToggled && !scopeButton->mIsOn) {
                MapKinStaButton* kinStaButton = mKinStaButton;
                if (kinStaButton->mIsToggled || kinStaButton->mIsOn) {
                    if (mIsDisabledForKinsta || (sMenuMgr->isItemSelectionDone() && sMenuMgr->isFieldMapReady())) mStateMachine.change(cState_PrepareKinsta);
                    if (!mKinStaButton->mIsToggled) return;
                    mKinStaButton->playSE(sead::SafeString("SE_S_MAP_KINSTA_ON_FIELD"), NULL);
                    return;
                }
                s32 touchPosition = (s32)((u8*)sWindowFocusMgr + 0x10);
                f32 touchX = field<f32>(touchPosition, 0x0);
                f32 touchY = field<f32>(touchPosition, 0x4);
                mPrevTouchPosition.x = mTouchPosition.x;
                mPrevTouchPosition.y = mTouchPosition.y;
                mTouchPosition.x = touchX;
                mTouchPosition.y = touchY;
                bool isTouchDisabled = mIsTouchDisabled;
                bool isReady = sMenuMgr->isItemSelectionDone();
                if (isReady && sMenuMgr->isFieldMapReady() && (mPinBaseTouchArea->mFlags & 8) != 0) {
                    if ((u8)mPinStockNum != 0) {
                        sMenuMgr->takePin();
                        updatePinStock();
                    }
                    isTouchDisabled = true;
                }
                bool isPinTaken = sMenuMgr->isAnyPinTaken();
                if (isPinTaken) isTouchDisabled = true;
                mScopeButton->setTouchable(isTouchDisabled ^ 1);
                mKinStaButton->setTouchable(isTouchDisabled ^ 1, mIsDisabledForKinsta);
                mMapSwitch->setTouchable(isTouchDisabled ^ 1);
                TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
                s32 isTouchable = !mIsTouchDisabled ? 1 : 0;
                u16 flags = pinBaseTouchArea->mFlags;
                pinBaseTouchArea->mFlags = isTouchable != 0 ? flags | 64 : flags & ~64;
                if ((mTouchArea->mFlags & 16) == 0) return;
                if (mDoubleTapTimer == 0) {
                    mDoubleTapTimer = 0x14;
                    return;
                }
                if (isTouchDisabled) return;
                void* windowFocusMgr = sWindowFocusMgr;
                f32 tappedY = field<f32>(windowFocusMgr, 0x14);
                f32 targetX = (-15.0f - field<f32>(windowFocusMgr, 0x10)) * 2.7826f;
                if (targetX < -164.0f) {
                    targetX = -164.0f;
                } else if (targetX > 164.0f) {
                    targetX = 164.0f;
                }
                s32 roundedX = toInt(targetX);
                if ((f32)roundedX != targetX && !(0.0f <= targetX)) roundedX--;
                mTargetScroll.x = (f32)roundedX;
                f32 targetY = (16.0f - tappedY) * 2.7826f;
                if (targetY < -164.0f) {
                    targetY = -164.0f;
                } else if (targetY > 164.0f) {
                    targetY = 164.0f;
                }
                s32 roundedY = toInt(targetY);
                if ((f32)roundedY != targetY && !(0.0f <= targetY)) roundedY--;
                mTargetScroll.y = (f32)roundedY;
                mStartScroll.x = mScroll.x;
                mStartScroll.y = mScroll.y;
                mScrollFramesLeft = 24.0f;
            } else {
                mIsZoomedByStage = false;
                scrollToPlayer();
                if (mScrollFramesLeft <= 0.0f) {
                    mStartScroll.x = mScroll.x;
                    mStartScroll.y = mScroll.y;
                    mScrollFramesLeft = 24.0f;
                }
                if ((u8)mStateMachine.mState == cState_Area) updateArrows();
            }
            mStateMachine.change(cState_AreaAnim);
            return;
        }
        mStateMachine.change(cState_SwitchWarp);
    }
}
