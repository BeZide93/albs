#include "Hud/MainGameSceneParts.hpp"

#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Hud/DoButton.hpp"
#include "Hud/HangonGauge.hpp"
#include "Hud/HeartEffect.hpp"
#include "Hud/KeyIcon.hpp"
#include "Hud/KeyIconKind.hpp"
#include "Hud/LifeGauge.hpp"
#include "Hud/MainGameScene.hpp"
#include "Hud/PlayerLifeGauge.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006D78CC[];
extern u8 data_006DD634[];

void DoButton::startPositionDecide()
{
    if ((mButtonFlags & 2) != 0) {
        mPositionAnim.stop();
        mPositionAnim.mLayout = mLayout;
        mPositionAnim.mIndex = 4;
        mPositionAnim.mMode = 0;
        mPositionAnim.play(1.0f);
        mButtonFlags &= ~2;
    }
}

void DoButton::startPositionIn()
{
    if ((mButtonFlags & 2) == 0) {
        mPositionAnim.stop();
        mPositionAnim.mLayout = mLayout;
        mPositionAnim.mIndex = 3;
        mPositionAnim.mMode = 0;
        mPositionAnim.play(1.0f);
        mButtonFlags |= 2;
    }
}

void HangonGauge::setVisible(s32 isVisible)
{
    AnimLayout* layout = mLayout;
    if (layout) {
        nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
        if (rootPane) {
            u8 flags = rootPane->mFlags;
            s32 v = flags & 1;
            if (v != 0) v = 1;
            if (v != isVisible) {
                rootPane->mFlags = flags & 0xFE | isVisible;
                if (isVisible != 0) layout->mFlags |= 2;
            }
        }
    }
}

void LifeGauge::setLayout(AnimLayout* layout, s16 anim)
{
    if (layout) {
        mPositionAnim.mLayout = layout;
        mPositionAnim.mIndex = anim;
        mPositionAnim.mMode = 0;
    }
}

void MainGameScene::updateWait()
{
    DoButton* doButton;
    if (mGaugeStep == -1) {
        updateKeys();
        u8 gaugeFlags = mGaugeFlags;
        if (gaugeFlags << 0x1B < 0) {
            doButton = mDoButton;
            if ((mGaugeFlags & 1) != 0) goto L20;
        } else if ((gaugeFlags & 4) != 0) {
            if ((gaugeFlags & 8) == 0) {
                doButton = mDoButton;
                if ((mGaugeFlags & 1) != 0) goto L20;
            } else {
                bool isAppearing = mGaugeAnim.isPlaying();
                if (isAppearing) {
                    doButton = mDoButton;
                    if ((mGaugeFlags & 1) != 0) goto L20;
                } else {
                    mGaugeFlags = mGaugeFlags & ~8 | 16;
                    doButton = mDoButton;
                    if ((mGaugeFlags & 1) != 0) goto L20;
                }
            }
        } else {
            doButton = mDoButton;
            if ((mGaugeFlags & 1) != 0) goto L20;
        }
        doButton->startPositionDecide();
        goto L26;
    L20:;
        doButton->startPositionIn();
    L26:;
        s32 isGuideOpen = 0;
        GuideWindow* guideWindow = sMenuMgr->mGuideWindow;
        if (guideWindow) {
            s8 state = guideWindow->mState;
            if (state == 1) {
                if ((u8)guideWindow->mNextState != 1) goto L39;
            } else if (state != 3 || (u8)guideWindow->mNextState != 3) {
                goto L39;
            }
            isGuideOpen = 1;
            goto L3A;
        L39:;
            isGuideOpen = 0;
        }
    L3A:;
        if (isGuideOpen != (s32)((u32)(mGaugeFlags & 32) >> 5)) {
            bool isMoving = mUpDownAnim.isPlaying();
            if (!isMoving) {
                mUpDownAnim.mLayout = mLayout;
                mUpDownAnim.mIndex = isGuideOpen != 0 ? 2 : 3;
                mUpDownAnim.mMode = 0;
                mUpDownAnim.play(1.0f);
            } else {
                mUpDownAnim.setRate(-mUpDownAnim.getRate());
            }
            mGaugeFlags ^= 32;
            DoButton* doButton2 = mDoButton;
            u8 buttonFlags = doButton2->mButtonFlags;
            doButton2->mButtonFlags = isGuideOpen != 0 ? buttonFlags | 4 : buttonFlags & ~4;
        }
    } else {
        updateGaugePowerUp();
    }
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
}

