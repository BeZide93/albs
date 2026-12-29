#include "Menu/PinParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Collision/CollisionShapeTransform.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Interpolation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinMenuWindow.hpp"
#include "Menu/PinSticked.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Pin::updateLayout()
{
    updatePosition();
    if (!isActive()) return;
    sead::ListNode* node = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)node + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        vcall<void>(widget, 0x8);
        node = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    LayoutWidget::updateLayout();
}

void FieldMap::placePin(sead::Vector2f* position, PinColor color)
{
    f32 x;
    void** pin = mStuckPins.mPtrs;
    void** pinsEnd = &pin[mStuckPins.mPtrNum];
    if (pin != pinsEnd) {
        while (field<u8>(*pin, 0x6C) != 0) {
            pin = &pin[1];
            if (pin == pinsEnd) return;
        }
        separatePin(position);
        ((PinSticked*)*pin)->place(position->x, position->y);
        ((PinSticked*)*pin)->setColor(color);
        sortPtrArray(&mStuckPins, (void*)&comparePins);
        s32 i = 0;
        do {
            field<u8>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0xF) = 0x15 - i;
            s32 touchArea = field<s32>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0x14);
            s32 priority = mTouchArea->mPriority - i - 1;
            i++;
            field<u8>(touchArea, 0x14) = priority;
        } while (i < 0x14);
        mWindow->sortWidgets();
        mWindow->sortTouchAreas();
    }
}

void FieldMap::stickPin(sead::Vector2f* position, PinColor color)
{
    f32 x;
    void** pin = mStuckPins.mPtrs;
    void** pinsEnd = &pin[mStuckPins.mPtrNum];
    if (pin != pinsEnd) {
        while (field<u8>(*pin, 0x6C) != 0) {
            pin = &pin[1];
            if (pin == pinsEnd) return;
        }
        separatePin(position);
        ((PinSticked*)*pin)->stick(position->x, position->y);
        ((PinSticked*)*pin)->setColor(color);
        sortPtrArray(&mStuckPins, (void*)&comparePins);
        s32 i = 0;
        do {
            field<u8>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0xF) = 0x15 - i;
            s32 touchArea = field<s32>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0x14);
            s32 priority = mTouchArea->mPriority - i - 1;
            i++;
            field<u8>(touchArea, 0x14) = priority;
        } while (i < 0x14);
        mWindow->sortWidgets();
        mWindow->sortTouchAreas();
    }
}

