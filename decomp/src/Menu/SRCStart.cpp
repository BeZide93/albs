#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SRCStart.hpp"
#include "Menu/ShadowLinkPanel.hpp"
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
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

void func_00231994();

void SRCStart::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void SRCStart::startIn()
{
    InOutWidget::startIn();
    showOpponent();
    mLoopAnim.play(1.0f);
    mStateMachine.change(cState_Wait);
}

void SRCStart::executeInInfo()
{
    if (!mInfoAnim.isPlaying()) mStateMachine.change(cState_InfoWait);
}

void SRCStart::executeInfoWait()
{

}

void SRCStart::enterInInfo()
{
    mInfoAnim.play(1.0f);
}

void SRCStart::startInfo()
{
    mStateMachine.change(cState_InInfo);
}

void SRCStart::showOpponent()
{
    s32 name[3];
    ShadowLinkEntry* shadowLinkEntry = sShadowLinkMgr->mOpponent;
    if (shadowLinkEntry) {
        ((sead::WSafeString*)name)->mStringTop = &shadowLinkEntry->mPlayerName[0];
        field<s32>(((sead::WSafeString*)name), 0x0) = (s32)data_006F599C;
        mPanel->showPlayerName((*(sead::WSafeString*)name));
        mPanel->showMedalNum((s8)shadowLinkEntry->mMedalNum);
        mPanel->showUserName(&shadowLinkEntry->mUserName[0]);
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
}

void SRCStart::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

void SRCStart::executeWait()
{

}

SRCStart::SRCStart()
    : LayoutWindow(0)
{
    s32 b738[452];
    sead::BufferedSafeString* bufferedSafeString;
    void* levelAnims;
    s32 k;
    mStateMachine.mOwner = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mInfoAnim.mMode = 0;
    mInfoAnim.mIndex = -1;
    mInfoAnim.mFrame = 0.0f;
    mInfoAnim.mLayout = NULL;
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
    mPanel = new ShadowLinkPanel(sSRCStartTLayoutName);
    mPowerUpSwordPane = NULL;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &SRCStart::executeWait, NULL);
    mStateMachine.registerState(cState_InInfo, "cState_InInfo", &SRCStart::enterInInfo, &SRCStart::executeInInfo, NULL);
    mStateMachine.registerState(cState_InfoWait, "cState_InfoWait", NULL, &SRCStart::executeInfoWait, NULL);
    init(sSRCStartTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xA);
    for (s32 i = 0; i < 6; i++) {
        layout->addTrack(i, sSRCStartTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 3;
    mLoopAnim.mMode = 0;
    mInfoAnim.mLayout = layout;
    mInfoAnim.mIndex = 2;
    mInfoAnim.mMode = 0;
    mInfoAnim.showFirstFrame();
    mHeartOneLineAnim.mLayout = layout;
    mHeartOneLineAnim.mIndex = 4;
    mHeartOneLineAnim.mMode = 0;
    mHeartTwoLinesAnim.mLayout = layout;
    mHeartTwoLinesAnim.mIndex = 5;
    mHeartTwoLinesAnim.mMode = 0;
    new ((void*)((s32)b738 + 16)) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)b738 + 16), (void*)&func_00688F10, 0x2C, 0x14);
    s32 j = 0;