void MainGameScene::startIn()
{
    s32 newFlags;
    InOutWidget::startIn();
    reset();
    mGaugeStep = 0xFF;
    mDoButton->mNextState = 1;
    StageLocation* stageLocation = &sStageMgr->mLocation;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2 || sPlayerMgr2->getItemLevel(0x26) == 0) {
        mGauge = mGauges.mPtrNum != 0 ? (HangonGauge*)*mGauges.mPtrs : NULL;
        newFlags = mGaugeFlags & ~128;
    } else {
        u8 gaugeFlags = mGaugeFlags;
        void* largeGauge = (u32)mGauges.mPtrNum > 1 ? mGauges.mPtrs[1] : NULL;
        mGauge = (HangonGauge*)largeGauge;
        if ((s32)(gaugeFlags >> 7) != 0) goto L2F;
        field<u8>(largeGauge, 0xEA) = 1;
        mGaugeStep = 0;
        newFlags = mGaugeFlags | 128;
    }
    mGaugeFlags = newFlags;
L2F:;
    addWidget(mGauge);
    mGauge->mNextState = 1;
    s32 i = 0;
    do {
        KeyIcon* keys = mKeys[i];
        i++;
        keys->mNextState = 1;
    } while (i != 5);
    mHeartEffects[0].mNextState = 1;
    mHeartEffects[1].mNextState = 1;
    mHeartEffects[2].mNextState = 1;
    s32 isVisible = 1;
    mLifeGauge->mNextState = 1;
    Course course = stageLocation->mCourse;
    if (course == cCourse_FieldLight) {
        if (stageLocation->mStage != 0x2A) goto L50;
    } else if (course != cCourse_CaveDark || stageLocation->mStage != 9) {
        goto L50;
    }
    isVisible = 0;
L50:;
    mGauge->setVisible(isVisible);
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* positionPane = mPositionPane;
    if (positionPane) {
        u8 flags = positionPane->mFlags;
        s32 wasVisible = flags & 1;
        if (wasVisible != 0) wasVisible = 1;
        if (wasVisible != isVisible) {
            positionPane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) layout->mFlags |= 2;
        }
    }
}