void FieldMap::separatePin(sead::Vector2f* position)
{
    s32 candidate[4];
    s32 direction[8];
    s32 nearestPosition[5];
    s32 minDistanceBits;
    s32 angle;
    s32 i = 0;
    f32 distance = 15.0f;
    copy<2>(candidate, position);
    f32 nearestDistance = findNearestPin((sead::Vector2f*)candidate, (sead::Vector2f*)direction, (sead::Vector2f*)nearestPosition);
    if (nearestDistance < 15.0f) {
        field<s32>(nearestPosition, 0x8) = degToAngle(22.5f);
        do {
            f32 x6 = field<f32>(direction, 0x0);
            f32 x7 = field<f32>(direction, 0x4);
            i++;
            if (x6 == 0.0f && x7 == 0.0f) {
                angle = 0;
            } else if (!(x6 >= 0.0f)) {
                if (!(x7 >= 0.0f)) {
                    if (!(x6 <= x7)) {
                        angle = (s32)(s32)0xC0000000 - atanTable(x6 / x7);
                    } else {
                        angle = atanTable(x7 / x6) + (s32)(s32)0x80000000;
                    }
                } else if (!(-x6 >= x7)) {
                    angle = atanTable(-x6 / x7) + 0x40000000;
                } else {
                    angle = (s32)(s32)0x80000000 - atanTable(x7 / -x6);
                }
            } else if (!(x7 >= 0.0f)) {
                if (!(x6 >= -x7)) {
                    angle = atanTable(x6 / -x7) + (s32)(s32)0xC0000000;
                } else {
                    angle = -atanTable(-x7 / x6);
                }
            } else if (!(x6 >= x7)) {
                angle = 0x40000000 - atanTable(x6 / x7);
            } else {
                angle = atanTable(x7 / x6);
            }
            s32 roundedAngle = ((u32)(angle + field<s32>(nearestPosition, 0x8)) >> 0x1D << 0x1D) + (s32)(s32)0xC0000000;
            s32 tryAngle = roundedAngle;
            sinCos((f32*)((s32)direction + 4), (f32*)direction, roundedAngle);
            f32 x36 = field<f32>(direction, 0x0);
            f32 x37 = field<f32>(direction, 0x4);
            f32 length = __builtin_sqrtf(x36 * x36 + x37 * x37);
            if (length > 0.0f) {
                f32 scale = distance / length;
                x36 *= scale;
                field<f32>(direction, 0x0) = x36;
                field<f32>(direction, 0x4) = x37 * scale;
            }
            f32 x40 = field<f32>(nearestPosition, 0x0);
            f32 x41 = field<f32>(nearestPosition, 0x4);
            field<f32>(candidate, 0x0) = x40 + x36;
            field<f32>(candidate, 0x4) = x41 + field<f32>(direction, 0x4);
            if (x40 < -250.0f) {
                x40 = -250.0f;
            } else if (x40 > 220.0f) {
                x40 = 220.0f;
            }
            field<f32>(candidate, 0x0) = x40;
            f32 x42 = x41;
            if (x42 < -220.0f) {
                x42 = -220.0f;
            } else if (x42 > 250.0f) {
                x42 = 250.0f;
            }
            s32 j = 0;
            field<f32>(candidate, 0x4) = x42;
            do {
                f32 minDistance = 100.0f;
                for (s32 k = 0; k < 0x14; k++) {
                    s32 ptrNum = mStuckPins.mPtrNum;
                    void** ptrs = (void**)field<u8>((u32)ptrNum > (u32)k ? mStuckPins.mPtrs[k] : NULL, 0x6C);
                    if (ptrs) {
                        s32 v12 = k;
                        if ((u32)ptrNum > (u32)v12) ptrs = mStuckPins.mPtrs;
                        s32 v13 = (s32)((u8*)((u32)ptrNum > (u32)v12 ? ptrs[k] : NULL) + 0x90);
                        f32 x44 = field<f32>(candidate, 0x0) - field<f32>(v13, 0x0);
                        f32 x45 = field<f32>(candidate, 0x4) - field<f32>(v13, 0x4);
                        f32 pinDistance = __builtin_sqrtf(x44 * x44 + x45 * x45);
                        if (pinDistance < minDistance) minDistance = pinDistance;
                    }
                }
                minDistanceBits = bits(minDistance);
                if (0x41700000 <= minDistanceBits) break;
                s32 nextAngle = tryAngle + 0x20000000;
                tryAngle = nextAngle;
                sinCos((f32*)((s32)direction + 4), (f32*)direction, nextAngle);
                f32 x51 = field<f32>(direction, 0x0);
                f32 x52 = field<f32>(direction, 0x4);
                f32 length2 = __builtin_sqrtf(x51 * x51 + x52 * x52);
                if (length2 > 0.0f) {
                    f32 scale2 = distance / length2;
                    field<f32>(direction, 0x0) = x51 * scale2;
                    field<f32>(direction, 0x4) = x52 * scale2;
                }
                f32 x55 = field<f32>(nearestPosition, 0x0);
                field<f32>(candidate, 0x0) = x55;
                f32 x56 = field<f32>(nearestPosition, 0x4);
                field<f32>(candidate, 0x4) = x56;
                f32 x57 = x55 + field<f32>(direction, 0x0);
                field<f32>(candidate, 0x0) = x57;
                f32 x58 = x56 + field<f32>(direction, 0x4);
                field<f32>(candidate, 0x4) = x58;
                if (x57 < -250.0f) {
                    x57 = -250.0f;
                } else if (x57 > 220.0f) {
                    x57 = 220.0f;
                }
                field<f32>(candidate, 0x0) = x57;
                if (x58 < -220.0f) {
                    x58 = -220.0f;
                } else if (x58 > 250.0f) {
                    x58 = 250.0f;
                }
                j++;
                field<f32>(candidate, 0x4) = x58;
            } while (j < 7);
            if (minDistanceBits >= 0x41700000) break;
            distance += 2.0f;
            copy<2>(candidate, position);
        } while (i < 0x14);
        if (i > 0) copy<2>(position, candidate);
    }
}

