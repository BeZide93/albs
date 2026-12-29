#include "Menu/PinStickedParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MojTelephone.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FieldMapField.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinSticked.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void FieldMap::pickUpPin(PinColor color, f32 x, f32 y)
{
    sMenuMgr->pickUpPin(color, x, y);
}

void Pin::pickUp(f32 x, f32 y)
{
    mPosition.x = x;
    mPosition.y = y;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    mSlideStart.x = x;
    mSlideStart.y = y;
    mSlideFrames = 0.0f;
    if ((u8)mFieldMap->mStateMachine.mState == cState_MoveCancelBase) {
        mStateMachine.change(cState_TouchOnL);
    } else {
        mStateMachine.change(cState_TouchOnS);
    }
    updatePosition();
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    AnimLayout* layout2 = mLayout;
    nw::lyt::DrawInfo* drawInfo = &sLayoutMgr->mDrawInfo;
    if (field<s32>(layout2, 0x10) != 0) return;
    GameLayout* layout3 = layout2->mLayout;
    layout3->calculate(drawInfo, true);
}

void PinSticked::executeStick()
{
    if ((s32)mStateMachine.mTimer == 0xD) {
        if ((u8)mFieldMap->mStateMachine.mState == cState_StandS) return;
        mFlags &= ~4;
        mStateMachine.change(cState_StandS);
    }
    if ((s32)mStateMachine.mTimer == 9 && (u8)mFieldMap->mStateMachine.mState == cState_StandS) {
        mFlags &= ~4;
        mStateMachine.change(cState_StandL);
    }
}

void PinSticked::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void PinSticked::setColor(PinColor color)
{
    mColor = color;
    if (color == cPinColor_Red) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 5;
        mColorAnim.mMode = 0;
    } else if (color == cPinColor_Blue) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 6;
        mColorAnim.mMode = 0;
    } else if (color == cPinColor_Yellow) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 7;
        mColorAnim.mMode = 0;
    }
    mColorAnim.showLastFrame();
}

void PinSticked::startWait()
{
    u16* touchFlags;
    s32 newFlags;
    ((LayoutAnim*)&mInMode)->stop();
    s8 state = mStateMachine.mState;
    if (state != 0) {
        mFlags &= ~4;
        if (state == 2) {
            TouchArea* touchArea = mTouchArea;
            s32 touchPaneS = (s32)mTouchPaneS;
            touchArea->mPane = (nw::lyt::Pane*)touchPaneS;
            if (touchPaneS != 0) touchPaneS = 1;
            touchFlags = &touchArea->mFlags;
            if (touchPaneS != 0) goto L1F;
        } else {
            if (state != 3) return;
            TouchArea* touchArea2 = mTouchArea;
            s32 touchPaneL = (s32)mTouchPaneL;
            touchArea2->mPane = (nw::lyt::Pane*)touchPaneL;
            if (touchPaneL != 0) touchPaneL = 1;
            touchFlags = &touchArea2->mFlags;
            if (touchPaneL != 0) goto L1F;
        }
        newFlags = *touchFlags & ~64;
        goto L24;
    L1F:;
        newFlags = *touchFlags | 64;
    L24:;
        *touchFlags = newFlags;
        mTouchArea->reset();
    }
}

void PinSticked::startIn()
{
    f32 x;
    s32 mode;
    LayoutAnim* colorAnim;
    u16* inMode;
    mFlags |= 32;
    mStateAnim.stop();
    PinColor color = mColor;
    if (color == cPinColor_Red) {
        mode = 0;
        mColorAnim.mLayout = mLayout;
        colorAnim = &mColorAnim;
        mColorAnim.mIndex = 5;
    } else {
        if (color != cPinColor_Blue) {
            if (color != cPinColor_Yellow) goto L24;
            mColorAnim.mLayout = mLayout;
            mColorAnim.mIndex = 7;
            mColorAnim.mMode = 0;
            goto L24;
        }
        mode = 0;
        mColorAnim.mLayout = mLayout;
        colorAnim = &mColorAnim;
        mColorAnim.mIndex = 6;
    }
    colorAnim->mMode = mode;
L24:;
    mColorAnim.showLastFrame();
    s8 state = mStateMachine.mState;
    if (state != 0) {
        nw::lyt::Pane* rootPane = mRootPane;
        f32 paneX = rootPane->mTranslate.x;
        f32 paneY = rootPane->mTranslate.y;
        if (paneX < -97.0f || paneX > 67.0f || paneY > 98.0f || paneY < -71.0f) {
            FieldMap* fieldMap = mFieldMap;
            if (fieldMap && (u8)fieldMap->mStateMachine.mState != cState_Invalid) {
                mFlags |= 4;
                return;
            }
        }
        mFlags &= ~4;
        AnimLayout* layout = mLayout;
        if (state == 3) {
            mInLayout = layout;
            mInAnim = 0;
            inMode = &mInMode;
            mInMode = 0;
        } else {
            mInLayout = layout;
            mInAnim = 2;
            inMode = &mInMode;
            mInMode = 0;
        }
        ((LayoutAnim*)inMode)->play(1.0f);
    }
}