void MainGameScene::reset()
{
    s32 newFlags;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    mGaugeFlags &= ~32;
    s32 lifeMax = sPlayerMgr2->getLifeMax();
    if ((u32)lifeMax <= 0x28) {
        mGaugeFlags &= ~16;
        mGaugeAnim.mLayout = mLayout;
        mGaugeAnim.mIndex = 0;
        mGaugeAnim.mMode = 0;
        EventMgr* sEventMgr2 = sEventMgr;
        if (!sEventMgr2 || !sEventMgr2->isFlagOn(0xEC)) {
            mGaugeAnim.showFirstFrame();
            newFlags = mGaugeFlags & ~6;
        } else {
            mGaugeAnim.showLastFrame();
            newFlags = mGaugeFlags | 4;
        }
        mGaugeFlags = newFlags;
    } else {
        mGaugeAnim.mLayout = mLayout;
        mGaugeAnim.mIndex = 1;
        mGaugeAnim.mMode = 0;
        mGaugeAnim.showLastFrame();
        mGaugeFlags |= 16;
    }
    s32 i = 0;
    s32 newBossKeyNum = (u8)sPlayerMgr2->getBossKeyNum();
    mBossKeyNum = newBossKeyNum;
    if ((u32)newBossKeyNum > 5) {
        mBossKeyNum = 1;
    } else if (newBossKeyNum <= 0) {
        goto L59;
    }
    do {
        KeyIcon* bossKey = mKeys[safeIndex(i, 5)];
        bossKey->mSwitchAnim.showLastFrame();
        bossKey->mKind = cKeyIconKind_BossKey;
        bossKey->mInOutAnim.mLayout = bossKey->mLayout;
        bossKey->mInOutAnim.mIndex = 0;
        bossKey->mInOutAnim.mMode = 0;
        bossKey->mInOutAnim.showLastFrame();
        bossKey->mParentPane->removeChild(bossKey->mPane);
        bossKey->mParentPane->prependChild(bossKey->mPane);
        i++;
    } while (mBossKeyNum > i);
L59:;
    s32 smallKeyNum = sPlayerMgr2->getSmallKeyNum();
    u8 bossKeyNum = mBossKeyNum;
    s32 newSmallKeyNum = (u8)smallKeyNum;
    mSmallKeyNum = newSmallKeyNum;
    if (bossKeyNum + newSmallKeyNum > 5) mSmallKeyNum = 5 - bossKeyNum;
    while (i < bossKeyNum + newSmallKeyNum) {
        KeyIcon* smallKey = mKeys[safeIndex(i, 5)];
        smallKey->mSwitchAnim.showFirstFrame();
        smallKey->mKind = cKeyIconKind_SmallKey;
        smallKey->mInOutAnim.mLayout = smallKey->mLayout;
        smallKey->mInOutAnim.mIndex = 0;
        smallKey->mInOutAnim.mMode = 0;
        smallKey->mInOutAnim.showLastFrame();
        smallKey->mParentPane->removeChild(smallKey->mPane);
        smallKey->mParentPane->prependChild(smallKey->mPane);
        i++;
    }
    while (i < 5) {
        KeyIcon* noKey = mKeys[safeIndex(i, 5)];
        noKey->mKind = cKeyIconKind_None;
        noKey->mInOutAnim.mLayout = noKey->mLayout;
        noKey->mInOutAnim.mIndex = 2;
        noKey->mInOutAnim.mMode = 0;
        noKey->mInOutAnim.showLastFrame();
        i++;
    }
}

void MainGameScene::updateVisibility()
{
    s32 isVisible = 1;
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    if (course == cCourse_FieldLight) {
        if (sStageMgr2->mLocation.mStage != 0x2A) goto L13;
    } else if (course != cCourse_CaveDark || sStageMgr2->mLocation.mStage != 9) {
        goto L13;
    }
    isVisible = 0;
L13:;
    mGauge->setVisible(isVisible);
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* positionPane = mPositionPane;
    if (positionPane) {
        u8 flags = positionPane->mFlags;
        s32 wasVisible = flags & 1;
        if (wasVisible != 0) wasVisible = 1;
        if (wasVisible != isVisible) {
            positionPane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) layout->mFlags |= 2;
        }
    }
}

void MainGameScene::startGaugeFailure()
{
    HangonGauge* gauge = mGauge;
    if (!gauge) return;
    AnimLayout* layout = gauge->mLayout;
    gauge->mColorAnim.mLayout = layout;
    gauge->mColorAnim.mIndex = 5;
    gauge->mColorAnim.mMode = 0;
    gauge->mConsumeAnim.mLayout = layout;
    gauge->mConsumeAnim.mIndex = 8;
    gauge->mConsumeAnim.mMode = 0;
    gauge->mColorAnim.play(1.0f);
    gauge->mConsumeAnim.play(1.0f);
}

void MainGameScene::enterStage()
{
    reset();
    mLifeGauge->mNeedsReset = true;
}

