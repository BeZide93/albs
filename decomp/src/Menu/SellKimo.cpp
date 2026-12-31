#include "Menu/SelectButtonBase.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/KimoSelector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SellKimo.hpp"
#include "Menu/SellKimoTextSearcher.hpp"
#include "Menu/ShadowLinkItemButton.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "Types.hpp"

extern u16 sKimoFlags[3];
extern s32 data_006A66E0;
extern s32 data_006A66E4;
extern s32 sKimoNumGetters[6];

void SellKimo::startWait()
{
    LayoutWidget::startWait();
    takeInput();
    s32 widgetsOffset = mWidgetsOffset;
    s32 widget = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        field<u8>(widget, 0xE) = 3;
        widget = field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset;
    }
    mFlags |= 128;
}

void SellKimo::startIn()
{
    InOutWidget::startIn();
    mShownPrice = -1;
    void** shownButton = mShownButtons.mPtrs;
    void** shownButtonsEnd = &shownButton[mShownButtons.mPtrNum];
    while (shownButton != shownButtonsEnd) {
        removeWidget((LayoutWidget*)*shownButton);
        shownButton = &shownButton[1];
    }
    s32 i = 0;
    mShownButtons.mPtrNum = i;
    s32 ptrs2 = (s32)mButtons.mPtrs;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    void** countedButton = mKimoButtons.mPtrs;
    s32 firstKind = -1;
    s32 kind = i;
    mKindNum = i;
    do {
        s32* p2 = &sKimoNumGetters[kind * 2];
        s32 p22 = p2[1];
        s32 v7 = (s32)((u8*)sPlayerMgr2 + (p22 >> 1));
        s32 ownedNum = ((s32 (*)(s32))((p22 & 1) == 0 ? *p2 : field<s32>(field<s32>(v7, 0x0), *p2)))(v7);
        field<u8>(*countedButton, 0x86) = ownedNum;
        if (ownedNum > 0 || sEventMgr->isFlagOn(sKimoFlags[kind])) {
            u8 kindNum = mKindNum;
            if (firstKind == -1) firstKind = kind;
            mKindNum = kindNum + 1;
        }
        kind++;
        countedButton = &countedButton[1];
    } while (kind < 3);
    s32 j = 0;
    s32 v10 = mKindNum - 1;
    sead::Vector3f* positions = mKimoPositions[safeIndex(v10, 3)].mPositions;
    nw::lyt::Pane** kimoPane = mKimoPanes.ptrs();
    void** kimoButton = mKimoButtons.mPtrs;
    do {
        ((KimoSelector*)*kimoButton)->clearNum();
        s32* p4 = &sKimoNumGetters[j * 2];
        s32 p42 = p4[1];
        s32 v13 = (s32)((u8*)sPlayerMgr2 + (p42 >> 1));
        s32 ownedNum2 = ((s32 (*)(s32))((p42 & 1) == 0 ? *p4 : field<s32>(field<s32>(v13, 0x0), *p4)))(v13);
        if (ownedNum2 <= 0 && !sEventMgr->isFlagOn(sKimoFlags[j])) {
            nw::lyt::Pane* p32 = *kimoPane;
            p32->mFlags &= 0xFE;
        } else {
            s32 v16 = i * 3;
            i++;
            nw::lyt::Pane* p33 = *kimoPane;
            copy<3>(&p33->mTranslate, (u8*)positions + v16 * 4);
            p33->mFlags = p33->mFlags & 0xEF | 16;
            nw::lyt::Pane* p34 = *kimoPane;
            p34->mFlags = p34->mFlags & 0xFE | 1;
            Widget* widget = (Widget*)field<s32>(ptrs2, 0x0);
            addWidget(widget);
            s32 ptrNum = mShownButtons.mPtrNum;
            if (ptrNum < mShownButtons.mPtrNumMax) {
                mShownButtons.mPtrs[ptrNum] = widget;
                mShownButtons.mPtrNum++;
            }
        }
        j++;
        kimoPane = &kimoPane[1];
        ptrs2 += 4;
        kimoButton = &kimoButton[1];
    } while (j < 3);
    Widget* widget2 = (Widget*)field<s32>(ptrs2, 0x0);
    addWidget(widget2);
    s32 ptrNum2 = mShownButtons.mPtrNum;
    if (mShownButtons.mPtrNumMax > ptrNum2) {
        mShownButtons.mPtrs[ptrNum2] = widget2;
        mShownButtons.mPtrNum++;
    }
    Widget* widget3 = (Widget*)field<s32>(ptrs2, 0x4);
    addWidget(widget3);
    s32 ptrNum3 = mShownButtons.mPtrNum;
    if (ptrNum3 < mShownButtons.mPtrNumMax) {
        mShownButtons.mPtrs[ptrNum3] = widget3;
        mShownButtons.mPtrNum++;
    }
    s32 k = 0;
    s32 cursor = mCursorPlaces & ~0xCF | 4;
    mCursorPlaces = cursor;
    s32 v24 = (u32)cursor >> 5 & 1;
    if ((s32)((u32)cursor >> 6) == 0) ptrs2 = cursor & 3;
    u8 kindNum2 = mKindNum;
    void** ptrs5 = mShownButtons.mPtrs;
    if ((s32)((u32)cursor >> 6) != 0) ptrs2 = 4;
    if (kindNum2 > 0) {
        do {
            void* ptrs52 = *ptrs5;
            vcall<void>(ptrs52, 0x44, k == ptrs2 ? 1 : 0);
            k++;
            ptrs5 = &ptrs5[1];
        } while (mKindNum > k);
    }
    s32 selectedPlace = (s32)((u32)cursor >> 6) == 1 ? (s32)((u32)(mCursorPlaces << 0x1C) >> 0x1E) : 4;
    s32 m = 0;
    do {
        void* ptrs53 = *ptrs5;
        vcall<void>(ptrs53, 0x44, m == selectedPlace ? 1 : 0);
        m++;
        ptrs5 = &ptrs5[1];
    } while (m < 2);
    updatePrice();
    showMessage(-1);
    mStateMachine.change(cState_SelectWait);
}