L16A:;
    for (;;) {
        bufferedSafeString = (sead::BufferedSafeString*)((s32)b738 + j * 0x2C + 16);
        for (;;) {
            bufferedSafeString->format("P_Heart_%02d", j);
            j++;
            s32 v19 = j;
            if (v19 >= 0x14) break;
            if ((u32)v19 < 0x14) goto L16A;
            bufferedSafeString = (sead::BufferedSafeString*)((s32)b738 + 16);
        }
        field<s32>(b738, 0x0) = (s32)&func_00491188;
        field<s32>(b738, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)b738 + 0x380), (void*)((s32)b738 + 16), 0x2C, 0x14, (void*)field<s32>(b738, 0x0));
        field<s32>(b738, 0x4) = 0;
        field<s32>(b738, 0x8) = 0;
        mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(b738, 0x0), field<s32>(b738, 0x4), (LayoutWindow*)field<s32>(b738, 0x8));
        __aeabi_vec_dtor((void*)((s32)b738 + 0x380), (void*)&func_00491254, 0x2C, 0x14);
        __aeabi_vec_dtor((void*)((s32)b738 + 16), (void*)&func_00491254, 0x2C, 0x14);
        mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
        field<s32>(b738, 0x0) = (s32)this;
        mPanel->createItemIcons(layout, 5, &sSRCStartTPartsNames[0], (LayoutWindow*)field<s32>(b738, 0x0));
        levelAnims = operator new[](0x30, NULL, 4);
        if (levelAnims) {
        L1A2:;
            __aeabi_vec_ctor_nocookie_nodtor(levelAnims, (void*)&func_00231994, 0xC, 4);
            if (levelAnims) {
                mLevelAnims = (LayoutAnim*)levelAnims;
                mLevelAnimNum = 4;
            }
        }
        k = 0;
    L1AC:;
        do {
            layout->addTrack(k + 6, sSRCStartTLevelAnimNames[k], NULL);
            LayoutAnim* layoutAnim = (u32)mLevelAnimNum > (u32)k ? &mLevelAnims[k] : mLevelAnims;
            s32 rankAnim = (s32)b738 + (safeIndex(k, 4) << 2) + 16;
            layoutAnim->mMode = 0;
            layoutAnim->mLayout = layout;
            layoutAnim->mIndex = k + 6;
            s32 levelAnimNum = mLevelAnimNum;
            s32* p7 = &mLevelAnimNum;
            s32 v34 = levelAnimNum;
            s32 v35 = k;
            if ((u32)v34 > (u32)v35) {
                levelAnimNum = p7[1];
                p7 = (s32*)(k * 3);
            }
            k++;
            field<s32>(rankAnim, 0x0) = (u32)v34 > (u32)v35 ? levelAnimNum + ((s32)p7 << 2) : p7[1];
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
            s32 v39 = field<s32>(b738, 0x10);
            sead::SafeString* safeString = &sSRCStartTPicturePaneNames[m];
            if (v39 < field<s32>(b738, 0x14)) {
                field<s32>(field<s32>(b738, 0x18), v39 * 4) = (s32)safeString;
                field<s32>(b738, 0x10)++;
            }
            s32 v40 = field<s32>(b738, 0x28);
            sead::SafeString* safeString2 = &sSRCStartTPaneNames[m];
            if (v40 < field<s32>(b738, 0x2C)) {
                field<s32>(field<s32>(b738, 0x30), v40 * 4) = (s32)safeString2;
                field<s32>(b738, 0x28)++;
            }
        }
        mPanel->setPowerUpPanes(layout, (sead::PtrArrayImpl*)((s32)b738 + 16), (sead::PtrArrayImpl*)((s32)b738 + 0x28));
        mPowerUpSwordPane = layout->findPane("P_PowerUpSword_00");
        return;
    }
    field<s32>(b738, 0x0) = (s32)&func_00491188;
    field<s32>(b738, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)b738 + 0x380), (void*)((s32)b738 + 16), 0x2C, 0x14, (void*)field<s32>(b738, 0x0));
    field<s32>(b738, 0x4) = 0;
    field<s32>(b738, 0x8) = 0;
    mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(b738, 0x0), field<s32>(b738, 0x4), (LayoutWindow*)field<s32>(b738, 0x8));
    __aeabi_vec_dtor((void*)((s32)b738 + 0x380), (void*)&func_00491254, 0x2C, 0x14);
    __aeabi_vec_dtor((void*)((s32)b738 + 16), (void*)&func_00491254, 0x2C, 0x14);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    field<s32>(b738, 0x0) = (s32)this;
    mPanel->createItemIcons(layout, 5, &sSRCStartTPartsNames[0], (LayoutWindow*)field<s32>(b738, 0x0));
    levelAnims = operator new[](0x30, NULL, 4);
    if (levelAnims) goto L1A2;
    k = 0;
    goto L1AC;
}