void MainGameScene::updateKeys()
{
    KeyIcon** p2;
    s32 i = 1;
    s32 v = i;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    do {
        KeyIcon* key = mKeys[safeIndex(i - 1, 5)];
        if (key->mKind == cKeyIconKind_None) {
            s16 index = key->mInOutAnim.mIndex;
            AnimLayout* layout = key->mLayout;
            if (index >= 0) {
                AnimLayoutTrack* tracks = layout->mTracks;
                if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
                if (tracks->mIsPlaying) goto L30;
            }
            KeyIcon** p = &mKeys[safeIndex(i, 5)];
            if ((*p)->mKind == cKeyIconKind_SmallKey) {
                KeyIcon* shownKey = mKeys[safeIndex(i - 1, 5)];
                shownKey->mSwitchAnim.showFirstFrame();
                shownKey->mKind = cKeyIconKind_SmallKey;
                shownKey->mInOutAnim.mLayout = shownKey->mLayout;
                shownKey->mInOutAnim.mIndex = 0;
                shownKey->mInOutAnim.mMode = 0;
                shownKey->mInOutAnim.showLastFrame();
                shownKey->mParentPane->removeChild(shownKey->mPane);
                shownKey->mParentPane->prependChild(shownKey->mPane);
                p2 = &mKeys[0];
                if ((u32)i >= 5) goto L56;
            } else {
                KeyIcon** p3 = &mKeys[safeIndex(i, 5)];
                if ((*p3)->mKind != cKeyIconKind_BossKey) {
                    if ((u32)i < 5) {
                    }
                    goto L30;
                }
                KeyIcon* shownBossKey = mKeys[safeIndex(i - 1, 5)];
                shownBossKey->mSwitchAnim.showLastFrame();
                shownBossKey->mKind = (KeyIconKind)v;
                shownBossKey->mInOutAnim.mLayout = shownBossKey->mLayout;
                shownBossKey->mInOutAnim.mIndex = 0;
                shownBossKey->mInOutAnim.mMode = 0;
                shownBossKey->mInOutAnim.showLastFrame();
                shownBossKey->mParentPane->removeChild(shownBossKey->mPane);
                shownBossKey->mParentPane->prependChild(shownBossKey->mPane);
                p2 = &mKeys[0];
                if ((u32)i >= 5) goto L56;
            }
            p2 = &p2[i];
        L56:;
            KeyIcon* nextKey = *p2;
            nextKey->mKind = cKeyIconKind_None;
            nextKey->mInOutAnim.mLayout = nextKey->mLayout;
            nextKey->mInOutAnim.mIndex = 2;
            nextKey->mInOutAnim.mMode = 0;
            nextKey->mInOutAnim.showLastFrame();
        }
    L30:;
        i++;
    } while (i < 5);
    s32 newBossKeyNum = sPlayerMgr2->getBossKeyNum();
    s32 bossKeyNum = mBossKeyNum;
    s32 v21 = bossKeyNum;
    if (v21 < newBossKeyNum) {
        s32 bossKeyIndex = mSmallKeyNum + bossKeyNum;
        while ((u8)bossKeyNum < newBossKeyNum) {
            s32 v23 = bossKeyIndex;
            if (v23 >= 5) break;
            KeyIcon* addedBossKey = mKeys[((u32)v23 < 5 ? bossKeyIndex : 0)];
            addedBossKey->mSwitchAnim.showLastFrame();
            addedBossKey->mKind = (KeyIconKind)v;
            addedBossKey->mInOutAnim.mLayout = addedBossKey->mLayout;
            addedBossKey->mInOutAnim.mIndex = 0;
            addedBossKey->mInOutAnim.mMode = 0;
            addedBossKey->mInOutAnim.play(1.0f);
            addedBossKey->mParentPane->removeChild(addedBossKey->mPane);
            addedBossKey->mParentPane->prependChild(addedBossKey->mPane);
            bossKeyIndex++;
            bossKeyNum = mBossKeyNum + 1;
            mBossKeyNum = bossKeyNum;
        }
    } else if (v21 > newBossKeyNum) {
        s32 j = 4;
        do {
            KeyIcon** p4 = &mKeys[safeIndex(j, 5)];
            if ((*p4)->mKind == cKeyIconKind_BossKey) {
                KeyIcon* usedBossKey = mKeys[safeIndex(j, 5)];
                usedBossKey->mKind = cKeyIconKind_None;
                usedBossKey->mInOutAnim.mLayout = usedBossKey->mLayout;
                usedBossKey->mInOutAnim.mIndex = 2;
                usedBossKey->mInOutAnim.mMode = 0;
                usedBossKey->mInOutAnim.play(1.0f);
                usedBossKey->mParentPane->removeChild(usedBossKey->mPane);
                usedBossKey->mParentPane->appendChild(usedBossKey->mPane);
                s32 bossKeysLeft = (u8)(mBossKeyNum - 1);
                mBossKeyNum = bossKeysLeft;
                if (bossKeysLeft <= newBossKeyNum) break;
            }
            j--;
        } while (j >= 0);
    }
    s32 newSmallKeyNum = sPlayerMgr2->getSmallKeyNum();
    s32 smallKeyNum = mSmallKeyNum;
    s32 v38 = smallKeyNum;
    if (v38 < newSmallKeyNum) {
        s32 smallKeyIndex = smallKeyNum + mBossKeyNum;
        while ((u8)smallKeyNum < newSmallKeyNum) {
            s32 v40 = smallKeyIndex;
            if (v40 >= 5) break;
            KeyIcon* addedSmallKey = mKeys[((u32)v40 < 5 ? smallKeyIndex : 0)];
            addedSmallKey->mSwitchAnim.showFirstFrame();
            addedSmallKey->mKind = cKeyIconKind_SmallKey;
            addedSmallKey->mInOutAnim.mLayout = addedSmallKey->mLayout;
            addedSmallKey->mInOutAnim.mIndex = 0;
            addedSmallKey->mInOutAnim.mMode = 0;
            addedSmallKey->mInOutAnim.play(1.0f);
            addedSmallKey->mParentPane->removeChild(addedSmallKey->mPane);
            addedSmallKey->mParentPane->prependChild(addedSmallKey->mPane);
            smallKeyIndex++;
            smallKeyNum = mSmallKeyNum + 1;
            mSmallKeyNum = smallKeyNum;
        }
    } else if (v38 > newSmallKeyNum) {
        s32 k = 4;
        do {
            KeyIcon** p5 = &mKeys[safeIndex(k, 5)];
            if ((*p5)->mKind == cKeyIconKind_SmallKey) {
                KeyIcon* usedSmallKey = mKeys[safeIndex(k, 5)];
                usedSmallKey->mKind = cKeyIconKind_None;
                usedSmallKey->mInOutAnim.mLayout = usedSmallKey->mLayout;
                usedSmallKey->mInOutAnim.mIndex = 2;
                usedSmallKey->mInOutAnim.mMode = 0;
                usedSmallKey->mInOutAnim.play(1.0f);
                usedSmallKey->mParentPane->removeChild(usedSmallKey->mPane);
                usedSmallKey->mParentPane->appendChild(usedSmallKey->mPane);
                s32 smallKeysLeft = (u8)(mSmallKeyNum - 1);
                mSmallKeyNum = smallKeysLeft;
                if (smallKeysLeft <= newSmallKeyNum) break;
            }
            k--;
        } while (k >= 0);
    }
}

