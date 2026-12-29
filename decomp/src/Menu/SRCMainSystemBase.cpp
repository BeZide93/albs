#include "Menu/SRCMainSystemBase.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkBattleParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "Types.hpp"

void func_00231994();

void SRCMainSystemBase::updateWait()
{
    MessageWriter* messageWriter = mMessageWriter;
    MessageWriter* messageWriter2 = messageWriter;
    s32 v = 0;
    if ((u32)(s32)messageWriter2 != (u32)v) {
        messageWriter2 = (MessageWriter*)mRupeeText;
        v = 0;
        if ((u32)(s32)messageWriter2 != (u32)v) {
            s32 shownRupeeNum = sMenuMgr->mShownRupeeNum;
            messageWriter2 = (MessageWriter*)mShownRupeeNum;
            v = shownRupeeNum;
            if ((u32)(s32)messageWriter2 != (u32)v) {
                mShownRupeeNum = shownRupeeNum;
                messageWriter->mNumbers[0] = shownRupeeNum;
                mMessageWriter->start(mRupeeMessage);
                MessageWriter* messageWriter3 = mMessageWriter;
                GameTextBox* rupeeText = mRupeeText;
                messageWriter3->mDrawnLineNum = 0;
                messageWriter3->mDrawnPauseNum = 0;
                MessageWriter* messageWriter4 = mMessageWriter;
                rupeeText->setString(messageWriter4->mText, 0, messageWriter4->mTextSize >> 1);
                AnimLayout* layout = mLayout;
                layout->mFlags |= 2;
            }
        }
    }
    ShadowLinkEntry* shadowLinkEntry = sShadowLinkMgr->mOpponent;
    if (shadowLinkEntry) {
        ItemIconKind shadowLinkItemIconKind = getShadowLinkItemIconKind(shadowLinkEntry->mItemX);
        mPanel->showItem(4, shadowLinkItemIconKind, shadowLinkEntry->mItemLevelX + 1);
        ItemIconKind shadowLinkItemIconKind2 = getShadowLinkItemIconKind(shadowLinkEntry->mItemY);
        mPanel->showItem(3, shadowLinkItemIconKind2, shadowLinkEntry->mItemLevelY + 1);
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return;
    s32 buttonItem = sPlayerMgr2->getButtonItem(2);
    s32 levelX = sPlayerMgr2->getItemLevel(buttonItem);
    ItemIconKind usableItemIconKind = getUsableItemIconKind((ItemId)buttonItem);
    mPanel->showItem(6, usableItemIconKind, levelX);
    s32 buttonItem3 = sPlayerMgr2->getButtonItem(1);
    s32 levelY = sPlayerMgr2->getItemLevel(buttonItem3);
    ItemIconKind usableItemIconKind3 = getUsableItemIconKind((ItemId)buttonItem3);
    mPanel->showItem(5, usableItemIconKind3, levelY);
}

void SRCMainSystemBase::startIn()
{
    s32 widgetsOffset = mWidgetsOffset;
    s32 widget = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        field<u8>(widget, 0xE) = 1;
        widget = field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset;
    }
    InOutWidget::startIn();
    showOpponent();
    mShownRupeeNum = -1;
    MessageWriter* messageWriter = mMessageWriter;
    if (messageWriter && mRupeeText) {
        s32 shownRupeeNum = sMenuMgr->mShownRupeeNum;
        if (shownRupeeNum != -1) {
            mShownRupeeNum = shownRupeeNum;
            messageWriter->mNumbers[0] = shownRupeeNum;
            mMessageWriter->start(mRupeeMessage);
            MessageWriter* messageWriter2 = mMessageWriter;
            GameTextBox* rupeeText = mRupeeText;
            messageWriter2->mDrawnLineNum = 0;
            messageWriter2->mDrawnPauseNum = 0;
            MessageWriter* messageWriter3 = mMessageWriter;
            rupeeText->setString(messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
        }
    }
    mLoopAnim.play(1.0f);
}

void SRCMainSystemBase::startOut()
{
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        LayoutWidget* layoutWidget = (LayoutWidget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)layoutWidget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        layoutWidget->requestOut();
        next = (sead::ListNode*)field<s32>(layoutWidget, widgetsOffset + 0x4);
    }
    InOutWidget::startOut();
}