void Pin::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    if (sMenuMgr->isFieldMapReady()) return;
    requestClose();
    skipOut();
}

void MenuMgr::takePin()
{
    s32 i = 0;
    for (;;) {
        Pin** slot = &mPins[safeIndex(i, 3)];
        if (*slot) {
            Pin** slot2 = &mPins[safeIndex(i, 3)];
            if ((u8)(*slot2)->mStateMachine.mState == 0) break;
        }
        i++;
        if (i >= 3) return;
    }
    mPins[safeIndex(i, 3)]->take();
    mPins[safeIndex(i, 3)]->setColor(cPinColor_Red);
}

void Pin::setColor(PinColor color)
{
    mColor = color;
    if (color == cPinColor_Red) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 0xA;
        mColorAnim.mMode = 0;
    } else if (color == cPinColor_Blue) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 0xB;
        mColorAnim.mMode = 0;
    } else if (color == cPinColor_Yellow) {
        mColorAnim.mLayout = mLayout;
        mColorAnim.mIndex = 0xC;
        mColorAnim.mMode = 0;
    }
    mColorAnim.play(1.0f);
}

void Pin::startWait()
{

}

void Pin::startIn()
{
    if ((u8)mStateMachine.mState == cState_Invalid) return;
    mStateMachine.change(cState_Invalid);
}

void Pin::executeInvalid()
{

}

void Pin::executePopMenu()
{
    s32 mode;
    LayoutAnim* layoutAnim;
    if (sMenuMgr->isPinColorChosen()) {
        PinColor pinMenuColor = sMenuMgr->getPinMenuColor();
        mColor = pinMenuColor;
        if (pinMenuColor == cPinColor_Red) {
            mode = 0;
            mColorAnim.mLayout = mLayout;
            layoutAnim = &mColorAnim;
            mColorAnim.mIndex = 0xA;
        } else {
            if (pinMenuColor == cPinColor_Blue) {
                mColorAnim.mLayout = mLayout;
                mColorAnim.mIndex = 0xB;
                mColorAnim.mMode = 0;
                goto L26;
            }
            if (pinMenuColor != cPinColor_Yellow) goto L26;
            mode = 0;
            mColorAnim.mLayout = mLayout;
            layoutAnim = &mColorAnim;
            mColorAnim.mIndex = 0xC;
        }
        layoutAnim->mMode = mode;
    L26:;
        mColorAnim.play(1.0f);
    }
    if (sMenuMgr->isPinMenuClosed()) {
        if (!sMenuMgr->isPinDeleteChosen()) {
            s8 state = mFieldMap->mStateMachine.mState;
            if (state == 2 || state == 1) {
                mStateMachine.change(cState_TouchReleaseL);
                return;
            }
            mStateMachine.change(cState_TouchReleaseS);
            return;
        }
        mStateMachine.change(cState_BackStart);
    }
}

void Pin::executeBackBase()
{
    s16 index = mStateAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying && (s32)mStateMachine.mTimer < 0x23) return;
    }
    playSE(sead::SafeString("SE_S_MAP_PIN_BACK_BACE"), NULL);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) fieldMap->resetPinBase();
    mStateMachine.change(cState_Invalid);
}

