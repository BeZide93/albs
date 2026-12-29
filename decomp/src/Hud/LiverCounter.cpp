#include "Hud/LiverCounterParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/LiverBlueCounter.hpp"
#include "Hud/LiverCounter.hpp"
#include "Hud/LiverNumberCounter.hpp"
#include "Hud/LiverPurpleCounter.hpp"
#include "Hud/LiverYellowCounter.hpp"
#include "Hud/NumberCounter.hpp"
#include "Hud/RupeeCounterParts.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u16 sLiverFlags[3];
extern u8 data_00713488[];

s32 NumberCounter::isChanged()
{
    if (isHeld() == 0) {
        s32 number = getNumber();
        if (number != -1) {
            s32 shownNumber = mShownNumber;
            if (shownNumber != -1) {
                if (shownNumber == number) return 0;
                return 1;
            }
        }
        mShownNumber = number;
        return 0;
    }
    return 1;
}

void NumberCounter::reset()
{
    mShownNumber = -1;
    mShownNumber = getNumber();
}

s32 LiverCounter::isChanged()
{
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    if (ptrs != ptrsEnd) {
        for (;;) {
            void* ptrs2 = *ptrs;
            if ((s32)mHeldCounter != (s32)ptrs2 && ((NumberCounter*)ptrs2)->isChanged() != 0) break;
            ptrs = &ptrs[1];
            if (ptrs == ptrsEnd) return 0;
        }
        return 1;
    }
    return 0;
}

void LiverCounter::initialize(AnimLayout* layout, LayoutWindow* window)
{
    for (s32 i = 0; i < 3; i++) {
        nw::lyt::Pane* pane = layout->findPane(sead::FormatFixedSafeString<32>("N_KimoPos3_%02d", i));
        sead::Vector3f& position = mPositions[safeIndex(i, 3)];
        if (pane) {
            position.x = pane->mTranslate.x;
            position.y = pane->mTranslate.y;
            position.z = pane->mTranslate.z;
        } else {
            if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
                sZeroVector3.x = 0.0f;
                sZeroVector3.y = 0.0f;
                sZeroVector3.z = 0.0f;
            }
            position.x = sZeroVector3.x;
            position.y = sZeroVector3.y;
            position.z = sZeroVector3.z;
        }
    }
    LiverNumberCounter* counter = new LiverBlueCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    counter = new LiverYellowCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    counter = new LiverPurpleCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    nw::lyt::Pane* pane = layout->findPane("N_KimoPos_00");
    if (pane) sSingleLiverPosition = pane->mTranslate;
    if (layout) sead::FormatFixedSafeString<32>("share[%s]", layout->mName.cstr());
    mLayout = layout;
    mFlags |= 0x18;
    setShown(0);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
}

void LiverCounter::updateWait()
{
    s32 isDone = 1;
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    if (ptrs != ptrsEnd) {
        do {
            void* ptrs2 = *ptrs;
            pcall<void>(field<s32>(ptrs2, 0x20), (void*)(field<s32>(ptrs2, 0x28) + (field<s8>(ptrs2, 0x10) << 3)));
            EventPlayer* eventPlayer = (EventPlayer*)field<s32>(ptrs2, 0x1C);
            s32 timer = field<s32>(ptrs2, 0xC) + 1;
            field<s32>(ptrs2, 0xC) = timer;
            if (eventPlayer) eventPlayer->update(true, (f32)(u32)timer);
            void* ptrs3 = *ptrs;
            ptrs = &ptrs[1];
            isDone &= field<s8>(ptrs3, 0x44);
        } while (ptrs != ptrsEnd);
        if (isDone == 0) return;
    }
    requestOut();
}