// -1: the question; else what is said about this kind of monster part.
void SellKimo::showMessage(s32 kind)
{
    MessageInfo message;
    if ((u32)(kind + 1) < 4 && mMessageText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        message.mIndex = -1;
        sMessageMgr->getMessage(&message, sSellKimoName, sSellKimoTTextPaneNames[kind + 1]);
        if (message.mText) {
            nw::lyt::TextBox* messageText = mMessageText;
            messageText->setString(message.mText, 0, (u32)(message.mSize << 0xF) >> 16);
        }
    }
}

void SellKimo::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updatePrice();
}

void SellKimo::updatePrice()
{
    MessageInfo message;
    s32 ptrNum = mKimoButtons.mPtrNum;
    s32 price = (s16)((s16)field<s8>((u32)ptrNum > 2 ? mKimoButtons.mPtrs[2] : NULL, 0x84) * (s16)(u16)mPricePurple + ((s16)field<s8>((u32)ptrNum > 1 ? mKimoButtons.mPtrs[1] : NULL, 0x84) * (s16)(u16)mPriceYellow + (s16)field<s8>(ptrNum != 0 ? *mKimoButtons.mPtrs : NULL, 0x84) * (s16)(u16)mPriceBlue));
    if (mShownPrice != price && mPriceText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, sSellKimoName, mPriceText->mTextId);
        mPriceWriter->mNumbers[0] = price;
        mPriceWriter->start(&message);
        MessageWriter* priceWriter = mPriceWriter;
        nw::lyt::TextBox* priceText = mPriceText;
        priceWriter->mDrawnLineNum = 0;
        priceWriter->mDrawnPauseNum = 0;
        MessageWriter* priceWriter2 = mPriceWriter;
        priceText->setString(priceWriter2->mText, 0, priceWriter2->mTextSize >> 1);
    }
}

SelectButtonBase* SellKimo::getButtonAtCursor()
{
    s32 index;
    u8 cursorPlaces = mCursorPlaces;
    s32 ptrNum = mShownButtons.mPtrNum;
    if (1 != (s32)(cursorPlaces >> 6)) {
        index = cursorPlaces & 3;
        if ((u32)ptrNum <= (u32)index) return NULL;
    } else {
        index = mKindNum + ((u32)(cursorPlaces << 0x1C) >> 0x1E);
        if ((u32)ptrNum <= (u32)index) return NULL;
    }
    return (SelectButtonBase*)mShownButtons.mPtrs[index];
}

void SellKimo::enterDecideAnim()
{
    SelectButtonBase* selected = mSelected;
    vcall<void>(selected, 0x50);
    SelectButtonBase* prevSelected = mPrevSelected;
    if (prevSelected) vcall<void>(prevSelected, 0x4C);
    mFlags &= ~128;
    if ((s8)mSelected->mTouchArea->mPriority >= 3) return;
    mButtonsOutAnim.mLayout = mLayout;
    mButtonsOutAnim.mIndex = 2;
    mButtonsOutAnim.mMode = 0;
    mButtonsOutAnim.play(1.0f);
}

