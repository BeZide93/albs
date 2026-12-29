#include "Menu/SRCShadowLinkInfo.hpp"

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Minigame/ShadowLinkBattleParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

void func_00231994();

void SRCShadowLinkInfo::startWait()
{
    LayoutWidget::startWait();
    mLoopAnim.play(1.0f);
}

void SRCShadowLinkInfo::startIn()
{
    s32 name[3];
    InOutWidget::startIn();
    ShadowLinkEntry* shadowLinkEntry = sShadowLinkMgr->mOpponent;
    if (shadowLinkEntry) {
        ((sead::WSafeString*)name)->mStringTop = &shadowLinkEntry->mPlayerName[0];
        field<s32>(((sead::WSafeString*)name), 0x0) = (s32)data_006F599C;
        mPanel->showPlayerName((*(sead::WSafeString*)name));
        mPanel->showUserName(&shadowLinkEntry->mUserName[0]);
        s32 reward = shadowLinkEntry->getReward();
        mPanel->showReward(reward, 0);
        mPanel->showMedalNum((s8)shadowLinkEntry->mMedalNum);
    }
    u16* flags = &sMenuMgr->mFlags;
    *flags &= ~0x218;
}

void SRCShadowLinkInfo::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

SRCShadowLinkInfo::SRCShadowLinkInfo()
    : LayoutWindow(0)
{
    s32 b40[2];
    s32 b38[5];
    mPanel = new ShadowLinkPanel(sSRCShadowLinkInfoBLayoutName);
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mLevelAnimNum = 0;
    mLevelAnims = NULL;
    sAreTextCommandsDynamic = true;
    init(sSRCShadowLinkInfoBLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(7);
    for (s32 i = 0; i < 3; i++) {
        layout->addTrack(i, sSRCShadowLinkInfoBAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 2;
    mLoopAnim.mMode = 0;
    new (b38) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    void* levelAnims = operator new[](0x30, NULL, 4);
    if (levelAnims) {
        __aeabi_vec_ctor_nocookie_nodtor(levelAnims, (void*)&func_00231994, 0xC, 4);
        if (levelAnims) {
            mLevelAnims = (LayoutAnim*)levelAnims;
            mLevelAnimNum = 4;
        }
    }
    s32 j = 0;
    do {
        layout->addTrack(j + 3, sSRCShadowLinkInfoBLevelAnimNames[j], NULL);
        LayoutAnim* layoutAnim = (u32)mLevelAnimNum > (u32)j ? &mLevelAnims[j] : mLevelAnims;
        s32 rankAnim = (s32)b38 + (safeIndex(j, 4) << 2);
        layoutAnim->mMode = 0;
        layoutAnim->mLayout = layout;
        layoutAnim->mIndex = j + 3;
        s32 levelAnimNum = mLevelAnimNum;
        s32* p4 = &mLevelAnimNum;
        s32 v21 = levelAnimNum;
        s32 v22 = j;
        if ((u32)v21 > (u32)v22) {
            levelAnimNum = p4[1];
            p4 = (s32*)(j * 3);
        }
        j++;
        field<s32>(rankAnim, 0x0) = (u32)v21 > (u32)v22 ? levelAnimNum + ((s32)p4 << 2) : p4[1];
    } while (j < 4);
    field<s32>(b40, 0x0) = field<s32>(b38, 0xC);
    mPanel->setRankAnims((LayoutAnim*)field<s32>(b38, 0x0), (LayoutAnim*)field<s32>(b38, 0x4), (LayoutAnim*)field<s32>(b38, 0x8), (LayoutAnim*)field<s32>(b40, 0x0));
    mPriority = 64;
    addToDrawList(4);
    sAreTextCommandsDynamic = false;
}