void Pin::executeBackMove()
{
    sead::Vector2f position;
    f32 frame = (f32)(s32)mStateMachine.mTimer;
    if (frame > 18.0f) {
        mStateMachine.change(cState_BackBase);
        return;
    }
    f32 positionX = mBackSpeedX + mRootPane->mTranslate.x;
    f32 backEndSlope = mBackEndSlope;
    f32 backStartY = mBackStartY;
    if (positionX < -134.0f) positionX = -134.0f;
    f32 positionY = hermite(frame, 0.0f, backStartY, 100.0f, 18.0f, -41.0f, backEndSlope);
    position.x = positionX;
    position.y = positionY;
    setPanePosition(&position);
}

void Pin::enterMove()
{
    sead::Vector2f position;
    f32 grabOffsetY;
    f32 x;
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 5 || prevState == 7) {
        mStateAnim.mLayout = mLayout;
        mStateAnim.mIndex = 6;
        mStateAnim.mMode = 0;
        mStateAnim.play(1.0f);
        mSwitchAnim.showFirstFrame();
        mIsOverMap = true;
        mHasBeenOverMap = true;
        mGrabOffset.x = 0.0f;
        grabOffsetY = mRootPane->mTranslate.y - field<f32>(sWindowFocusMgr, 0x14);
    } else {
        mStateAnim.mLayout = mLayout;
        mStateAnim.mIndex = 0;
        mStateAnim.mMode = 0;
        mStateAnim.play(1.0f);
        mSwitchAnim.showLastFrame();
        mIsOverMap = false;
        mHasBeenOverMap = false;
        mGrabOffset.x = 0.0f;
        grabOffsetY = -41.0f - field<f32>(sWindowFocusMgr, 0x14);
    }
    mGrabOffset.y = grabOffsetY;
    mIndicatorAnim.play(1.0f);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) fieldMap->hidePinBase();
    void* sWindowFocusMgr2 = sWindowFocusMgr;
    position.x = field<f32>(sWindowFocusMgr2, 0x10) + mGrabOffset.x;
    position.y = field<f32>(sWindowFocusMgr2, 0x14) + mGrabOffset.y;
    setPanePosition(&position);
    if ((u8)mStateMachine.mPrevState == cState_Invalid) {
        playSE(sead::SafeString("SE_S_MAP_PIN_DRUG"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_S_MAP_PIN_DRUG_IN_MAP"), NULL);
}

void Pin::executeTouchOnL()
{
    if (!isWindowTouched(sWindowFocusMgr)) {
        if (mTouchPane->isHit(&mTouchPosition)) {
            if (!sMenuMgr->isItemSelectionDone() || !sMenuMgr->isFieldMapReady()) goto L36;
            sSoundMgr->stopSound(sead::SafeString("SE_S_MAP_PIN_HOLD"), 0);
            mStateMachine.change(cState_PopMenu);
            return;
        }
    } else {
        copy<2>(&mTouchPosition, (u8*)sWindowFocusMgr + 0x10);
        if (mTouchPane->isHit(&mTouchPosition)) goto L36;
    }
    mStateMachine.change(cState_TouchReleaseL);
    return;
L36:;
    if (mStateMachine.mTimer >= 0xF) mStateMachine.change(cState_Move);
}

void Pin::executeTouchOnS()
{
    if (!isWindowTouched(sWindowFocusMgr)) {
        if (mTouchPane->isHit(&mTouchPosition)) {
            if (!sMenuMgr->isItemSelectionDone() || !sMenuMgr->isFieldMapReady()) return;
            sSoundMgr->stopSound(sead::SafeString("SE_S_MAP_PIN_HOLD"), 0);
            mStateMachine.change(cState_PopMenu);
            return;
        }
    } else {
        copy<2>(&mTouchPosition, (u8*)sWindowFocusMgr + 0x10);
        if (mTouchPane->isHit(&mTouchPosition)) {
            if ((s32)mStateMachine.mTimer < 0x14) return;
            mStateMachine.change(cState_Move);
            return;
        }
    }
    mStateMachine.change(cState_TouchReleaseL);
    return;
}

void Pin::executeBackStart()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_BackMove);
}

