#include "Menu/SRCResultTimeUpParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCResultGauge.hpp"
#include "Menu/SRCResultTimeUp.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkRewardRank.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "Types.hpp"

void SRCResultGauge::setUp(AnimLayout* layout, sead::PtrArrayImpl* anims, nw::lyt::Pane* textPane, MessageWriter* writer)
{
    if (&mAnims != anims) {
        s32 ptrNumMax = mAnims.mPtrNumMax;
        s32 ptrNum = anims->mPtrNum;
        if (ptrNumMax >= ptrNum) ptrNumMax = ptrNum;
        mAnims.mPtrNum = ptrNumMax;
        memcpy(mAnims.mPtrs, anims->mPtrs, ptrNumMax << 2);
    }
    s32 buffer0 = field<s32>(anims, 0xC);
    s32 buffer1 = field<s32>(anims, 0x10);
    nw::lyt::Pane* pane = textPane;
    s32 v5 = 0;
    if ((u32)(s32)pane != (u32)v5) {
        pane = (nw::lyt::Pane*)layout;
        v5 = 0;
    }
    mAnimBuffer[0] = (LayoutAnim*)buffer0;
    mAnimBuffer[1] = (LayoutAnim*)buffer1;
    mMessageWriter = writer;
    mTextPane = textPane;
    if ((u32)(s32)pane != (u32)v5 && field<s32>(textPane, 0xA8) != 0) {
        sMessageMgr->getMessage(mMessageInfo, layout->mLayout->mName, (const char*)field<s32>(mTextPane, 0xA8));
        if (!mMessageInfo->mText) mTextPane = NULL;
    }
    void* firstAnim = (void*)mAnims.mPtrNum;
    void* p = firstAnim;
    if (p) firstAnim = *mAnims.mPtrs;
    if (!p) firstAnim = NULL;
    ((LayoutAnim*)firstAnim)->setRate(0.0f);
}

void SRCResultTimeUp::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void SRCResultTimeUp::startWait()
{
    LayoutWidget::startWait();
    SRCResultGauge* playerGauge = mPlayerGauge;
    playerGauge->mFlags |= 1;
    SRCResultGauge* shadowLinkGauge = mShadowLinkGauge;
    shadowLinkGauge->mFlags |= 1;
}

void SRCResultTimeUp::startIn()
{
    InOutWidget::startIn();
    f32 layout = flt((s32)mLayout);
    s32 rewardAnim = getShadowLinkRewardRank(sShadowLinkMgr->getBattleReward()) + 7;
    (f32&)mRewardAnim.mLayout = layout;
    mRewardAnim.mIndex = rewardAnim;
    mRewardAnim.mMode = 0;
    mRewardAnim.play(1.0f);
    s32 widgetsOffset = mWidgetsOffset;
    s32 child = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (child != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        field<u8>(child, 0xE) = 1;
        child = field<s32>(child, widgetsOffset + 0x4) - widgetsOffset;
    }
    SRCResultGauge* playerGauge = mPlayerGauge;
    playerGauge->mFlags &= ~1;
    SRCResultGauge* shadowLinkGauge = mShadowLinkGauge;
    shadowLinkGauge->mFlags &= ~1;
    mStateMachine.change(cState_CountWait);
    mLevelAnim.setFrame((f32)(u32)(sPlayerMgr->getItemLevel(0x1F) - 2));
}

void SRCResultTimeUp::setOpponent(bool isShadowLink)
{
    nw::lyt::Pane* jiisanIcon = mJiisanIcon;
    AnimLayout* layout = mLayout;
    if (jiisanIcon) {
        u8 flags = jiisanIcon->mFlags;
        s32 v = flags & 1;
        if (v != 0) v = 1;
        if (v != (isShadowLink ^ 1)) {
            jiisanIcon->mFlags = flags & 0xFE | isShadowLink ^ 1;
            if ((isShadowLink ^ 1) != 0) layout->mFlags |= 2;
        }
    }
    nw::lyt::Pane* shadowLinkIcon = mShadowLinkIcon;
    AnimLayout* layout2 = mLayout;
    if (shadowLinkIcon) {
        u8 flags2 = shadowLinkIcon->mFlags;
        s32 v2 = flags2 & 1;
        if (v2 != 0) v2 = 1;
        if (v2 != isShadowLink) {
            shadowLinkIcon->mFlags = flags2 & 0xFE | isShadowLink;
            if (isShadowLink) layout2->mFlags |= 2;
        }
    }
}

void SRCResultTimeUp::executeFinish()
{
    if ((s32)mStateMachine.mTimer < 0x5A) return;
    requestOut();
}

void SRCResultTimeUp::startOut()
{
    InOutWidget::startOut();
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        LayoutWidget* layoutWidget = (LayoutWidget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)layoutWidget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        layoutWidget->requestOut();
        next = (sead::ListNode*)field<s32>(layoutWidget, widgetsOffset + 0x4);
    }
}

void SRCResultTimeUp::executeCountWait()
{
    if ((s32)mStateMachine.mTimer >= 0x3C) {
        sSRCResultGaugeSpeed = 0.0f;
        s32 playerDamage = sShadowLinkMgr->getPlayerDamage();
        mPlayerGauge->start(playerDamage);
        s32 shadowLinkDamage = sShadowLinkMgr->getShadowLinkDamage();
        mShadowLinkGauge->start(shadowLinkDamage);
        mStateMachine.change(cState_Count);
    }
}