void SellKimo::enterDecideWait()
{
    for (s32 i = 0; i < 3; i++) {
        ((u32)mKimoButtons.mPtrNum > (u32)i ? (KimoSelector*)mKimoButtons.mPtrs[i] : NULL)->setChoosingNum(true);
    }
}

void SellKimo::enterSelectWait()
{
    for (s32 i = 0; i < 3; i++) {
        ((u32)mKimoButtons.mPtrNum > (u32)i ? (KimoSelector*)mKimoButtons.mPtrs[i] : NULL)->setChoosingNum(false);
    }
    mSelected = getButtonAtCursor();
    mPrevSelected = NULL;
}

void SellKimo::enterSelectChange()
{
    mFlags &= ~128;
    SelectButtonBase* selected = mSelected;
    vcall<void>(selected, 0x48);
    SelectButtonBase* prevSelected = mPrevSelected;
    vcall<void>(prevSelected, 0x4C);
}

// B while a number is being chosen: all three go back to what they were before.
void SellKimo::restoreNums()
{
    for (s32 i = 0; i < 3; i++) {
        ((u32)mKimoButtons.mPtrNum > (u32)i ? (KimoSelector*)mKimoButtons.mPtrs[i] : NULL)->restoreNum();
    }
}

void SellKimo::onHidden()
{
    InOutWidget::onHidden();
    if (mIsCanceled == 1) {
        void** kimoButton = mKimoButtons.mPtrs;
        void** kimoButtonsEnd = &kimoButton[mKimoButtons.mPtrNum];
        while (kimoButton != kimoButtonsEnd) {
            ((KimoSelector*)*kimoButton)->clearNum();
            kimoButton = &kimoButton[1];
        }
    }
    s32 widgetsOffset = mWidgetsOffset;
    s32 widget = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        vcall<void>(widget, 0x34);
        field<u8>(widget, 0xE) = 0;
        field<u8>(widget, 0xD) = 0;
        widget = field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset;
    }
}