void Pin::enterStick()
{
    mSwitchAnim.showFirstFrame();
    if ((u8)mFieldMap->mStateMachine.mState == cState_MoveCancelBase) {
        mStateAnim.mLayout = mLayout;
        mStateAnim.mIndex = 1;
        mStateAnim.mMode = 0;
        mStateAnim.play(1.0f);
        playSE(sead::SafeString("SE_S_MAP_PIN_STICK"), NULL);
    } else {
        mStateAnim.mLayout = mLayout;
        mStateAnim.mIndex = 2;
        mStateAnim.mMode = 0;
        mStateAnim.play(1.0f);
        playSE(sead::SafeString("SE_S_MAP_PIN_STICK_FIELD"), NULL);
    }
    mIsOverMap = true;
    mFieldMap->stickPin(&mTargetPosition, mColor);
    mSlideStart = mPosition;
    mSlideFrames = 8.0f;
    FieldMap* fieldMap = mFieldMap;
    if (!fieldMap) return;
    fieldMap->showPinBase();
}

void Pin::getMapPosition(sead::Vector2f* outPosition)
{
    sead::Vector3f* rootPosition = &mRootPane->mTranslate;
    f32 x = rootPosition->x;
    f32 y = rootPosition->y;
    if ((u8)mFieldMap->mStateMachine.mState == cState_MoveCancelBase) {
        nw::lyt::Pane* areaMapPane = mAreaMapPane;
        if (areaMapPane) {
            f32 x2 = y - areaMapPane->mTranslate.y;
            outPosition->x = x - areaMapPane->mTranslate.x;
            outPosition->y = x2;
        }
    } else {
        outPosition->x = -15.0f + (x - -15.0f) * 2.7826f;
        outPosition->y = 16.0f + (y - 16.0f) * 2.7826f;
    }
}

void Pin::setFieldMap(Widget* fieldMap)
{
    FieldMap* fieldMap2 = sead::DynamicCast<FieldMap>(fieldMap);
    mFieldMap = fieldMap2;
    mAreaMapPane = fieldMap2->mAreaMapPane;
    mUsableAreaPane = fieldMap2->mPinUsableAreaPane;
    mBasePane = fieldMap2->mPinBasePane;
}

void Pin::exitInvalid(s32 next)
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) fieldMap->hidePinBase();
    mFlags &= ~4;
}

void Pin::exitPopMenu(s32 next)
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) {
        fieldMap->setPinsEnabled(true);
        if (next != 0xA) mFieldMap->showPinBase();
    }
}

void Pin::enterInvalid()
{
    mTouchAnim.stop();
    mStateAnim.stop();
    FieldMap* fieldMap = mFieldMap;
    mColor = cPinColor_Red;
    if (fieldMap) fieldMap->showPinBase();
    mFlags |= 4;
}