SRCResultTimeUp::SRCResultTimeUp()
    : LayoutWindow(0), mMessageWriter(new MessageWriter(0x400, NULL, false))
{
    s32 animArray[5];
    sead::PtrArrayImpl& anims = *(sead::PtrArrayImpl*)animArray;
    s32* b74 = &animArray[3];
    sead::PtrArrayImpl gauges;
    s32 b60[2];
    mStateMachine.mOwner = NULL;
    mRewardAnim.mMode = 0;
    mRewardAnim.mIndex = -1;
    mRewardAnim.mFrame = 0.0f;
    mRewardAnim.mLayout = NULL;
    mLevelAnim.mMode = 0;
    mLevelAnim.mIndex = -1;
    mLevelAnim.mFrame = 0.0f;
    mLevelAnim.mLayout = NULL;
    mPlayerGauge = new SRCResultGauge();
    mShadowLinkGauge = new SRCResultGauge();
    mJiisanIcon = NULL;
    mShadowLinkIcon = NULL;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_CountWait, "cState_CountWait", NULL, &SRCResultTimeUp::executeCountWait, NULL);
    mStateMachine.registerState(cState_Count, "cState_Count", NULL, &SRCResultTimeUp::executeCount, NULL);
    mStateMachine.registerState(cState_Finish, "cState_Finish", NULL, &SRCResultTimeUp::executeFinish, NULL);
    init(sSRCResultTimeUpLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xB);
    for (s32 i = 0; i < 7; i++) {
        sead::SafeString* groupName = &sSRCResultTimeUpTPaneNames[i];
        nw::lyt::Group* group = NULL;
        if (*groupName->mStringTop != 0) {
            GameLayout* layout2 = layout->mLayout;
            const char* p5 = groupName->cstr();
            group = layout2->mGroupContainer->findGroupByName(p5);
        }
        layout->addTrack(i, sSRCResultTimeUpTAnimNames[i], group);
    }
    mInLayout = layout;
    mInAnim = 4;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 5;
    mOutMode = 0;
    mLevelAnim.mLayout = layout;
    mLevelAnim.mIndex = 6;
    mLevelAnim.mMode = 0;
    for (s32 rank = 0; rank < 4; rank++) {
        layout->addTrack(rank + 7, sSRCResultTimeUpTLevelAnimNames[rank], NULL);
    }
    s32 j = 0;
    gauges.mPtrNum = 0;
    gauges.mPtrNumMax = 0;
    gauges.mPtrs = NULL;
    gauges.setBuffer(2, b60);
    SRCResultGauge* playerGauge = mPlayerGauge;
    if (gauges.mPtrNum < gauges.mPtrNumMax) {
        gauges.mPtrs[gauges.mPtrNum] = playerGauge;
        gauges.mPtrNum++;
    }
    SRCResultGauge* shadowLinkGauge = mShadowLinkGauge;
    if (gauges.mPtrNum < gauges.mPtrNumMax) {
        gauges.mPtrs[gauges.mPtrNum] = shadowLinkGauge;
        gauges.mPtrNum++;
    }
    void** ptrs = gauges.mPtrs;
    sead::SafeString* textPaneName = &sSRCResultTimeUpTTextPaneNames[0];
    void** gaugesEnd = &gauges.mPtrs[gauges.mPtrNum];
    while (ptrs != gaugesEnd) {
        anims.mPtrNum = 0;
        anims.mPtrNumMax = 0;
        anims.mPtrs = NULL;
        anims.setBuffer(2, b74);
        s32 ptrNumMax = anims.mPtrNumMax;
        s32 k = 0;
        if (ptrNumMax > 0) {
            do {
                LayoutAnim* layoutAnim = &mGaugeAnims[j];
                if (anims.mPtrNum < anims.mPtrNumMax) {
                    anims.mPtrs[anims.mPtrNum] = layoutAnim;
                    anims.mPtrNum++;
                }
                k++;
                LayoutAnim* layoutAnim2 = &mGaugeAnims[j];
                layoutAnim2->mLayout = layout;
                layoutAnim2->mIndex = j;
                j++;
                layoutAnim2->mMode = 0;
            } while (k < ptrNumMax);
        }
        nw::lyt::Pane* pane = layout->findPane(*textPaneName);
        if (pane) {
            s32 typeInfo = pane->getRuntimeTypeInfo();
            do {
                if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L1BF;
                typeInfo = field<s32>(typeInfo, 0x0);
            } while (typeInfo != 0);
        }
        pane = NULL;
    L1BF:;
        ((SRCResultGauge*)*ptrs)->setUp(layout, &anims, pane, mMessageWriter);
        addWidget((Widget*)*ptrs);
        ptrs = &ptrs[1];
        textPaneName = (sead::SafeString*)((u8*)textPaneName + 0x8);
    }
    mJiisanIcon = layout->findPane("P_JiisanIcon_00");
    mShadowLinkIcon = layout->findPane("P_SLinkIcon_00");
    addToDrawList(2);
}

s32 ShadowLinkMgr::getBattleReward()
{
    ShadowLinkBattle* battle = mBattle;
    if (battle) battle = (ShadowLinkBattle*)battle->mReward;
    return (s32)battle;
}

s32 ShadowLinkMgr::getPlayerDamage()
{
    ShadowLinkBattle* battle = mBattle;
    if (battle) battle = (ShadowLinkBattle*)battle->mPlayerDamage;
    return (s32)battle;
}

s32 ShadowLinkMgr::getShadowLinkDamage()
{
    ShadowLinkBattle* battle = mBattle;
    if (battle) battle = (ShadowLinkBattle*)battle->mShadowLinkDamage;
    return (s32)battle;
}