void PinSticked::executeStandL()
{
    f32 x;
    if (sMenuMgr->isItemSelectionDone()) {
        TouchArea* touchArea = mTouchArea;
        if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0) {
            FieldMap* fieldMap = mFieldMap;
            if ((u8)fieldMap->mStateMachine.mState == cState_StandS) {
                fieldMap->pickUpPin(mColor, mPosition.x, mPosition.y);
                mStateMachine.change(cState_Invalid);
                s8 state = mState;
                if (state == 1 || (state == 3 && (u8)mNextState == 3)) {
                    requestOut();
                    skipOut();
                }
            }
        }
    }
}

void PinSticked::executeStandS()
{
    f32 x;
    if (sMenuMgr->isItemSelectionDone()) {
        TouchArea* touchArea = mTouchArea;
        if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0) {
            FieldMap* fieldMap = mFieldMap;
            if ((u8)fieldMap->mStateMachine.mState == cState_Invalid) {
                fieldMap->pickUpPin(mColor, mPosition.x, mPosition.y);
                mStateMachine.change(cState_Invalid);
                s8 state = mState;
                if (state == 1 || (state == 3 && (u8)mNextState == 3)) {
                    requestOut();
                    skipOut();
                }
            }
        }
    }
}

void PinSticked::remove()
{
    mStateMachine.change(cState_Invalid);
    s8 state = mState;
    if (state != 1 && (state != 3 || (u8)mNextState != 3)) return;
    requestOut();
    skipOut();
}

void PinSticked::startOut()
{
    u16* outMode;
    f32 x;
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->reset();
    s8 state = mStateMachine.mState;
    if (state != 0) {
        nw::lyt::Pane* rootPane = mRootPane;
        touchArea2 = (TouchArea*)bits(rootPane->mTranslate.x);
        s32 paneY = bits(rootPane->mTranslate.y);
        if ((u32)(s32)touchArea2 <= (u32)(s32)(s32)0xC2C20000 && (s32)touchArea2 <= 0x42860000) {
            touchArea2 = (TouchArea*)0x42C40000;
            if (paneY <= (s32)touchArea2) {
                touchArea2 = (TouchArea*)(s32)0xC28E0000;
                if ((u32)paneY <= (u32)(s32)touchArea2) {
                    AnimLayout* layout = mLayout;
                    if (state == 3) {
                        mOutLayout = layout;
                        mOutAnim = 1;
                        outMode = &mOutMode;
                        mOutMode = 0;
                    } else {
                        mOutLayout = layout;
                        mOutAnim = 3;
                        outMode = &mOutMode;
                        mOutMode = 0;
                    }
                    ((LayoutAnim*)outMode)->play(1.0f);
                }
            }
        }
    }
}

void PinSticked::standLarge()
{
    nw::lyt::Pane* paneS = mPaneS;
    AnimLayout* layout = mLayout;
    if (paneS->mAlpha != 0) {
        paneS->mAlpha = 0;
        layout->mFlags |= 2;
    }
    mStateMachine.change(cState_StandL);
}

void PinSticked::executeInvalid()
{

}