SellKimo::SellKimo()
    : LayoutWindow(1)
{
    s32 paneName[7];
    f32 x;
    mStateMachine.mOwner = NULL;
    mKimoPanes.mPtrNum = 0;
    mKimoPanes.mPtrNumMax = 0;
    mKimoPanes.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mKimoPanes)->setBuffer(3, (void*)mKimoPaneBuffer);
    mButtons.mPtrNum = 0;
    mButtons.mPtrNumMax = 0;
    mButtons.mPtrs = NULL;
    mButtons.setBuffer(5, (void*)mButtonBuffer);
    mShownButtons.mPtrNum = 0;
    mShownButtons.mPtrNumMax = 0;
    mShownButtons.mPtrs = NULL;
    mShownButtons.setBuffer(5, (void*)mShownButtonBuffer);
    mKimoButtons.mPtrNum = 0;
    mKimoButtons.mPtrNumMax = 0;
    mKimoButtons.mPtrs = NULL;
    mKimoButtons.setBuffer(3, (void*)mKimoButtonBuffer);
    mButtonsOutAnim.mMode = 0;
    mButtonsOutAnim.mIndex = -1;
    mButtonsOutAnim.mFrame = 0.0f;
    mButtonsOutAnim.mLayout = NULL;
    mMessageAnim.mMode = 0;
    mMessageAnim.mIndex = -1;
    mMessageAnim.mFrame = 0.0f;
    mMessageAnim.mLayout = NULL;
    mSelected = NULL;
    mPrevSelected = NULL;
    mPriceWriter = new MessageWriter(0x400, NULL, false);
    mPriceText = NULL;
    mMessageText = NULL;
    mPriceBlue = 0;
    mPriceYellow = 0;
    mPricePurple = 0;
    mShownPrice = 0;
    mKindNum = 0;
    mCursorPlaces = 0;
    mIsCanceled = false;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_SelectWait, "cState_SelectWait", &SellKimo::enterSelectWait, &SellKimo::executeSelectWait, NULL);
    mStateMachine.registerState(cState_SelectChange, "cState_SelectChange", &SellKimo::enterSelectChange, &SellKimo::executeSelectChange, NULL);
    mStateMachine.registerState(cState_DecideAnim, "cState_DecideAnim", &SellKimo::enterDecideAnim, &SellKimo::executeDecideAnim, NULL);
    mStateMachine.registerState(cState_DecideWait, "cState_DecideWait", &SellKimo::enterDecideWait, &SellKimo::executeDecideWait, NULL);
    mStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &SellKimo::enterBtnIn, &SellKimo::executeBtnIn, NULL);
    SellKimoTextSearcher textSearcher;
    init(sSellKimoName, &textSearcher);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sSellKimoTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mMessageAnim.mLayout = layout;
    mMessageAnim.mIndex = 3;
    mMessageAnim.mMode = 0;
    for (s32 kindIndex = 0; kindIndex != 3; kindIndex++) {
        s32 kindNum = kindIndex + 1;
        KimoPositions* kimoPositions = &mKimoPositions[kindIndex];
        if (kindNum > 0) {
            void* positions = operator new[](kindNum * 0xC, NULL, 4);
            if (positions) {
                kimoPositions->mPositions = (sead::Vector3f*)positions;
                kimoPositions->mNum = kindNum;
            }
        }
        for (s32 j = 0; j < kindNum; j++) {
            new (paneName) sead::FormatFixedSafeString<16>("P_KimoPos%d_%02d", kindNum, j);
            nw::lyt::Pane* pane = layout->findPane(*(sead::SafeString*)paneName);
            if (!pane) {
                KimoPositions* kimoPositions2 = &mKimoPositions[kindIndex];
                sead::Vector3f* vector3f = (u32)kimoPositions2->mNum <= (u32)j ? kimoPositions2->mPositions : &kimoPositions2->mPositions[j];
                if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
                    sZeroVector3.x = 0.0f;
                    sZeroVector3.y = 0.0f;
                    sZeroVector3.z = 0.0f;
                }
                vector3f->x = sZeroVector3.x;
                vector3f->y = sZeroVector3.y;
                vector3f->z = sZeroVector3.z;
            } else {
                KimoPositions* kimoPositions3 = &mKimoPositions[kindIndex];
                sead::Vector3f* vector3f2 = (u32)kimoPositions3->mNum > (u32)j ? &kimoPositions3->mPositions[j] : kimoPositions3->mPositions;
                vector3f2->x = pane->mTranslate.x;
                vector3f2->y = pane->mTranslate.y;
                vector3f2->z = pane->mTranslate.z;
            }
        }
    }
    for (s32 k = 0; k < 3; k++) {
        sead::SafeString* safeString = &sSellKimoTPartsNames[k];
        nw::lyt::Pane* pane2 = layout->findPane(*safeString);
        mKimoPanes.pushBack(pane2);
        KimoSelector* kimoButton = new KimoSelector(layout, *safeString);
        s32 v22 = data_006A66E0;
        s32 v23 = data_006A66E4;
        field<s32>(kimoButton, 0x54) = (s32)this;
        field<s32>(kimoButton, 0x58) = v22;
        field<s32>(kimoButton, 0x5C) = v23;
        field<u8>(field<s32>(kimoButton, 0x14), 0x14) = k;
        s32 ptrNum2 = mButtons.mPtrNum;
        if (ptrNum2 < mButtons.mPtrNumMax) {
            mButtons.mPtrs[ptrNum2] = kimoButton;
            mButtons.mPtrNum++;
        }
        s32 ptrNum3 = mKimoButtons.mPtrNum;
        if (ptrNum3 < mKimoButtons.mPtrNumMax) {
            mKimoButtons.mPtrs[ptrNum3] = kimoButton;
            mKimoButtons.mPtrNum++;
        }
    }
    for (s32 m = 0; m < 2; m++) {
        void* shoulderButton = new ShadowLinkItemButton();
        ((ShadowLinkItemButton*)shoulderButton)->create(layout, sSellKimoTShoulderButtonNames[m], true, (s8)(m + 3));
        if (m == 0) {
            field<s32>(shoulderButton, 0x18) |= 64;
            field<s32>(field<s32>(shoulderButton, 0x14), 0x10) = 2;
        }
        s32 ptrNum4 = mButtons.mPtrNum;
        if (ptrNum4 < mButtons.mPtrNumMax) {
            mButtons.mPtrs[ptrNum4] = shoulderButton;
            mButtons.mPtrNum++;
        }
    }
    nw::lyt::Pane* pane3 = layout->findPane("T_RupeeNum_00");
    if (pane3) {
        s32 runtimeTypeInfo = pane3->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L20E;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane3 = NULL;
L20E:;
    mPriceText = (nw::lyt::TextBox*)pane3;
    nw::lyt::Pane* pane4 = layout->findPane(sSellKimoMessagePaneName);
    if (pane4) {
        s32 runtimeTypeInfo7 = pane4->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sTextBoxTypeInfo) goto L220;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane4 = NULL;
L220:;
    mMessageText = (nw::lyt::TextBox*)pane4;
    addToDrawList(2);
}

void KimoSelector::clearNum()
{
    mNumberWidget->setNumber(0);
    mNum = 0;
}

void SellKimo::startOut()
{
    InOutWidget::startOut();
    giveUpInput();
}