void Pin::updatePosition()
{
    sead::Vector2f panePosition2;
    sead::Vector2f panePosition;
    bool hasBeenOverMap;
    s32 flags;
    f32 x;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 1 && state != 0xA && state != 0xB && state != 0xC) {
        f32 slideFrames = mSlideFrames;
        if (0.0f <= slideFrames) {
            mPosition.x = hermite(8.0f - slideFrames, 0.0f, mSlideStart.x, 0.001f, 8.0f, mTargetPosition.x, 0.001f);
            f32 nextY = hermite(8.0f - mSlideFrames, 0.0f, mSlideStart.y, 0.001f, 8.0f, mTargetPosition.y, 0.001f);
            f32 slideFrames2 = mSlideFrames;
            mPosition.y = nextY;
            mSlideFrames = slideFrames2 - 1.0f;
        }
        nw::lyt::Pane* areaMapPane = mAreaMapPane;
        if (areaMapPane) {
            f32 scaleY = areaMapPane->mScale.y;
            f32 x4 = areaMapPane->mTranslate.y + 16.0f;
            panePosition.x = areaMapPane->mTranslate.x + -15.0f + (mPosition.x - -15.0f) * areaMapPane->mScale.x;
            panePosition.y = x4 + (mPosition.y - 16.0f) * scaleY;
            setPanePosition(&panePosition);
        }
        if ((u8)mStateMachine.mState == cState_MoveCancelMap) {
            sead::Vector3f* rootPosition = &mRootPane->mTranslate;
            f32 positionX = rootPosition->x;
            f32 positionY = rootPosition->y;
            if (positionX >= -97.0f && positionX <= 67.0f && positionY <= 98.0f && positionY >= -71.0f) {
                panePosition2.x = positionX;
                panePosition2.y = positionY;
                if (mUsableAreaPane->isHit(&panePosition2)) {
                    if (mIsOverMap) return;
                    mSwitchAnim.showFirstFrame();
                    mHasBeenOverMap = true;
                    mIsOverMap = true;
                    flags = mFlags & ~4;
                    goto L64;
                }
            }
            if (!mIsOverMap) return;
            mSwitchAnim.showLastFrame();
            hasBeenOverMap = mHasBeenOverMap;
            mIsOverMap = false;
            if (!hasBeenOverMap) return;
            flags = mFlags | 4;
        L64:;
            mFlags = flags;
        }
    }
}

void Pin::onHidden()
{
    InOutWidget::onHidden();
    s8 state = mStateMachine.mState;
    if (state != 0) {
        if (state == 9 || state == 5 || state == 6 || state == 7 || state == 8) {
            FieldMap* fieldMap = mFieldMap;
            if (fieldMap) {
                fieldMap->placePin(&mTargetPosition, mColor);
                mSlideStart = mPosition;
                mSlideFrames = 8.0f;
            }
        }
        mStateMachine.change(cState_Invalid);
    }
}

void Pin::setPanePosition(sead::Vector2f* position)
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
    f32 x4 = (f32)roundedX;
    s32 roundedY = toInt(y);
    if ((f32)roundedY != y && !(0.0f <= y)) roundedY--;
    nw::lyt::Pane* rootPane = mRootPane;
    rootPane->mTranslate.x = x4;
    rootPane->mTranslate.y = (f32)roundedY;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
}

void Pin::take()
{
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mNextState = 1;
        skipIn();
    }
    if ((u8)mStateMachine.mState == cState_Invalid) {
        FieldMap* fieldMap = mFieldMap;
        if (fieldMap) {
            fieldMap->mLeaveBaseAnim.play(1.0f);
            fieldMap->mBackToBaseAnim.stop();
            fieldMap->mBaseValidAnim.showFirstFrame();
        }
    }
    mStateMachine.change(cState_Move);
}