void SRCMainSystemBase::showOpponent()
{
    s32 name[3];
    ShadowLinkEntry* shadowLinkEntry = sShadowLinkMgr->mOpponent;
    if (shadowLinkEntry) {
        ((sead::WSafeString*)name)->mStringTop = &shadowLinkEntry->mPlayerName[0];
        field<s32>(((sead::WSafeString*)name), 0x0) = (s32)data_006F599C;
        mPanel->showPlayerName((*(sead::WSafeString*)name));
        mPanel->showUserName(&shadowLinkEntry->mUserName[0]);
        mPanel->showMedalNum((s8)shadowLinkEntry->mMedalNum);
        s32 reward = shadowLinkEntry->getReward();
        mPanel->showReward(reward, 0);
        s8 life = shadowLinkEntry->mLife;
        mPanel->showHearts((s32)(life + ((u32)(life >> 0x1F) >> 0x1E)) >> 2);
        mPanel->showItem(0, cItemIconKind_Sword, shadowLinkEntry->mSwordLevel + 2);
        s8 shieldLevel = shadowLinkEntry->mShieldLevel;
        mPanel->showItem(1, (ItemIconKind)(shieldLevel == 0 ? 32 : 1), shieldLevel + 1);
        mPanel->showItem(2, cItemIconKind_Clothes, shadowLinkEntry->mClothesLevel + 2);
        ItemIconKind shadowLinkItemIconKind = getShadowLinkItemIconKind(shadowLinkEntry->mItemX);
        mPanel->showItem(4, shadowLinkItemIconKind, shadowLinkEntry->mItemLevelX + 1);
        ItemIconKind shadowLinkItemIconKind2 = getShadowLinkItemIconKind(shadowLinkEntry->mItemY);
        mPanel->showItem(3, shadowLinkItemIconKind2, shadowLinkEntry->mItemLevelY + 1);
        bool hasBoots = shadowLinkEntry->mHasBoots;
        bool hasBadgeBee = shadowLinkEntry->mHasBadgeBee;
        mPanel->showPowerUps(hasBadgeBee ? 1 : 0, hasBoots ? 1 : 0, shadowLinkEntry->mHasGanbariPowerUp ? 1 : 0);
        nw::lyt::Pane* powerUpSwordPane = mPowerUpSwordPane;
        if (powerUpSwordPane) {
            u8 flags = powerUpSwordPane->mFlags;
            AnimLayout* layout = mLayout;
            bool hasPowerUpSword = shadowLinkEntry->mHasPowerUpSword;
            s32 isShown = hasPowerUpSword ? 1 : 0;
            s32 wasShown = flags & 1;
            if (wasShown != 0) wasShown = 1;
            if (wasShown != isShown) {
                powerUpSwordPane->mFlags = flags & 0xFE | isShown;
                if (isShown != 0) layout->mFlags |= 2;
            }
        }
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return;
    AnimLayout* layout2 = mLayout;
    s32 swordIndex = sPlayerMgr2->getItemLevel(0) - 2;
    for (s32 i = 0; i < 5; i++) {
        nw::lyt::Pane* pane = layout2->findPane(sSRCMainSystemBaseBPicturePaneNames[i]);
        if (pane) {
            u8 flags2 = pane->mFlags;
            s32 isCurrent = i == swordIndex ? 1 : 0;
            s32 wasCurrent = flags2 & 1;
            if (wasCurrent != 0) wasCurrent = 1;
            if (wasCurrent != isCurrent) {
                pane->mFlags = flags2 & 0xFE | isCurrent;
                if (isCurrent != 0) layout2->mFlags |= 2;
            }
        }
    }
    s32 buttonItem = sPlayerMgr2->getButtonItem(2);
    s32 levelX = sPlayerMgr2->getItemLevel(buttonItem);
    ItemIconKind usableItemIconKind = getUsableItemIconKind((ItemId)buttonItem);
    mPanel->showItem(6, usableItemIconKind, levelX);
    s32 buttonItem3 = sPlayerMgr2->getButtonItem(1);
    s32 levelY = sPlayerMgr2->getItemLevel(buttonItem3);
    ItemIconKind usableItemIconKind3 = getUsableItemIconKind((ItemId)buttonItem3);
    mPanel->showItem(5, usableItemIconKind3, levelY);
}

void SRCMainSystemBase::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

SRCMainSystemBase::SRCMainSystemBase()
    : LayoutWindow(0)
{
    s32 b738[452];
    sead::BufferedSafeString* bufferedSafeString;
    void* levelAnims;
    void* p5;
    s32 k;
    mPanel = new ShadowLinkPanel(sSRCMainSystemBaseBLayoutName);
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    void* message_ = operator new(16);
    if (message_) {
        field<s32>(message_, 0x0) = 0;
        field<s32>(message_, 0x4) = 0;
        field<s32>(message_, 0xC) = -1;
        field<s32>(message_, 0x8) = 0;
    } else {
        message_ = NULL;
    }
    mRupeeMessage = (MessageInfo*)message_;
    mRupeeText = NULL;
    mPowerUpSwordPane = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mHeartOneLineAnim.mMode = 0;
    mHeartOneLineAnim.mIndex = -1;
    mHeartOneLineAnim.mFrame = 0.0f;
    mHeartOneLineAnim.mLayout = NULL;
    mHeartTwoLinesAnim.mMode = 0;
    mHeartTwoLinesAnim.mIndex = -1;
    mHeartTwoLinesAnim.mFrame = 0.0f;
    mHeartTwoLinesAnim.mLayout = NULL;
    mLevelAnimNum = 0;
    mLevelAnims = NULL;
    init(sSRCMainSystemBaseBLayoutName, NULL);
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* pane = layout->findPane("T_Rupee_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L54;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L54:;
    mRupeeText = (GameTextBox*)pane;
    sMessageMgr->getMessage(mRupeeMessage, sSRCMainSystemBaseBLayoutName, (const char*)field<s32>(pane, 0xA8));
    layout->createTracks(9);
    for (s32 i = 0; i < 5; i++) {
        layout->addTrack(i, sSRCMainSystemBaseBAnimNames[i], NULL);
    }
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 4;
    mLoopAnim.mMode = 0;
    mHeartOneLineAnim.mLayout = layout;
    mHeartOneLineAnim.mIndex = 2;
    mHeartOneLineAnim.mMode = 0;
    mHeartTwoLinesAnim.mLayout = layout;
    mHeartTwoLinesAnim.mIndex = 1;
    mHeartTwoLinesAnim.mMode = 0;
    new ((void*)((s32)b738 + 16)) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    field<s32>(b738, 0x6F0) = (s32)&mHeartOneLineAnim;
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)b738 + 16), (void*)&func_00688F10, 0x2C, 0x14);
    s32 j = 0;
