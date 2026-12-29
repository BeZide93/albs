#include "Menu/FieldMapPinBase.hpp"

#include "Layout/InOutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void FieldMap::disableTouchForKinsta()
{
    mIsTouchDisabled = true;
    mIsDisabledForKinsta = true;
    if (!mKinStaButton->mIsOn) {
        mScopeButton->setTouchable(false);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 hasPane = 0;
        if (hasPane != 0) hasPane = 1;
        touchArea->mPane = NULL;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
        mMapSwitch->setTouchable(false);
        if ((u8)mPinStockNum != 0) {
            TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
            pinBaseTouchArea->mFlags &= ~64;
        }
    }
    mIsWarpRequested = false;
}

void FieldMap::resetPinBase()
{
    updatePinStock();
    bool isPinHeld = sMenuMgr->isPinHeld();
    if (isPinHeld || mIsTouchDisabled) return;
    TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
    s32 pinBasePane = (s32)mPinBasePane;
    pinBaseTouchArea->mPane = (nw::lyt::Pane*)pinBasePane;
    if (pinBasePane != 0) pinBasePane = 1;
    u16 flags = pinBaseTouchArea->mFlags;
    pinBaseTouchArea->mFlags = pinBasePane != 0 ? flags | 64 : flags & ~64;
    mPinBaseTouchArea->reset();
    mPinStockAnim.mMode = 2;
    mPinStockAnim.play(1.0f);
    mPinValidAnim.mMode = 0;
    mPinValidAnim.showFirstFrame();
    mBaseValidAnim.mMode = 0;
    mBaseValidAnim.showFirstFrame();
}

void FieldMap::enterStartKinsta()
{
    if (sMenuMgr->isKinStaWindowClosed() && (sMenuMgr->isItemSelectionDone() || mIsDisabledForKinsta) && sMenuMgr->isItemTutorialClosed() && sMenuMgr->isCollectMenuClosed()) sMenuMgr->openKinStaWindow();
    sMenuMgr->showLinkCheckerMapState();
    MapKinStaButton* kinStaButton = mKinStaButton;
    if (kinStaButton->mIsOn) return;
    kinStaButton->turnOn(true);
    kinStaButton->mOnAnim.play(1.0f);
}

f32 FieldMap::findNearestPin(sead::Vector2f* position, sead::Vector2f* outOffset, sead::Vector2f* outPinPosition)
{
    f32 nearest = 100.0f;
    for (s32 i = 0; i < 0x14; i++) {
        void** ptrNum = (void**)mStuckPins.mPtrNum;
        void* pin = (u32)(s32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(pin, 0x6C) != 0) {
            void** p2 = ptrNum;
            s32 v = i;
            if ((u32)(s32)p2 > (u32)v) ptrNum = mStuckPins.mPtrs;
            s32 pinPosition = (s32)((u8*)((u32)(s32)p2 > (u32)v ? ptrNum[i] : NULL) + 0x90);
            f32 pinX = field<f32>(pinPosition, 0x0);
            f32 pinY = field<f32>(pinPosition, 0x4);
            f32 offsetX = position->x - pinX;
            f32 offsetY = position->y - pinY;
            f32 distance = __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY);
            if (distance < nearest) {
                nearest = distance;
                if (outOffset) {
                    outOffset->x = offsetX;
                    outOffset->y = offsetY;
                }
                if (outPinPosition) {
                    outPinPosition->x = pinX;
                    outPinPosition->y = pinY;
                }
            }
        }
    }
    return nearest;
}
