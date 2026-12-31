#include "Menu/FieldMapAnim.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MapArrowButton.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinSticked.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void FieldMap::setPinsEnabled(bool isEnabled)
{
    void** pins = mStuckPins.mPtrs;
    void** end = &pins[mStuckPins.mPtrNum];
    while (pins != end) {
        ((PinSticked*)*pins)->setDisabled(isEnabled ^ 1);
        pins = &pins[1];
    }
}

enum { cTouchFlag_Enabled = 0x40 };

void FieldMap::enterAreaAnim()
{
    mZoomAnim.mMode = 0;
    mZoomAnim.play(1.0f);
    mTouchArea->reset();
    mTouchArea->mPane = NULL;
    mTouchArea->mFlags &= ~cTouchFlag_Enabled;

    for (s32 i = 0; i < 20; i++) {
        PinSticked* pin = ((sead::PtrArray<PinSticked>&)mStuckPins).at(i);
        if (pin->mStateMachine.mState != PinSticked::cState_Invalid) pin->mStateMachine.change(PinSticked::cState_SwitchToL);
    }

    mScopeButton->setTouchable(false);
    mKinStaButton->setTouchable(false, false);
    mMapSwitch->mStateMachine.changeTo(MapSwitchButton::cState_Invalid);
    if (mPinStockNum != 0) mPinBaseTouchArea->mFlags &= ~cTouchFlag_Enabled;
    if (!mScopeButton->mIsOn) {
        mScopeButton->turnOn(true);
        mScopeButton->mExtendAnim.play(1.0f);
    }

    if (!mIsZoomedByStage) {
        if (mScopeButton->mIsToggled) playSE("SE_S_MAP_ZOOM_IN_DECIDE", NULL);
        playSE("SE_S_MAP_ZOOM_IN", NULL);
    }
}

void FieldMap::skipWarpAnimations()
{
    mSetMapAnim.showLastFrame();
    mSetWarpAnim.stop();
    mKinStaOutAnim.stop();
    mKinStaInAnim.showLastFrame();
    if (!mKinStaButton->mIsOn) {
        s8 state = mStateMachine.mState;
        if (!mScopeButton->mIsOn) {
            if (state != 0 && state != 3) mStateMachine.change(cState_Field);
        } else if (state != 2 && state != 1) {
            mStateMachine.change(cState_Area);
        }
        showMarkers();
        MapSwitchButton* mapSwitch = mMapSwitch;
        if ((u8)mapSwitch->mState == 0 && (u8)mapSwitch->mNextState == 0) {
            mapSwitch->mNextState = 1;
            mapSwitch->skipIn();
        }
    } else {
        mStateMachine.change(cState_Kinsta);
        sMenuMgr->showLinkChecker();
    }
    mPriority = 0x84;
    mWindow->sortWidgets();
    mIsWarpEndRequested = false;
    mIsWarpRequested = false;
}

void FieldMap::enterEndKinsta()
{
    f32 x;
    sMenuMgr->requestCloseKinStaWindow();
    sMenuMgr->hideLinkCheckerMapState();
    mKinStaButton->setTouchable(false, false);
    if (!mIsArea) {
        mKinStaButton->playSE(sead::SafeString("SE_S_MAP_KINSTA_OFF_FIELD"), NULL);
    } else {
        mZoomAnim.mMode = 0;
        mZoomAnim.play(1.0f);
        mStartScroll.x = mScroll.x;
        mStartScroll.y = mScroll.y;
        mTargetScroll = mAreaScroll;
        mScrollFramesLeft = 24.0f;
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
        mKinStaButton->playSE(sead::SafeString("SE_S_MAP_KINSTA_OFF_AREA"), NULL);
    }
    sMenuMgr->reopenDestinationIcons();
    sMenuMgr->reopenRaceGoalIcon();
    showMarkers();
    mScopeInAnim.play(1.0f);
    mScopeOutAnim.stop();
    if (sEventMgr->isFlagOn(0x20A)) {
        MapSwitchButton* mapSwitch = mMapSwitch;
        if ((u8)mapSwitch->mState == 0 && (u8)mapSwitch->mNextState == 0) mapSwitch->mNextState = 1;
    }
    MapKinStaButton* kinStaButton = mKinStaButton;
    if (!kinStaButton->mIsOn) return;
    kinStaButton->turnOff(true);
    kinStaButton->mOffAnim.play(1.0f);
}