void Pin::executeMove()
{
    sead::Vector2f position3;
    sead::Vector2f position2;
    s32 position[2];
    f32 x;
    f32 offsetX;
    f32 offsetY;
    if (isWindowTouched(sWindowFocusMgr)) {
        nw::lyt::Pane* touchPointPane = mTouchPointPane;
        u32 timer = mStateMachine.mTimer;
        f32 x17 = touchPointPane->mTranslate.x;
        f32 y = touchPointPane->mTranslate.y;
        if ((s32)timer > 0xE) {
            offsetX = -x17;
            offsetY = -y;
        } else if ((s32)timer < 4) {
            offsetX = mGrabOffset.x;
            offsetY = mGrabOffset.y;
        } else {
            f32 frame = (f32)(s32)timer - 4.0f;
            offsetX = hermite(frame, 0.0f, mGrabOffset.x, 0.001f, 10.0f, -x17, 0.001f);
            offsetY = hermite(frame, 0.0f, mGrabOffset.y, 0.001f, 10.0f, -y, 0.001f);
        }
        void* sWindowFocusMgr2 = sWindowFocusMgr;
        position2.x = field<f32>(sWindowFocusMgr2, 0x10) + offsetX;
        position2.y = field<f32>(sWindowFocusMgr2, 0x14) + offsetY;
        setPanePosition(&position2);
        s32 isOverMap = 0;
        sead::Vector3f* rootPosition = &mRootPane->mTranslate;
        f32 positionX = rootPosition->x;
        f32 positionY = rootPosition->y;
        if (positionX >= -97.0f && positionX <= 67.0f && positionY <= 98.0f && positionY >= -71.0f) {
            position3.x = positionX;
            position3.y = positionY;
            if (mUsableAreaPane->isHit(&position3)) {
                isOverMap = 1;
                if (mIsOverMap) return;
                mSwitchAnim.showFirstFrame();
                mHasBeenOverMap = isOverMap;
                goto L90;
            }
        }
        if (!mIsOverMap) return;
        mSwitchAnim.showLastFrame();
    L90:;
        mIsOverMap = isOverMap;
        return;
    }
    if (!mIsOverMap) {
        if ((u8)mStateMachine.mState == cState_Move) {
            copy<2>(position, &mRootPane->mTranslate);
            if ((u8)mStateMachine.mPrevState == cState_Invalid || mBasePane->isHit((sead::Vector2f*)position)) {
                mStateMachine.change(cState_MoveCancelBase);
                return;
            }
            s8 prevState = mStateMachine.mPrevState;
            if (prevState == 5 || prevState == 7) mStateMachine.change(cState_MoveCancelMap);
        }
    } else {
        getMapPosition(&mPosition);
        mTargetPosition = mPosition;
        mSlideStart = mPosition;
        mSlideFrames = 0.0f;
        mStateMachine.change(cState_Stick);
    }
}