void MainGameScene::updateGaugePowerUp()
{
    s32 nextStep;
    s8 gaugeStep = mGaugeStep;
    if (gaugeStep == 0) {
        if ((u8)mGauge->mStateMachine.mState != 5) return;
        KeyIcon* keys = mKeys[0];
        keys->mParentPane->removeChild(keys->mPane);
        keys->mParentPane->prependChild(keys->mPane);
        mMaskAnim.mLayout = mLayout;
        mMaskAnim.mIndex = 5;
        mMaskAnim.mMode = 0;
        mMaskAnim.play(1.0f);
        nextStep = 1;
    } else if (gaugeStep == 1) {
        if (!mMaskAnim.isDone()) return;
        mGauge->mAppearAnim.play(1.0f);
        sSoundMgr->playSE(sead::SafeString("SE_S_GAUGE_POWER_UP"), NULL);
        nextStep = 2;
    } else if (gaugeStep == 2) {
        if (!mGauge->mAppearAnim.isDone()) return;
        mMaskAnim.mLayout = mLayout;
        mMaskAnim.mIndex = 5;
        mMaskAnim.mMode = 2;
        mMaskAnim.play(1.0f);
        nextStep = 3;
    } else {
        if (gaugeStep != 3 || !mMaskAnim.isDone()) return;
        HangonGauge* gauge = mGauge;
        sEventMgr->end(&gauge->mPowerUpEvent);
        gauge->reset();
        reset();
        nextStep = -1;
    }
    mGaugeStep = nextStep;
}