L9A:;
    for (;;) {
        bufferedSafeString = (sead::BufferedSafeString*)((s32)b738 + j * 0x2C + 16);
        for (;;) {
            bufferedSafeString->format("L_Heart_%02d", j);
            j++;
            s32 v18 = j;
            if (v18 >= 0x14) break;
            if ((u32)v18 < 0x14) goto L9A;
            bufferedSafeString = (sead::BufferedSafeString*)((s32)b738 + 16);
        }
        field<s32>(b738, 0x0) = (s32)&func_00491188;
        p5 = __aeabi_vec_cctor_nocookie_nodtor((void*)((s32)b738 + 0x380), (void*)((s32)b738 + 16), 0x2C, 0x14, (void*)field<s32>(b738, 0x0));
        field<s32>(b738, 0x8) = (s32)this;
        field<s32>(b738, 0x0) = (s32)p5;
        field<s32>(b738, 0x4) = 1;
        mPanel->createHearts(layout, (LayoutAnim*)field<s32>(b738, 0x6F0), &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(b738, 0x0), field<s32>(b738, 0x4), (LayoutWindow*)field<s32>(b738, 0x8));
        __aeabi_vec_dtor((void*)((s32)b738 + 0x380), (void*)&func_00491254, 0x2C, 0x14);
        __aeabi_vec_dtor((void*)((s32)b738 + 16), (void*)&func_00491254, 0x2C, 0x14);
        mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
        field<s32>(b738, 0x0) = (s32)this;
        mPanel->createItemIcons(layout, 7, &sSRCMainSystemBaseBPartsNames[0], (LayoutWindow*)field<s32>(b738, 0x0));
        levelAnims = operator new[](0x30, NULL, 4);
        if (levelAnims) {
        LD2:;
            __aeabi_vec_ctor_nocookie_nodtor(levelAnims, (void*)&func_00231994, 0xC, 4);
            if (levelAnims) {
                mLevelAnims = (LayoutAnim*)levelAnims;
                mLevelAnimNum = 4;
            }
        }
        k = 0;
    LDC:;
        do {
            layout->addTrack(k + 5, sSRCMainSystemBaseBLevelAnimNames[k], NULL);
            LayoutAnim* layoutAnim = (u32)mLevelAnimNum > (u32)k ? &mLevelAnims[k] : mLevelAnims;
            s32 rankAnim = (s32)b738 + (safeIndex(k, 4) << 2) + 16;
            layoutAnim->mMode = 0;
            layoutAnim->mLayout = layout;
            layoutAnim->mIndex = k + 5;
            s32 levelAnimNum = mLevelAnimNum;
            s32* p10 = &mLevelAnimNum;
            s32 v33 = levelAnimNum;
            s32 v34 = k;
            if ((u32)v33 > (u32)v34) {
                levelAnimNum = p10[1];
                p10 = (s32*)(k * 3);
            }
            k++;
            field<s32>(rankAnim, 0x0) = (u32)v33 > (u32)v34 ? levelAnimNum + ((s32)p10 << 2) : p10[1];
        } while (k < 4);
        field<s32>(b738, 0x0) = field<s32>(b738, 0x1C);
        mPanel->setRankAnims((LayoutAnim*)field<s32>(b738, 0x10), (LayoutAnim*)field<s32>(b738, 0x14), (LayoutAnim*)field<s32>(b738, 0x18), (LayoutAnim*)field<s32>(b738, 0x0));
        field<s32>(b738, 0x10) = 0;
        field<s32>(b738, 0x14) = 0;
        field<s32>(b738, 0x18) = 0;
        ((sead::PtrArrayImpl*)((s32)b738 + 16))->setBuffer(3, (void*)((s32)b738 + 0x1C));
        field<s32>(b738, 0x28) = 0;
        field<s32>(b738, 0x2C) = 0;
        field<s32>(b738, 0x30) = 0;
        ((sead::PtrArrayImpl*)((s32)b738 + 0x28))->setBuffer(3, (void*)((s32)b738 + 0x34));
        for (s32 m = 0; m < 3; m++) {
            sead::SafeString* safeString = &sSRCMainSystemBaseBItemPicturePaneNames[m];
            if (field<s32>(b738, 0x10) < field<s32>(b738, 0x14)) {
                field<s32>(field<s32>(b738, 0x18), field<s32>(b738, 0x10) * 4) = (s32)safeString;
                field<s32>(b738, 0x10)++;
            }
            s32 v38 = field<s32>(b738, 0x28);
            sead::SafeString* safeString2 = &sSRCMainSystemBaseBPaneNames[m];
            if (v38 < field<s32>(b738, 0x2C)) {
                field<s32>(field<s32>(b738, 0x30), v38 * 4) = (s32)safeString2;
                field<s32>(b738, 0x28)++;
            }
        }
        mPanel->setPowerUpPanes(layout, (sead::PtrArrayImpl*)((s32)b738 + 16), (sead::PtrArrayImpl*)((s32)b738 + 0x28));
        new ((void*)((s32)b738 + 0x6F8)) sead::SafeString("P_PowerUpSword_00");
        mPowerUpSwordPane = layout->findPane(*(sead::SafeString*)((s32)b738 + 0x6F8));
        nw::lyt::Pane* pane2 = layout->findPane("P_Xbtn_00");
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (pane2 && sPlayerMgr2) {
            s32 itemLevel = sPlayerMgr2->getItemLevel(0x27);
            u8 flags = pane2->mFlags;
            if (itemLevel != 0) itemLevel = 1;
            pane2->mFlags = itemLevel | flags & 0xFE;
        }
        return;
    }
    field<s32>(b738, 0x0) = (s32)&func_00491188;
    p5 = __aeabi_vec_cctor_nocookie_nodtor((void*)((s32)b738 + 0x380), (void*)((s32)b738 + 16), 0x2C, 0x14, (void*)field<s32>(b738, 0x0));
    field<s32>(b738, 0x8) = (s32)this;
    field<s32>(b738, 0x0) = (s32)p5;
    field<s32>(b738, 0x4) = 1;
    mPanel->createHearts(layout, (LayoutAnim*)field<s32>(b738, 0x6F0), &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(b738, 0x0), field<s32>(b738, 0x4), (LayoutWindow*)field<s32>(b738, 0x8));
    __aeabi_vec_dtor((void*)((s32)b738 + 0x380), (void*)&func_00491254, 0x2C, 0x14);
    __aeabi_vec_dtor((void*)((s32)b738 + 16), (void*)&func_00491254, 0x2C, 0x14);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    field<s32>(b738, 0x0) = (s32)this;
    mPanel->createItemIcons(layout, 7, &sSRCMainSystemBaseBPartsNames[0], (LayoutWindow*)field<s32>(b738, 0x0));
    levelAnims = operator new[](0x30, NULL, 4);
    if (levelAnims) goto LD2;
    k = 0;
    goto LDC;
}