void LiverCounter::startIn()
{
    f32 x;
    s32 shownPane;
    sead::Vector3f* vector3f;
    s32 movedPane;
    setShown(1);
    InOutWidget::startIn();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 i = 0;
    void** counter = &mCounters.mPtrs[mCounters.mPtrNum - 1];
    s32 kind = i;
    do {
        bool isFlagOn = sEventMgr->isFlagOn(sLiverFlags[kind]);
        if (!isFlagOn) {
            s32 numberGetter = (kind << 3) + (s32)data_00713488;
            s32 getterAdjust = field<s32>(numberGetter, 0x4);
            s32 getterObject = (s32)((u8*)sPlayerMgr2 + (getterAdjust >> 1));
            s32 number = ((s32 (*)(s32))((getterAdjust & 1) == 0 ? field<s32>(numberGetter, 0x0) : field<s32>(field<s32>(getterObject, 0x0), field<s32>(numberGetter, 0x0))))(getterObject);
            if (number <= 0) {
                s32 hiddenPane = field<s32>(*counter, 0x54);
                if (hiddenPane == 0) goto L4A;
                field<u8>(hiddenPane, 0x44) &= 0xFE;
                goto L4A;
            }
        }
        shownPane = field<s32>(*counter, 0x54);
        if (shownPane != 0) field<u8>(shownPane, 0x44) = field<u8>(shownPane, 0x44) & 0xFE | 1;
        vector3f = &mPositions[i];
        movedPane = field<s32>(*counter, 0x54);
        if (movedPane != 0) {
            s32 x13 = bits(vector3f->x);
            s32 y = bits(vector3f->y);
            field<s32>(movedPane, 0x24) = bits(vector3f->z);
            field<s32>(movedPane, 0x1C) = x13;
            field<s32>(movedPane, 0x20) = y;
            field<u8>(movedPane, 0x44) = field<u8>(movedPane, 0x44) & 0xEF | 16;
        }
        i++;
    L4A:;
        kind++;
        counter = &counter[-1];
    } while (kind < 3);
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    while (ptrs != ptrsEnd) {
        void* ptrs2 = *ptrs;
        s32 firstState = ((NumberCounter*)ptrs2)->isNumberChanged() ^ 1;
        s8 prevState = field<s8>(ptrs2, 0x10);
        if (prevState != -1) {
            s32 exits = field<s32>(ptrs2, 0x2C);
            if (field<s32>(exits, prevState * 8) == 0) {
                s32 exitAdjust = field<s32>(exits, prevState * 8 + 0x4);
                if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L72;
            }
            pcall<void>(field<s32>(ptrs2, 0x20), (void*)(exits + (prevState << 3)), firstState);
        }
    L72:;
        s32 events = field<s32>(ptrs2, 0x1C);
        u8 prevStateByte = field<u8>(ptrs2, 0x10);
        field<u8>(ptrs2, 0x10) = firstState;
        field<s32>(ptrs2, 0xC) = 0;
        field<u8>(ptrs2, 0x11) = prevStateByte;
        if (events != 0) {
            s8 stateNow = field<s8>(ptrs2, 0x10);
            const char* stateName = ((u32)field<s32>(ptrs2, 0x14) <= (u32)stateNow ? (sead::SafeString*)field<s32>(ptrs2, 0x18) : (sead::SafeString*)(field<s32>(ptrs2, 0x18) + stateNow * 0x24))->cstr();
            ((EventPlayer*)field<s32>(ptrs2, 0x1C))->start(stateName);
        }
        s8 enteredState = field<s8>(ptrs2, 0x10);
        s32 enters = field<s32>(ptrs2, 0x24);
        if (field<s32>(enters, enteredState * 8) == 0) {
            s32 enterAdjust = field<s32>(enters, enteredState * 8 + 0x4);
            if ((enterAdjust & 1) == 0 || enterAdjust == 0) goto LA1;
        }
        pcall<void>(field<s32>(ptrs2, 0x20), (void*)(enters + (enteredState << 3)));
    LA1:;
        ptrs = &ptrs[1];
    }
}

void LiverCounter::setShown(s32 isShown)
{
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    while (ptrs != ptrsEnd) {
        s32 pane = field<s32>(*ptrs, 0x54);
        if (pane != 0) field<u8>(pane, 0x44) = field<u8>(pane, 0x44) & 0xFE | isShown;
        ptrs = &ptrs[1];
    }
}

void LiverCounter::reset()
{
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    while (ptrs != ptrsEnd) {
        ((NumberCounter*)*ptrs)->reset();
        ptrs = &ptrs[1];
    }
}

void LiverCounter::restart()
{
    void** ptrs = mCounters.mPtrs;
    void** ptrsEnd = &ptrs[mCounters.mPtrNum];
    if (ptrs != ptrsEnd) {
        while (((NumberCounter*)*ptrs)->restartHold() == 0) {
            ptrs = &ptrs[1];
            if (ptrs == ptrsEnd) break;
        }
    }
}

void CounterDisplay::holdLivers(s32 kind)
{
    mFlags |= 4;
    mLiverCounter->setHeldNum(kind);
}

void LiverCounter::setHeldNum(s32 kind)
{
    if (kind >= 0 && mCounters.mPtrNum > kind) mHeldCounter = (NumberCounter*)mCounters.mPtrs[kind];
}

LiverCounter::LiverCounter()
{
    mPane = NULL;
    mCounters.mPtrNum = 0;
    mCounters.mPtrNumMax = 0;
    mCounters.mPtrs = NULL;
    mCounters.setBuffer(3, (void*)mCounterBuffer);
    mHeldCounter = NULL;
}

void LiverNumberCounter::initializeWithPane(AnimLayout* layout, LayoutWindow* window)
{
    initialize(layout, window);
    nw::lyt::Pane* pane = layout->findPane(*getOwnPaneName());
    mPane = pane;
    mPosition = pane->mTranslate;
    if (pane) pane->mFlags &= 0xFE;
}