void MainGameScene::resetLifeGauge()
{
    PlayerLifeGauge* lifeGauge = mLifeGauge;
    if (lifeGauge) lifeGauge->mNeedsReset = true;
}

void MainGameScene::onHidden()
{
    s32 widgetsOffset = mWidgetsOffset;
    s32 v = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (v != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        vcall<void>(v, 0x34);
        field<u8>(v, 0xE) = 0;
        field<u8>(v, 0xD) = 0;
        v = field<s32>(v, widgetsOffset + 0x4) - widgetsOffset;
    }
    removeWidget(mGauge);
    mGauge->setVisible(0);
    mGauge = NULL;
    InOutWidget::onHidden();
}

MainGameScene::MainGameScene()
    : LayoutWindow(0)
{
    s32 heartNames[220]; // twenty names of 0x2C bytes
    s32 partName[4];
    s32 layoutName[2];
    sead::BufferedSafeString* bufferedSafeString;
    void* lifeGauge_;
    s32 j;
    s32 keyIndex;
    HangonGauge* p9;
    void* keyIcon;
    AnimLayout* keyLayout;
    mLifeGauge = NULL;
    mGaugeAnim.mMode = 0;
    mGaugeAnim.mIndex = -1;
    mGaugeAnim.mFrame = 0.0f;
    mGaugeAnim.mLayout = NULL;
    field<u16>(this, 0x11C) = 0;
    field<u16>(this, 0x11E) = -1;
    field<f32>(this, 0x120) = 0.0f;
    field<s32>(this, 0x124) = 0;
    mUpDownAnim.mMode = 0;
    mUpDownAnim.mIndex = -1;
    mUpDownAnim.mFrame = 0.0f;
    mUpDownAnim.mLayout = NULL;
    mMaskAnim.mMode = 0;
    mMaskAnim.mIndex = -1;
    mMaskAnim.mFrame = 0.0f;
    mMaskAnim.mLayout = NULL;
    mArrowAnim.mMode = 0;
    mArrowAnim.mIndex = -1;
    mArrowAnim.mFrame = 0.0f;
    mArrowAnim.mLayout = NULL;
    mArrowLoopAnim.mMode = 0;
    mArrowLoopAnim.mIndex = -1;
    mArrowLoopAnim.mFrame = 0.0f;
    mArrowLoopAnim.mLayout = NULL;
    mGauges.mPtrNum = 0;
    mGauges.mPtrNumMax = 0;
    mGauges.mPtrs = NULL;
    mGauges.setBuffer(2, (u8*)this + 0x164);
    field<u8>(this, 0x174) = 0;
    mSmallKeyNum = 0;
    mBossKeyNum = 0;
    mGaugeFlags = 128;
    mPositionPane = NULL;
    mGaugeStep = -1;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_MainGameSceneT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(8);
    layout->addTrack(0, "AppearHangonGauge", NULL);
    layout->addTrack(1, "Position", NULL);
    layout->addTrack(2, "Up", NULL);
    layout->addTrack(3, "Down", NULL);
    layout->addTrack(4, "InOut", NULL);
    layout->addTrack(5, "InOutMask", NULL);
    layout->addTrack(6, "InOutArrow", NULL);
    layout->addTrack(7, "LoopArrow", NULL);
    mInLayout = layout;
    mInAnim = 4;
    mInMode = 2;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 4;
    mOutMode = 0;
    mArrowLoopAnim.mLayout = layout;
    mArrowLoopAnim.mIndex = 7;
    mArrowLoopAnim.mMode = 0;
    bool v25 = isActive();
    if (v25) {
        s32 widgetsOffset = mWidgetsOffset;
        s32 v27 = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
        while (v27 != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
            vcall<void>(v27, 0x8);
            v27 = field<s32>(v27, widgetsOffset + 0x4) - widgetsOffset;
        }
        LayoutWidget::updateLayout();
    }
    __aeabi_vec_ctor_nocookie_nodtor(heartNames, (void*)&func_00688F10, 0x2C, 0x14);
    s32 i = 0;
LBD:;
    for (;;) {
        bufferedSafeString = (sead::BufferedSafeString*)((s32)heartNames + i * 0x2C);
        for (;;) {
            bufferedSafeString->format("L_Heart_%02d", i);
            i++;
            s32 v35 = i;
            if (v35 >= 0x14) break;
            if ((u32)v35 < 0x14) goto LBD;
            bufferedSafeString = (sead::BufferedSafeString*)heartNames;
        }
        lifeGauge_ = operator new(0x198);
        if (lifeGauge_) {
        LCC:;
            new (lifeGauge_) PlayerLifeGauge(layout, (sead::FixedSafeString<32>*)heartNames);
            field<u8>(lifeGauge_, 0x195) = 1;
        }
        mLifeGauge = (PlayerLifeGauge*)lifeGauge_;
        ((LifeGauge*)lifeGauge_)->setLayout(layout, 1);
        addWidget(mLifeGauge);
        __aeabi_vec_dtor(heartNames, (void*)&func_00491254, 0x2C, 0x14);
        j = 0;
        keyIndex = 0;
    LE1:;
        do {
            new ((void*)((s32)heartNames + 4)) sead::FormatFixedSafeString<32>("L_Effects_%02d", j);
            mHeartEffects[safeIndex(j, 3)].init(layout, *(sead::SafeString*)((s32)heartNames + 4));
            addWidget(&mHeartEffects[safeIndex(j, 3)]);
            j++;
        } while (j < 3);
        mLifeGauge->mEffects = &mHeartEffects[0];
        HangonGauge* smallGauge = new HangonGauge(mLayout, "L_HangonGauge_00");
        void* p7 = smallGauge;
        (smallGauge)->setVisible(0);
        s32 ptrNum = mGauges.mPtrNum;
        if (ptrNum < mGauges.mPtrNumMax) {
            mGauges.mPtrs[ptrNum] = p7;
            mGauges.mPtrNum++;
        }
        p9 = new HangonGauge(mLayout, "L_HangonGaugeL_00");
        (p9)->setVisible(0);
        s32 ptrNum2 = mGauges.mPtrNum;
        if (ptrNum2 < mGauges.mPtrNumMax) {
            mGauges.mPtrs[ptrNum2] = p9;
            mGauges.mPtrNum++;
        }
        DoButton* doButton_ = new DoButton(mLayout, "L_DoButton_00");
        mDoButton = doButton_;
        addWidget((Widget*)doButton_);
        field<s32>(heartNames, 0x28) = (s32)heartNames + 0x30;
        field<s32>(heartNames, 0x2C) = 16;
        field<u8>(heartNames, 0x3F) = keyIndex;
        field<u8>(heartNames, 0x30) = keyIndex;
        field<s32>(heartNames, 0x24) = (s32)data_006F5B94;
        field<s32>(partName, 0xC) = 5;
        field<s32>(heartNames, 0x14) = (s32)data_006DD634;
        do {
            ((sead::BufferedSafeString*)((s32)heartNames + 0x24))->format("L_Key_%02d", keyIndex);
            void* newKey = operator new(0x44);
            if (!newKey) {
                keyIcon = NULL;
            } else {
                field<s32>(heartNames, 0x18) = (s32)mLayout;
                new (partName) sead::SafeString(((sead::SafeString*)((s32)heartNames + 0x24))->cstr());
                field<s32>(heartNames, 0x1C) = (s32)partName;
                new (newKey) LayoutWidget();
                s32 v59 = field<s32>(heartNames, 0x14);
                field<s32>(newKey, 0x20) = 0;
                field<s32>(newKey, 0x0) = v59;
                field<s32>(newKey, 0x24) = 0;
                field<u16>(newKey, 0x28) = 0;
                field<u16>(newKey, 0x2A) = -1;
                field<f32>(newKey, 0x2C) = 0.0f;
                field<s32>(newKey, 0x30) = 0;
                field<u16>(newKey, 0x34) = 0;
                field<u16>(newKey, 0x36) = -1;
                field<f32>(newKey, 0x38) = 0.0f;
                field<s32>(newKey, 0x3C) = 0;
                field<u8>(newKey, 0x40) = 2;
                keyLayout = new AnimLayout();
                (keyLayout)->createPart((AnimLayout*)field<s32>(heartNames, 0x18), *(sead::SafeString*)field<s32>(heartNames, 0x1C));
                field<s32>(newKey, 0x1C) = (s32)keyLayout;
                field<s32>(newKey, 0x18) |= 16;
                (keyLayout)->createTracks(3);
                (keyLayout)->addTrack(0, "In", NULL);
                (keyLayout)->addTrack(1, "Switch", NULL);
                (keyLayout)->addTrack(2, "Out", NULL);
                s32 keyPane = field<s32>(field<s32>(field<s32>(keyLayout, 0x0), 0x10), 0xC);
                field<s32>(newKey, 0x20) = keyPane;
                if (keyPane != 0) field<s32>(newKey, 0x24) = field<s32>(keyPane, 0xC);
                field<s32>(newKey, 0x3C) = (s32)keyLayout;
                field<u16>(newKey, 0x36) = 1;
                keyIcon = newKey;
                field<u16>(newKey, 0x34) = 0;
            }
            mKeys[keyIndex] = (KeyIcon*)keyIcon;
            addWidget((Widget*)keyIcon);
            keyIndex++;
        } while (keyIndex != field<s32>(partName, 0xC));
        mPositionPane = layout->findPane("N_Position_00");
        mFlags |= 64;
        return;
    }
    lifeGauge_ = operator new(0x198);
    if (lifeGauge_) goto LCC;
    mLifeGauge = (PlayerLifeGauge*)lifeGauge_;
    ((LifeGauge*)lifeGauge_)->setLayout(layout, 1);
    addWidget(mLifeGauge);
    __aeabi_vec_dtor(heartNames, (void*)&func_00491254, 0x2C, 0x14);
    j = 0;
    keyIndex = 0;
    goto LE1;
}

void HeartEffect::init(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    if (!mLayout) {
        layout = new AnimLayout();
        (layout)->createPart(parent, name);
        mLayout = layout;
        mFlags |= 16;
        (layout)->createTracks(1);
        (layout)->addTrack(0, "FullEffects", NULL);
        mAnim.mLayout = layout;
        mAnim.mIndex = 0;
        mAnim.mMode = 0;
    }
}

bool EventMgr::end(Event* event)
{
    s32 v2;
    if (cancel(event)) {
        v2 = 1;
    } else {
        Event* current = mCurrent;
        if (current != event) {
            v2 = 0;
        } else {
            current->end();
            mCurrent = NULL;
            v2 = 1;
        }
    }
    return v2;
}