Pin::Pin()
    : LayoutWindow(0)
{
    f32 x;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mColorAnim.mMode = 0;
    mColorAnim.mIndex = -1;
    mColorAnim.mFrame = 0.0f;
    mColorAnim.mLayout = NULL;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mIndicatorAnim.mMode = 0;
    mIndicatorAnim.mIndex = -1;
    mIndicatorAnim.mFrame = 0.0f;
    mIndicatorAnim.mLayout = NULL;
    mSwitchAnim.mMode = 0;
    mSwitchAnim.mIndex = -1;
    mSwitchAnim.mFrame = 0.0f;
    mSwitchAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mIsOverMap = false;
    mHasBeenOverMap = false;
    mGrabOffset.x = 0.0f;
    mGrabOffset.y = 0.0f;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mBackSpeedX = 0.0f;
    mBackStartY = 0.0f;
    mBackEndSlope = 0.0f;
    mSlideStart.x = 0.0f;
    mSlideStart.y = 0.0f;
    mSlideFrames = 0.0f;
    mColor = cPinColor_Red;
    mTouchPosition.x = 0.0f;
    mTouchPosition.y = 0.0f;
    mTouchPointPane = NULL;
    mRootPane = NULL;
    mAreaMapPane = NULL;
    mUsableAreaPane = NULL;
    mBasePane = NULL;
    mFieldMap = NULL;
    init(sPinLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xD);
    layout->addTrack(0, "LeaveBase", NULL);
    layout->addTrack(1, "Stick", NULL);
    layout->addTrack(2, "StickLtoS", NULL);
    layout->addTrack(3, "TouchOnStoL", NULL);
    layout->addTrack(4, "TouchOn", NULL);
    layout->addTrack(5, "TouchDecide", NULL);
    layout->addTrack(6, "Take", NULL);
    layout->addTrack(7, "WaitIndicator", NULL);
    layout->addTrack(8, "BacktoBase", NULL);
    layout->addTrack(9, "SwitchIndicator", NULL);
    layout->addTrack(0xA, "Red", NULL);
    layout->addTrack(0xB, "Blue", NULL);
    layout->addTrack(0xC, "Yellow", NULL);
    mStateAnim.mLayout = layout;
    mStateAnim.mIndex = 0;
    mStateAnim.mMode = 0;
    mColorAnim.mLayout = layout;
    mColorAnim.mIndex = 0xA;
    mColorAnim.mMode = 0;
    mTouchAnim.mLayout = layout;
    mTouchAnim.mIndex = 4;
    mTouchAnim.mMode = 0;
    mIndicatorAnim.mLayout = layout;
    mIndicatorAnim.mIndex = 7;
    mIndicatorAnim.mMode = 0;
    mSwitchAnim.mLayout = layout;
    mSwitchAnim.mIndex = 9;
    mSwitchAnim.mMode = 0;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &Pin::enterInvalid, &Pin::executeInvalid, &Pin::exitInvalid);
    mStateMachine.registerState(cState_Move, "cState_Move", &Pin::enterMove, &Pin::executeMove, NULL);
    mStateMachine.registerState(cState_MoveCancelBase, "cState_MoveCancelBase", &Pin::enterMoveCancelBase, &Pin::executeMoveCancelBase, NULL);
    mStateMachine.registerState(cState_MoveCancelMap, "cState_MoveCancelMap", &Pin::enterMoveCancelMap, &Pin::executeMoveCancelMap, NULL);
    mStateMachine.registerState(cState_Stick, "cState_Stick", &Pin::enterStick, &Pin::executeStick, NULL);
    mStateMachine.registerState(cState_TouchOnL, "cState_TouchOnL", &Pin::enterTouchOnL, &Pin::executeTouchOnL, NULL);
    mStateMachine.registerState(cState_TouchReleaseL, "cState_TouchReleaseL", &Pin::enterTouchReleaseL, &Pin::executeTouchReleaseL, NULL);
    mStateMachine.registerState(cState_TouchOnS, "cState_TouchOnS", &Pin::enterTouchOnS, &Pin::executeTouchOnS, NULL);
    mStateMachine.registerState(cState_TouchReleaseS, "cState_TouchReleaseS", &Pin::enterTouchReleaseS, &Pin::executeTouchReleaseS, NULL);
    mStateMachine.registerState(cState_PopMenu, "cState_PopMenu", &Pin::enterPopMenu, &Pin::executePopMenu, &Pin::exitPopMenu);
    mStateMachine.registerState(cState_BackStart, "cState_BackStart", &Pin::enterBackStart, &Pin::executeBackStart, NULL);
    mStateMachine.registerState(cState_BackMove, "cState_BackMove", &Pin::enterBackMove, &Pin::executeBackMove, NULL);
    mStateMachine.registerState(cState_BackBase, "cState_BackBase", &Pin::enterBackBase, &Pin::executeBackBase, NULL);
    mRootPane = layout->mLayout->mRootPane;
    mTouchPointPane = layout->findPane("N_TouchPoint_00");
    mTouchPane = layout->findPane("B_StateStick_00");
    mPriority = 0x49;
}

PinColor MenuMgr::getPinMenuColor()
{
    PinMenuWindow* pinMenuWindow = mPinMenuWindow;
    if (pinMenuWindow) pinMenuWindow = (PinMenuWindow*)pinMenuWindow->mColor;
    return (PinColor)(s32)pinMenuWindow;
}

bool MenuMgr::isPinColorChosen()
{
    s32 pinMenuWindow = (s32)mPinMenuWindow;
    s32 v = pinMenuWindow;
    if (v != 0) {
        pinMenuWindow = field<u8>(pinMenuWindow, 0xEA) & 0xE;
        if (pinMenuWindow != 0) pinMenuWindow = 1;
    }
    return pinMenuWindow;
}

bool MenuMgr::isPinDeleteChosen()
{
    s32 pinMenuWindow = (s32)mPinMenuWindow;
    s32 v = pinMenuWindow;
    if (v != 0) {
        pinMenuWindow = field<u8>(pinMenuWindow, 0xEA) & 1;
        if (pinMenuWindow != 0) pinMenuWindow = 1;
    }
    return pinMenuWindow;
}