void PinSticked::updateFade()
{
    TouchArea* touchArea3;
    u16 flags5;
    u16* touchFlags;
    s32 newFlags;
    TouchArea* touchArea;
    u16 flags2;
    s32 flags7;
    if ((u8)mFieldMap->mStateMachine.mState == cState_Invalid) {
        if (!mIsDisabled) {
            nw::lyt::Pane* picturePaneL = mPicturePaneL;
            AnimLayout* layout = mLayout;
            if (picturePaneL->mAlpha != 0xFF) {
                picturePaneL->mAlpha = 0xFF;
                layout->mFlags |= 2;
            }
        }
        s32 flags = mFlags;
        if ((flags & 4) == 0) {
            touchArea = mTouchArea;
            flags2 = touchArea->mFlags;
            if ((flags2 & 64) == 0) goto L38_1;
        } else if ((u8)mState != 3) {
            touchArea = mTouchArea;
            flags2 = touchArea->mFlags;
            if ((flags2 & 64) == 0) goto L38_1;
        } else if ((u8)mNextState != 3) {
            touchArea = mTouchArea;
            flags2 = touchArea->mFlags;
            if ((flags2 & 64) == 0) goto L38_1;
        } else {
            s8 state = mStateMachine.mState;
            if (state == 0) {
                touchArea = mTouchArea;
                flags2 = touchArea->mFlags;
                if ((flags2 & 64) == 0) goto L38_1;
            } else if (state != 1) {
                mFlags = flags & ~4;
                touchArea = mTouchArea;
                flags2 = touchArea->mFlags;
                if ((flags2 & 64) == 0) goto L38_1;
            } else {
                touchArea = mTouchArea;
                flags2 = touchArea->mFlags;
                if ((flags2 & 64) == 0) goto L38_1;
            }
        }
        if (touchArea->mPane) return;
    L38_1:;
        touchFlags = &touchArea->mFlags;
        newFlags = flags2 | 64;
    } else {
        sead::Vector3f* panePosition = &mRootPane->mTranslate;
        f32 paneX = panePosition->x;
        f32 paneY = panePosition->y;
        if (paneX >= -97.0f && paneX <= 67.0f && paneY <= 98.0f && paneY >= -71.0f) {
            if (!mIsDisabled) {
                nw::lyt::Pane* picturePaneL3 = mPicturePaneL;
                AnimLayout* layout3 = mLayout;
                if (picturePaneL3->mAlpha != 0xFF) {
                    picturePaneL3->mAlpha = 0xFF;
                    layout3->mFlags |= 2;
                }
            }
            TouchArea* touchArea4 = mTouchArea;
            u16 flags6 = touchArea4->mFlags;
            if ((flags6 & 64) != 0) {
                if (!touchArea4->mPane) {
                    touchArea4->mFlags = flags6 | 64;
                    flags7 = mFlags;
                    if ((flags7 & 4) == 0) return;
                } else {
                    flags7 = mFlags;
                    if ((flags7 & 4) == 0) return;
                }
            } else {
                touchArea4->mFlags = flags6 | 64;
                flags7 = mFlags;
                if ((flags7 & 4) == 0) return;
            }
            if ((u8)mState != 3 || (u8)mNextState != 3) return;
            s8 state2 = mStateMachine.mState;
            if (state2 == 0) return;
            if (state2 != 1) mFlags = flags7 & ~4;
            return;
        }
        if (paneX >= -107.0f && paneX <= 77.0f && paneY <= 108.0f && paneY >= -81.0f) {
            s32 flags4 = mFlags;
            if ((flags4 & 4) == 0) {
                touchArea3 = mTouchArea;
                flags5 = touchArea3->mFlags;
                if ((flags5 & 64) == 0) goto LB7;
            } else if ((u8)mState == 3) {
                if ((u8)mNextState == 3) {
                    mFlags = flags4 & ~4;
                    touchArea3 = mTouchArea;
                    flags5 = touchArea3->mFlags;
                    if ((flags5 & 64) == 0) goto LB7;
                } else {
                    touchArea3 = mTouchArea;
                    flags5 = touchArea3->mFlags;
                    if ((flags5 & 64) == 0) goto LB7;
                }
            } else {
                touchArea3 = mTouchArea;
                flags5 = touchArea3->mFlags;
                if ((flags5 & 64) == 0) goto LB7;
            }
            if (touchArea3->mPane) goto L79;
        LB7:;
            touchArea3->mFlags = flags5 | 64;
        L79:;
            nw::lyt::Pane* rootPane = mRootPane;
            f32 fadeX = rootPane->mTranslate.x;
            f32 fadeY = rootPane->mTranslate.y;
            f32 edgeX = fadeX < 0.0f ? fadeX - -107.0f : 77.0f - fadeX;
            f32 edgeY = fadeY < 0.0f ? fadeY - -81.0f : 108.0f - fadeY;
            if (!(edgeX < edgeY)) edgeX = edgeY;
            f32 opacity = edgeX * 0.1f;
            if (opacity < 0.0f) {
                opacity = 0.0f;
            } else if (opacity > 1.0f) {
                opacity = 1.0f;
            }
            if (mIsDisabled) return;
            nw::lyt::Pane* picturePaneL2 = mPicturePaneL;
            AnimLayout* layout2 = mLayout;
            s32 alpha = (u8)(s32)(u32)(0.0 + 255.0 * (f64)opacity);
            if (picturePaneL2->mAlpha == alpha) return;
            picturePaneL2->mAlpha = alpha;
            layout2->mFlags |= 2;
            return;
        }
        mFlags |= 4;
        TouchArea* touchArea2 = mTouchArea;
        u16 flags3 = touchArea2->mFlags;
        if ((flags3 & 64) == 0 || !touchArea2->mPane) return;
        touchFlags = &touchArea2->mFlags;
        newFlags = flags3 & ~64;
    }
    *touchFlags = newFlags;
    return;
}

