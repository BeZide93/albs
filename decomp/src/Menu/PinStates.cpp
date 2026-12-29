#include "Layout/InOutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Pin::enterPopMenu()
{
    sead::Vector2f position;
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 5;
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
    if (sMenuMgr->isPinMenuClosed()) {
        copy<2>(&position, &mRootPane->mTranslate);
        sMenuMgr->openPinMenu(&position, mColor);
    }
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) fieldMap->setPinsEnabled(false);
    playSE(sead::SafeString("SE_S_MAP_PIN_POP_MENU"), NULL);
}

void Pin::enterBackBase()
{
    sead::Vector2f position;
    f32 x;
    mIndicatorAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 8;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) {
        fieldMap->mLeaveBaseAnim.stop();
        fieldMap->mBackToBaseAnim.play(1.0f);
        fieldMap->mBaseValidAnim.showFirstFrame();
    }
    position.x = -134.0f;
    position.y = -41.0f;
    setPanePosition(&position);
}

void Pin::enterBackMove()
{
    f32 x;
    mStateAnim.stop();
    nw::lyt::Pane* rootPane = mRootPane;
    mBackSpeedX = (-134.0f - rootPane->mTranslate.x) * 0.055555556f;
    f32 y = rootPane->mTranslate.y;
    mBackStartY = y;
    f32 height = y - -41.0f;
    if (!(height > 0.0f)) height = -height;
    mBackEndSlope = -100.0f - height * 2.0f;
}

void Pin::enterTouchOnL()
{
    mSwitchAnim.showFirstFrame();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 1;
    mStateAnim.mMode = 0;
    mStateAnim.showLastFrame();
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 4;
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
    playSE(sead::SafeString("SE_S_MAP_PIN_HOLD"), NULL);
    copy<2>(&mTouchPosition, (u8*)sWindowFocusMgr + 0x10);
}

void Pin::enterTouchOnS()
{
    mSwitchAnim.showFirstFrame();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 2;
    mStateAnim.mMode = 0;
    mStateAnim.showLastFrame();
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 3;
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
    playSE(sead::SafeString("SE_S_MAP_PIN_HOLD"), NULL);
    copy<2>(&mTouchPosition, (u8*)sWindowFocusMgr + 0x10);
}

void Pin::enterBackStart()
{
    mIndicatorAnim.stop();
    mSwitchAnim.stop();
    mTouchAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 6;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void Pin::executeMoveCancelMap()
{
    f32 x;
    if (mTargetPosition.x != mPosition.x) return;
    if (mTargetPosition.y != mPosition.y) return;
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) {
        fieldMap->placePin(&mTargetPosition, mColor);
        mSlideStart = mPosition;
        mSlideFrames = 8.0f;
    }
    mStateMachine.change(cState_Invalid);
}

void Pin::executeTouchReleaseL()
{
    if (mTouchAnim.getFrame() < 1) {
        FieldMap* fieldMap = mFieldMap;
        if (fieldMap) fieldMap->placePin(&mTargetPosition, mColor);
        mStateMachine.change(cState_Invalid);
    }
}

void Pin::executeTouchReleaseS()
{
    if (mTouchAnim.getFrame() < 1) {
        FieldMap* fieldMap = mFieldMap;
        if (fieldMap) fieldMap->placePin(&mTargetPosition, mColor);
        mStateMachine.change(cState_Invalid);
    }
}

void Pin::executeMoveCancelBase()
{
    f32 x;
    if (mTargetPosition.x != mPosition.x) return;
    if (mTargetPosition.y != mPosition.y) return;
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_BackBase);
}

void Pin::enterMoveCancelMap()
{
    f32 x;
    mIsOverMap = false;
    mHasBeenOverMap = false;
    mTargetPosition.x = mPosition.x;
    mTargetPosition.y = mPosition.y;
    getMapPosition(&mPosition);
    mSlideStart.x = mPosition.x;
    mSlideStart.y = mPosition.y;
    mSlideFrames = 8.0f;
    playSE(sead::SafeString("SE_S_MAP_PIN_RETURN"), NULL);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) fieldMap->showPinBase();
}

void Pin::enterTouchReleaseL()
{
    mStateAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 4;
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void Pin::enterTouchReleaseS()
{
    mStateAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 3;
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void Pin::enterMoveCancelBase()
{
    if ((u8)mFieldMap->mStateMachine.mState == cState_MoveCancelBase) {
        nw::lyt::Pane* areaMapPane = mAreaMapPane;
        if (areaMapPane) {
            f32 targetY = -41.0f - areaMapPane->mTranslate.y;
            mTargetPosition.x = -134.0f - areaMapPane->mTranslate.x;
            mTargetPosition.y = targetY;
        }
    } else {
        mTargetPosition.x = -346.1294f;
        mTargetPosition.y = 16.0f + (-41.0f - 16.0f) * 2.7826f;
    }
    getMapPosition(&mPosition);
    mSlideStart.x = mPosition.x;
    mSlideStart.y = mPosition.y;
    mSlideFrames = 8.0f;
    if ((sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_S_MAP_PIN_DRUG")) ^ 1) != 0) playSE(sead::SafeString("SE_S_MAP_PIN_RETURN"), NULL);
}