void FieldMap::enterFieldAnim()
{
    f32 x;
    mZoomAnim.mMode = 2;
    mZoomAnim.play(1.0f);
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    if (hasPane != 0) hasPane = 1;
    touchArea->mPane = NULL;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    for (s32 i = 0; i < 4; i++) {
        MapArrowButton* arrow = mArrows[safeIndex(i, 4)];
        if ((u8)arrow->mState == 3 && (u8)arrow->mNextState == 3) mArrows[safeIndex(i, 4)]->requestOut();
    }
    for (s32 j = 0; j < 0x14; j++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        void* pin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
        if (field<u8>(pin, 0x6C) != 0) {
            void* shownPin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
            s8 pinState = field<s8>(shownPin, 0x6C);
            if (pinState != -1) {
                s32 pinExit = field<s32>(shownPin, 0x88);
                if (field<s32>(pinExit, pinState * 8) == 0) {
                    s32 v7 = field<s32>(pinExit, pinState * 8 + 0x4);
                    if ((v7 & 1) == 0 || v7 == 0) goto L51;
                }
                pcall<void>(field<s32>(shownPin, 0x7C), (void*)(pinExit + (pinState << 3)), 5);
            }
        L51:;
            s32 pinEvents = field<s32>(shownPin, 0x78);
            u8 prevState = field<u8>(shownPin, 0x6C);
            field<u8>(shownPin, 0x6C) = 5;
            field<s32>(shownPin, 0x68) = 0;
            field<u8>(shownPin, 0x6D) = prevState;
            if (pinEvents != 0) {
                const char* stateName = ((u32)field<s32>(shownPin, 0x70) > 5 ? (sead::SafeString*)(field<s32>(shownPin, 0x74) + 0xB4) : (sead::SafeString*)field<s32>(shownPin, 0x74))->cstr();
                ((EventPlayer*)field<s32>(shownPin, 0x78))->start(stateName);
            }
            s8 newState = field<s8>(shownPin, 0x6C);
            s32 pinEnter = field<s32>(shownPin, 0x80);
            if (field<s32>(pinEnter, newState * 8) == 0) {
                s32 v16 = field<s32>(pinEnter, newState * 8 + 0x4);
                if ((v16 & 1) == 0 || v16 == 0) goto L7E;
            }
            pcall<void>(field<s32>(shownPin, 0x7C), (void*)(pinEnter + (newState << 3)));
        }
    L7E:;
    }
    mStartScroll.x = mScroll.x;
    mStartScroll.y = mScroll.y;
    mTargetScroll.x = 0.0f;
    mTargetScroll.y = 0.0f;
    mScrollFramesLeft = 24.0f;
    mScopeButton->setTouchable(false);
    mKinStaButton->setTouchable(false, false);
    MapSwitchButton* mapSwitch = mMapSwitch;
    if ((u8)mapSwitch->mStateMachine.mState != cState_FieldAnim) mapSwitch->mStateMachine.change(MapSwitchButton::cState_Invalid);
    if ((u8)mPinStockNum != 0) {
        TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
        pinBaseTouchArea->mFlags &= ~64;
    }
    MapScopeButton* scopeButton = mScopeButton;
    if (scopeButton->mIsOn) {
        scopeButton->turnOff(true);
        scopeButton->mShrinkAnim.play(1.0f);
    }
    setMapTexture(1, mSmallMapPicture, 0);
    setMapTexture(0, mLargeMapPicture, 0);
    mNeedsSlitSearch = true;
    if (!mIsZoomedByStage) {
        if (mScopeButton->mIsToggled) playSE(sead::SafeString("SE_S_MAP_ZOOM_OUT_DECIDE"), NULL);
        playSE(sead::SafeString("SE_S_MAP_ZOOM_OUT"), NULL);
    }
    mIsZoomedByStage = false;
}

void FieldMap::executePrepareKinsta()
{
    s32 arePinsGone = 1;
    s32 ptrNum = mStuckPins.mPtrNum;
    for (s32 i = 0; i < 0x14; i++) {
        void* pin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(pin, 0xD) != 0 || field<u8>(pin, 0xE) != 0) {
            void* shownPin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
            if (field<u8>(shownPin, 0x6C) != 0) {
                arePinsGone = 0;
                break;
            }
        }
    }
    MapSwitchButton* mapSwitch = mMapSwitch;
    if ((u8)mapSwitch->mState == 3 && (u8)mapSwitch->mNextState == 3) {
        mapSwitch->requestOut();
        mMapSwitch->setTouchable(false);
    }
    bool isScopeMoving = mScopeOutAnim.isPlaying();
    if (!isScopeMoving) {
        if ((u8)mStateMachine.mPrevState == cState_Area) {
            s16 index = mZoomAnim.mIndex;
            AnimLayout* layout = mLayout;
            if (index >= 0) {
                AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
                if (animLayoutTrack->mIsPlaying) goto L44;
            }
        }
        MapSwitchButton* mapSwitch2 = mMapSwitch;
        if ((u8)mapSwitch2->mState == 0 && (u8)mapSwitch2->mNextState == 0 && arePinsGone != 0) mStateMachine.change(cState_StartKinsta);
    }
L44:;
    mNeedsSlitUpdate = true;
}