void PinSticked::standSmall()
{
    nw::lyt::Pane* paneL = mPaneL;
    AnimLayout* layout = mLayout;
    if (paneL->mAlpha != 0) {
        paneL->mAlpha = 0;
        layout->mFlags |= 2;
    }
    mStateMachine.change(cState_StandS);
}

void PinSticked::enterStick()
{
    mFlags |= 4;
    nw::lyt::Pane* paneL = mPaneL;
    AnimLayout* layout = mLayout;
    if (paneL->mAlpha != 0) {
        paneL->mAlpha = 0;
        layout->mFlags |= 2;
    }
    nw::lyt::Pane* paneS = mPaneS;
    AnimLayout* layout2 = mLayout;
    if (paneS->mAlpha != 0) {
        paneS->mAlpha = 0;
        layout2->mFlags |= 2;
    }
}

void PinSticked::executeSwitchToL()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_StandL);
}

void PinSticked::executeSwitchToS()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_StandS);
}

void PinSticked::enterStandS()
{
    mStateAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 0;
    mStateAnim.showFirstFrame();
    TouchArea* touchArea = mTouchArea;
    s32 touchPaneS = (s32)mTouchPaneS;
    touchArea->mPane = (nw::lyt::Pane*)touchPaneS;
    if (touchPaneS != 0) touchPaneS = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = touchPaneS != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
}

void PinSticked::exitInvalid(s32 next)
{

}

void PinSticked::enterInvalid()
{
    s32 hasPane = 0;
    mFlags |= 4;
    TouchArea* touchArea = mTouchArea;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
    mColor = cPinColor_Red;
    mColorAnim.mLayout = mLayout;
    mColorAnim.mIndex = 5;
    mColorAnim.mMode = 0;
    mColorAnim.showLastFrame();
}

void PinSticked::enterSwitchToL()
{
    mStateAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
}

void PinSticked::enterSwitchToS()
{
    mStateAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 2;
    mStateAnim.play(1.0f);
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
}

void PinSticked::stick(f32 x, f32 y)
{
    mPosition.x = x;
    mPosition.y = y;
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mNextState = 1;
        skipIn();
    }
    mStateMachine.change(cState_Stick);
}

void PinSticked::onHidden()
{
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    touchArea->mPane = (nw::lyt::Pane*)hasPane;
    if (hasPane != 0) hasPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
    if ((u8)mStateMachine.mState == cState_Stick) {
        if ((u8)mFieldMap->mStateMachine.mState == cState_StandS) {
            mStateMachine.changeTo(cState_StandL);
        } else {
            mStateMachine.changeTo(cState_StandS);
        }
    }
    InOutWidget::onHidden();
}

void PinSticked::setPanePosition(sead::Vector2f* position)
{
    f32 x = position->x;
    s32 roundedX = toInt(x);
    f32 x2 = (f32)roundedX;
    f32 x3 = x;
    if (x2 != x3) {
        x2 = 0.0f;
        x3 = x;
    }
    f32 y = position->y;
    if (!(x2 <= x3)) roundedX--;
    f32 paneX = (f32)roundedX;
    s32 roundedY = toInt(y);
    if ((f32)roundedY != y && !(0.0f <= y)) roundedY--;
    nw::lyt::Pane* rootPane = mRootPane;
    rootPane->mTranslate.x = paneX;
    rootPane->mTranslate.y = (f32)roundedY;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
}

PinSticked::PinSticked(FieldMap* fieldMap)
{
    f32 x;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mDisableAnimL.mMode = 0;
    mDisableAnimL.mIndex = -1;
    mDisableAnimL.mFrame = 0.0f;
    mDisableAnimL.mLayout = NULL;
    mDisableAnimS.mMode = 0;
    mDisableAnimS.mIndex = -1;
    mDisableAnimS.mFrame = 0.0f;
    mDisableAnimS.mLayout = NULL;
    mColorAnim.mMode = 0;
    mColorAnim.mIndex = -1;
    mColorAnim.mFrame = 0.0f;
    mColorAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mIsDisabled = false;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mColor = cPinColor_Red;
    mTouchPaneS = NULL;
    mTouchPaneL = NULL;
    mRootPane = NULL;
    mPaneS = NULL;
    mPaneL = NULL;
    mPicturePaneL = NULL;
    mAreaMapPane = NULL;
    mFieldMap = fieldMap;
    mUsableAreaPane = NULL;
    init(sPinStickedLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xA);
    layout->addTrack(0, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutL_00"))->cstr()));
    layout->addTrack(1, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutL_00"))->cstr()));
    layout->addTrack(2, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutS_00"))->cstr()));
    layout->addTrack(3, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutS_00"))->cstr()));
    layout->addTrack(4, "SwitchMap", NULL);
    layout->addTrack(5, "Red", NULL);
    layout->addTrack(6, "Blue", NULL);
    layout->addTrack(7, "Yellow", NULL);
    layout->addTrack(8, "Disable", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutL_00"))->cstr()));
    layout->addTrack(9, "Disable", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOutS_00"))->cstr()));
    mDisableAnimL.mLayout = layout;
    mDisableAnimL.mIndex = 8;
    mDisableAnimL.mMode = 0;
    mDisableAnimS.mLayout = layout;
    mDisableAnimS.mIndex = 9;
    mDisableAnimS.mMode = 0;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, NULL);
    mTouchPaneS = layout->findPane("B_PinS_00");
    mTouchPaneL = layout->findPane("B_PinL_00");
    mPaneS = layout->findPane("N_PinS_00");
    mPaneL = layout->findPane("N_PinL_00");
    mPicturePaneL = layout->findPane("P_PinL_00");
    mRootPane = layout->mLayout->mRootPane;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &PinSticked::enterInvalid, &PinSticked::executeInvalid, &PinSticked::exitInvalid);
    mStateMachine.registerState(cState_Stick, "cState_Stick", &PinSticked::enterStick, &PinSticked::executeStick, NULL);
    mStateMachine.registerState(cState_StandS, "cState_StandS", &PinSticked::enterStandS, &PinSticked::executeStandS, NULL);
    mStateMachine.registerState(cState_StandL, "cState_StandL", &PinSticked::enterStandL, &PinSticked::executeStandL, NULL);
    mStateMachine.registerState(cState_SwitchToL, "cState_SwitchToL", &PinSticked::enterSwitchToL, &PinSticked::executeSwitchToL, NULL);
    mStateMachine.registerState(cState_SwitchToS, "cState_SwitchToS", &PinSticked::enterSwitchToS, &PinSticked::executeSwitchToS, NULL);
    mStateMachine.change(cState_Invalid);
}

void MenuMgr::pickUpPin(PinColor color, f32 x, f32 y)
{
    for (s32 i = 0; i < 3; i++) {
        Pin** pinSlot = &mPins[safeIndex(i, 3)];
        if (*pinSlot) {
            Pin** p2 = &mPins[safeIndex(i, 3)];
            if ((u8)(*p2)->mStateMachine.mState == 0) {
                mPins[safeIndex(i, 3)]->pickUp(x, y);
                mPins[safeIndex(i, 3)]->setColor(color);
                return;
            }
        }
    }
}
