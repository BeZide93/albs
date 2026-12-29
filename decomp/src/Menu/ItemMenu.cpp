#include "Menu/ItemMenu.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/C_006F8080.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemDragTypes.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemPanelTypes.hpp"
#include "Menu/ItemSliderTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern f32 data_006A52D0;
extern f32 data_006A52D4;
extern f32 data_006A52D8;
extern f32 data_006A52DC;
extern f32 data_006A52E0;
extern s32 data_006A52E4;
extern f32 data_006A52E8;
extern s32 data_006A52EC;
extern f32 data_006A52F0;
extern f32 data_006A52F4;
extern f32 data_006A52F8;
extern s32 data_006A52FC;
extern f32 data_006A5300;
extern f32 data_006A5304;
extern f32 data_006A5308;
extern f32 data_006A530C;
extern f32 data_006A5310;
extern f32 data_006A5314;
extern f32 data_006A5318;
extern f32 data_006A531C;
extern f32 data_006A5320;
extern f32 data_006A5324;
extern f32 data_006A5328;
extern f32 data_006A532C;
extern f32 data_006A5330;
extern f32 data_006A5334;
extern f32 data_006A5338;
extern f32 data_006A533C;
extern f32 data_006A5340;
extern f32 data_006A5344;
extern f32 data_006A5348;
extern f32 data_006A534C;
extern f32 data_006A5350;
extern f32 data_006A5354;
extern f32 data_006A5358;
extern f32 data_006A535C;
extern f32 data_006A5360;
extern f32 data_006A5364;
extern f32 data_006A5368;
extern f32 data_006A536C;
extern f32 data_006A5370;
extern f32 data_006A5374;
extern f32 data_006A5378;
extern f32 data_006A537C;
extern f32 data_006A5380;
extern f32 data_006A5384;
extern f32 data_006A5388;
extern f32 data_006A538C;
extern f32 data_006A5390;
extern f32 data_006A5394;
extern f32 data_006A5398;
extern f32 data_006A539C;
extern f32 data_006A53A0;
extern f32 data_006A53A4;
extern f32 data_006A53A8;
extern f32 data_006A53AC;
extern f32 data_006A53B0;
extern f32 data_006A53B4;
extern f32 data_006A53B8;
extern f32 data_006A53BC;
extern f32 data_006A53C0;
extern f32 data_006A53C4;
extern f32 data_006A53C8;
extern f32 data_006A53CC;
extern f32 data_006A53D0;
extern f32 data_006A53D4;
extern f32 data_006A53D8;
extern f32 data_006A53DC;
extern f32 data_006A53E0;
extern f32 data_006A53E4;
extern s32 data_006A53E8;
extern f32 data_006A53EC;
extern f32 data_006A53F0;
extern f32 data_006A53F4;
extern f32 data_006A53F8;
extern f32 data_006A53FC;
extern f32 data_006A5400;
extern f32 data_006A5404;
extern f32 data_006A5408;
extern f32 data_006A540C;
extern f32 data_006A5410;
extern f32 data_006A5414;
extern f32 data_006A5418;
extern f32 data_006A541C;
extern f32 data_006A5420;
extern f32 data_006A5424;
extern f32 data_006A5428;
extern f32 data_006A542C;
extern f32 data_006A5430;
extern f32 data_006A5434;
extern f32 data_006A5438;
extern f32 data_006A543C;
extern f32 data_006A5440;
extern f32 data_006A5444;
extern f32 data_006A5448;
extern f32 data_006A544C;
extern f32 data_006A5450;
extern f32 data_006A5454;
extern f32 data_006A5458;
extern f32 data_006A545C;
extern s32 data_006A5460;
extern s32 data_006A5464;
extern s32 data_006A5468;
extern s32 data_006A546C;
extern s32 data_006A5470;
extern s32 data_006A5474;
extern u8 data_006A5498[];
extern const char* data_00713568;
extern s32 data_00713570;

void ItemSlider::executeReset()
{
    sead::Vector3f vector;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 x = rootPane->mTranslate.x;
    f32 y = rootPane->mTranslate.y;
    vector.z = rootPane->mTranslate.z;
    vector.x = x;
    vector.y = y;
    s32 v = chaseRate((f32*)&vector, mPositions[mIndex], 0.5f, 1.0f, 32.0f);
    mLayout->mLayout->mRootPane->setTranslate(&vector);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    if (v != 0) mStateMachine.change(cState_Idle);
}

void ItemSlider::exitDemo(s32 next)
{
    sead::Vector3f vector;
    f32 x;
    mAnim.showFirstFrame();
    mIndex = sMenuMgr->mSaveData.mSliderIndex;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 x5 = rootPane->mTranslate.x;
    f32 y = rootPane->mTranslate.y;
    vector.z = rootPane->mTranslate.z;
    vector.x = x5;
    vector.y = y;
    vector.x = mPositions[mIndex];
    mLayout->mLayout->mRootPane->setTranslate(&vector);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
}

void ItemSlider::exitMove(s32 next)
{
    mAnim.showFirstFrame();
    playSE(sead::SafeString("SE_S_ITEM_SLIDER_OFF"), NULL);
}

void ItemSlider::enterDemo()
{
    mAnim.showLastFrame();
    f32 x5 = mPositions[0] + mTouchOffset;
    mDemoSpeed = 2.0f;
    mDemoTouchX = x5 - 20.0f;
}

void ItemSlider::enterIdle()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void ItemSlider::enterMove()
{
    mAnim.showLastFrame();
    playSE(sead::SafeString("SE_S_ITEM_SLIDER_HOLD"), NULL);
}

void ItemSlider::enterOpen()
{
    mAnim.play(1.0f);
}

void ItemSlider::enterPush()
{
    mTouchOffset = field<f32>(sWindowFocusMgr, 0x10) - mPositions[mIndex];
}

void ItemSlider::enterReset()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mAnim.showFirstFrame();
}

void ItemSlider::enterInvalid()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void ItemSlider::executeDemo()
{
    sead::Vector3f vector;
    f32 x3;
    f32 touchOffset = mTouchOffset;
    f32 x = mDemoTouchX + mDemoSpeed;
    f32 x2 = mPositions[0] + touchOffset - 20.0f;
    mDemoTouchX = x;
    if (x2 >= x) {
        x3 = 2.0f;
    } else {
        if (!(mPositions[4] + touchOffset + 20.0f <= x)) goto L18;
        x3 = -2.0f;
    }
    mDemoSpeed = x3;
L18:;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 x4 = rootPane->mTranslate.x;
    f32 y = rootPane->mTranslate.y;
    vector.z = rootPane->mTranslate.z;
    vector.x = x4;
    vector.y = y;
    f32 positions = mPositions[4];
    f32 x5 = mDemoTouchX - mTouchOffset;
    f32 positions2 = mPositions[0];
    if (x5 < positions2) {
        x5 = positions2;
    } else if (x5 > positions) {
        x5 = positions;
    }
    vector.x = x5;
    mLayout->mLayout->mRootPane->setTranslate(&vector);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    f32 stepWidth = mStepWidth;
    s32 v2 = toInt((vector.x - mPositions[0] + stepWidth * 0.5f) / stepWidth);
    if (mIndex != v2) {
        mIndex = v2;
        mMenu->markShortCutPanels();
        playSE(sead::SafeString("SE_S_ITEM_SLIDER_MOVE"), NULL);
    }
}

void ItemSlider::executeIdle()
{
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) return;
    if (touchArea->mTouchFrames != 0) return;
    mStateMachine.change(cState_Push);
}

void ItemSlider::executeMove()
{
    sead::Vector3f vector;
    f32 x;
    if (!isWindowTouched(sWindowFocusMgr, mWindow)) {
        mStateMachine.change(cState_Reset);
        return;
    }
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 x5 = rootPane->mTranslate.x;
    f32 y = rootPane->mTranslate.y;
    vector.z = rootPane->mTranslate.z;
    vector.x = x5;
    vector.y = y;
    f32 positions = mPositions[4];
    f32 x6 = field<f32>(sWindowFocusMgr, 0x10) - mTouchOffset;
    f32 positions2 = mPositions[0];
    if (x6 < positions2) {
        x6 = positions2;
    } else if (x6 > positions) {
        x6 = positions;
    }
    vector.x = x6;
    mLayout->mLayout->mRootPane->setTranslate(&vector);
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    f32 stepWidth = mStepWidth;
    s32 v5 = toInt((vector.x - mPositions[0] + stepWidth * 0.5f) / stepWidth);
    if (mIndex != v5) {
        mIndex = v5;
        mMenu->markShortCutPanels();
        sMenuMgr->mSaveData.mSliderIndex = mIndex;
        playSE(sead::SafeString("SE_S_ITEM_SLIDER_MOVE"), NULL);
    }
}

void ItemMenu::updateWait()
{
    S_00573720_ b28;
    sead::Vector3f vector;
    f32 m;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    s8 newPanel = mNewPanel;
    if (newPanel >= 0) {
        if (newPanel < 0x14) {
            nw::lyt::Pane* rootPane = mPanelsByItem[safeIndex(newPanel, 0x14)]->mLayout->mLayout->mRootPane;
            b28.unk0 = rootPane->mGlobalMtx.m[0][3];
            m = rootPane->mGlobalMtx.m[1][3];
        } else {
            if (newPanel == 0x14) {
                sead::Matrix34f* matrix34f2 = &mButtonX->mLayout->mLayout->mRootPane->mGlobalMtx;
                b28.unk0 = matrix34f2->m[0][3] - 3.0f;
                b28.unk4 = matrix34f2->m[1][3];
                goto L42;
            }
            if (newPanel != 0x15) {
                if (newPanel == 0x16) {
                    func_0058D7B8(sMenuMgr, &b28);
                    goto L42;
                }
                b28.unk0 = -131.0f;
                b28.unk4 = -108.0f;
                goto L42;
            }
            sead::Matrix34f* matrix34f = &mButtonY->mLayout->mLayout->mRootPane->mGlobalMtx;
            b28.unk0 = matrix34f->m[0][3] - 3.0f;
            m = matrix34f->m[1][3];
        }
        b28.unk4 = m;
    L42:;
        copy<2>(&vector, &b28);
        vector.z = 0.0f;
        bool v7 = chaseRate(&mEffectPosition, vector, 0.09f, 0.02f, 3.40282347e38f);
        if (v7) {
            xlink::UserInstanceELink* effects = mEventPlayer->mEffects;
            if (effects) effects->fadeAll();
            mEventPlayer->playNamed((const char*)data_00713570);
            mNewPanel = 0xFF;
            sSoundMgr->stopSound(sead::SafeString("SE_S_ITEM_GET_FX_START"), 0);
            func_005880A8(sSoundMgr, "SE_S_ITEM_GET_FX_END", 0, b28.unk0);
        }
    }
}

void ItemMenu::startIn()
{
    WidgetGroup::startIn();
    if (unk30F == 0) func_0047AF5C();
    updatePanels(true);
    updateButtonItems();
    unk1B8.mMode = 2;
    unk1B8.play(1.0f);
    unk1B8.finish();
    field<u16>(this, 0x1C4) = 2;
    ((LayoutAnim*)((u8*)this + 0x1C4))->play(1.0f);
    ((LayoutAnim*)((u8*)this + 0x1C4))->finish();
    mIsShown = false;
}

bool ItemMenu::startOpen()
{
    if (!sFaderMgr->isFading()) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (!sEventMgr2 || !sEventMgr2->mCurrent) {
            s8 state = mStateMachine.mState;
            if (state == 0 || state == 2) {
                mIsOpening = true;
                return true;
            }
        }
    }
    return false;
}

void func_00477088(ItemMenu* a0)
{
    s32 soundHandle[24];
    SoundHandle* soundHandle8;
    SoundHandle* soundHandle9;
    ItemMenu* itemMenu;
    s32 lastSelected;
    s8 state = a0->mStateMachine.mState;
    if (state == 1 || state == 3) {
        AnimLayout* layout = a0->mLayout;
        s16 index = a0->unk1B8.mIndex;
        if (index >= 0) {
            s32 trackNum = layout->mTrackNum;
            AnimLayoutTrack* animLayoutTrack = (u32)trackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
            if (animLayoutTrack->mIsPlaying) {
                AnimLayoutTrack* animLayoutTrack2 = (u32)trackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
                if (animLayoutTrack2->mPrevFrame != animLayoutTrack2->mFrame) return;
            }
        }
        if (a0->mSelected < 0) {
            if (a0->mLastSelected >= 0 && sEventMgr->isFlagOn(0x6D)) {
                lastSelected = (u8)a0->mLastSelected;
            } else {
                lastSelected = 16;
            }
            a0->mSelected = lastSelected;
            a0->placeCursor(a0->mSelected);
            s8 selected = a0->mSelected;
            if ((u32)selected < 0x14) {
                ItemPanel* panels = a0->mPanels[selected];
                if (panels->mHasItem) {
                    s8 item = panels->mItem;
                    a0->mMessageRequest = 1;
                    a0->mMessageItem = item;
                    a0->unk116 = 0;
                    bool v3 = sMenuMgr->isItemSlideTutorialOpen();
                    if (!v3) {
                        sMenuMgr->showItemMessage(item, false);
                    } else {
                        sMenuMgr->hideMessage();
                    }
                }
            }
        }
        s32 v9 = 0;
        if ((u8)a0->mSlider->mStateMachine.mState == 3) {
            a0->mStepMachine.change(6);
        } else {
            s32 v12 = field<s32>(a0, 0x1FC);
            if (field<u8>(v12, 0x5E) == 0) {
                if (field<u8>(v12, 0x5F) == 0) {
                    if (field<u8>(v12, 0xD) == 3 && field<u8>(v12, 0xE) == 3 && (a0->unk30D != 0 || (a0->mTouchArea->mFlags & 4) != 0)) {
                        ((LayoutWidget*)field<s32>(a0, 0x1FC))->playSE(sead::SafeString("SE_S_ITEM_SELECT_CLOSE_DECIDE"), NULL);
                        a0->mStateMachine.change(0);
                        new (((SoundHandle*)soundHandle)) SoundHandle();
                        a0->playSE(sead::SafeString("SE_S_ITEM_SELECT_DISAPPEAR"), ((SoundHandle*)soundHandle));
                        ((SoundHandle*)soundHandle)->setStartDelay(0xA);
                        ((SoundHandle*)soundHandle)->SoundHandle::~SoundHandle();
                        goto L12C;
                    }
                    ItemButton* buttonX = a0->mButtonX;
                    if ((u8)buttonX->mStateMachine.mState != 9 || (s32)buttonX->mStateMachine.mTimer < 0) {
                        ItemButton* buttonY = a0->mButtonY;
                        if ((u8)buttonY->mStateMachine.mState != 9 || (s32)buttonY->mStateMachine.mTimer < 0) {
                            s32 i = 0;
                            for (;;) {
                                ItemPanel* panels2 = a0->mPanels[safeIndex(i, 0x14)];
                                if ((u8)panels2->mStateMachine.mState == 1 && (s32)panels2->mStateMachine.mTimer >= 0) break;
                                i++;
                                if (i >= 0x14) goto L125;
                            }
                            a0->mGrabbed = i;
                            a0->mLastSelected = i;
                            s8 state2 = a0->mStepMachine.mState;
                            if (state2 != -1) {
                                StateMachine<ItemMenu>::Exit* exit = a0->mStepMachine.mExit;
                                if (field<s32>(exit, state2 * 8) == 0) {
                                    s32 v13 = field<s32>(exit, state2 * 8 + 0x4);
                                    if ((v13 & 1) == 0 || v13 == 0) goto LE1;
                                }
                                (a0->mStepMachine.mOwner->*exit[state2])(1);
                            }
                        LE1:;
                            EventPlayer* events = a0->mStepMachine.mEvents;
                            s32 state3 = (u8)a0->mStepMachine.mState;
                            a0->mStepMachine.mState = 1;
                            a0->mStepMachine.mTimer = 0;
                            a0->mStepMachine.mPrevState = state3;
                            if (events) {
                                const char* p = ((u32)field<s32>(a0, 0xF8) > 1 ? (sead::SafeString*)(field<s32>(a0, 0xFC) + 0x24) : (sead::SafeString*)field<s32>(a0, 0xFC))->cstr();
                                a0->mStepMachine.mEvents->start(p);
                            }
                            s8 state4 = a0->mStepMachine.mState;
                            StateMachine<ItemMenu>::Enter* enter = a0->mStepMachine.mEnter;
                            if (field<s32>(enter, state4 * 8) == 0) {
                                s32 v18 = field<s32>(enter, state4 * 8 + 0x4);
                                if ((v18 & 1) == 0 || v18 == 0) goto L125;
                            }
                            (a0->mStepMachine.mOwner->*enter[state4])();
                        } else {
                            a0->mGrabbed = 0x15;
                            a0->mStepMachine.change(1);
                        }
                    } else {
                        a0->mGrabbed = 0x14;
                        a0->mStepMachine.change(1);
                    }
                L125:;
                    if ((u8)a0->mStepMachine.mState != 0 || a0->selectByButtons() < 0) goto L12C;
                    v9 = 1;
                    goto L12C;
                }
                a0->mStateMachine.change(0);
                soundHandle8 = ((SoundHandle*)soundHandle);
                soundHandle9 = NULL;
                itemMenu = a0;
            } else {
                itemMenu = (ItemMenu*)field<s32>(a0, 0x1FC);
                soundHandle8 = ((SoundHandle*)soundHandle);
                soundHandle9 = NULL;
            }
            itemMenu->playSE(*(sead::SafeString*)soundHandle8, soundHandle9);
        }
    L12C:;
        func_00477CE4(a0, v9);
    }
}

void ItemMenu::func_0047AF5C()
{
    sead::Vector3f vector;
    s32 b58[5];
    f32 x;
    s32 v = unk30F;
    if (v == 0) {
        do {
            u8 v2 = field<u8>((u32)unk300 > (u32)v ? unk304 + v : unk304, 0x0);
            if (v2 < 0x14) mPanelsByItem[v2] = mPanels[safeIndex(v, 0x14)];
            v++;
        } while (v < 0x14);
        for (s32 i = 0; i < 0x14; i++) {
            ItemPanel** p = &mPanelsByItem[safeIndex(i, 0x14)];
            if (!*p) {
                s32 j = 0;
                for (;;) {
                    field<u8>((u32)unk300 > (u32)j ? unk304 + j : unk304, 0x0) = j;
                    ItemPanel* panels = mPanels[safeIndex(j, 0x14)];
                    ItemPanel** p2 = &mPanelsByItem[safeIndex(j, 0x14)];
                    j++;
                    *p2 = panels;
                    if (j >= 0x14) goto L36;
                }
            }
        }
    L36:;
        ItemPanel* panelsByItem = mPanelsByItem[2];
        panelsByItem->mIcon.setItem(2, 0);
        panelsByItem->mItem = 2;
        ItemPanel* panelsByItem2 = mPanelsByItem[5];
        panelsByItem2->mIcon.setItem(3, 0);
        panelsByItem2->mItem = 3;
        ItemPanel* panelsByItem3 = mPanelsByItem[1];
        panelsByItem3->mIcon.setItem(6, 0);
        panelsByItem3->mItem = 6;
        ItemPanel* panelsByItem4 = mPanelsByItem[4];
        panelsByItem4->mIcon.setItem(0xB, 0);
        panelsByItem4->mItem = 0xB;
        ItemPanel* panelsByItem5 = mPanelsByItem[0];
        panelsByItem5->mIcon.setItem(0xC, 0);
        panelsByItem5->mItem = 0xC;
        ItemPanel* panelsByItem6 = mPanelsByItem[8];
        panelsByItem6->mIcon.setItem(0xD, 0);
        panelsByItem6->mItem = 0xD;
        ItemPanel* panelsByItem7 = mPanelsByItem[9];
        panelsByItem7->mIcon.setItem(0xE, 0);
        panelsByItem7->mItem = 0xE;
        ItemPanel* panelsByItem8 = mPanelsByItem[3];
        panelsByItem8->mIcon.setItem(4, 0);
        panelsByItem8->mItem = 4;
        ItemPanel* panelsByItem9 = mPanelsByItem[10];
        panelsByItem9->mIcon.setItem(8, 0);
        panelsByItem9->mItem = 8;
        ItemPanel* panelsByItem10 = mPanelsByItem[11];
        panelsByItem10->mIcon.setItem(9, 0);
        panelsByItem10->mItem = 9;
        ItemPanel* panelsByItem11 = mPanelsByItem[7];
        panelsByItem11->mIcon.setItem(7, 0);
        panelsByItem11->mItem = 7;
        ItemPanel* panelsByItem12 = mPanelsByItem[6];
        panelsByItem12->mIcon.setItem(0xA, 0);
        panelsByItem12->mItem = 0xA;
        ItemPanel* panelsByItem13 = mPanelsByItem[18];
        panelsByItem13->mIcon.setItem(16, 0);
        panelsByItem13->mItem = 16;
        ItemPanel* panelsByItem14 = mPanelsByItem[17];
        panelsByItem14->mIcon.setItem(0x11, 0);
        panelsByItem14->mItem = 0x11;
        ItemPanel* panelsByItem15 = mPanelsByItem[12];
        panelsByItem15->mIcon.setItem(0x12, 0);
        panelsByItem15->mItem = 0x12;
        ItemPanel* panelsByItem16 = mPanelsByItem[13];
        panelsByItem16->mIcon.setItem(0x13, 0);
        panelsByItem16->mItem = 0x13;
        ItemPanel* panelsByItem17 = mPanelsByItem[14];
        panelsByItem17->mIcon.setItem(0x14, 0);
        panelsByItem17->mItem = 0x14;
        ItemPanel* panelsByItem18 = mPanelsByItem[15];
        panelsByItem18->mIcon.setItem(0x15, 0);
        panelsByItem18->mItem = 0x15;
        ItemPanel* panelsByItem19 = mPanelsByItem[16];
        panelsByItem19->mIcon.setItem(0x16, 0);
        panelsByItem19->mItem = 0x16;
        ItemPanel* panelsByItem20 = mPanelsByItem[19];
        panelsByItem20->mIcon.setItem(5, 0);
        panelsByItem20->mItem = 5;
        updatePanels(true);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2 || sPlayerMgr2->getItemLevel(0x27) == 0) {
            ItemButton* buttonX = mButtonX;
            if ((u8)buttonX->mStateMachine.mState == 0) buttonX->mStateMachine.change(ItemButton::cState_Disable);
        } else {
            ItemButton* buttonX2 = mButtonX;
            if (buttonX2->mIsEnabled) buttonX2->mStateMachine.change(ItemButton::cState_OffIdle);
        }
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        if (!sPlayerMgr3 || sPlayerMgr3->getItemLevel(0xC) == 0) {
            ItemButton* buttonY = mButtonY;
            if ((u8)buttonY->mStateMachine.mState == 0) buttonY->mStateMachine.change(ItemButton::cState_Disable);
        } else {
            ItemButton* buttonY2 = mButtonY;
            if (buttonY2->mIsEnabled) buttonY2->mStateMachine.change(ItemButton::cState_OffIdle);
        }
        s32 k = 0;
        sead::FixedSafeString<16> string;
        do {
            string.format("P_Memori_%02d", k);
            const char* p3 = string.cstr();
            nw::lyt::Pane* pane = mLayout->findPane(p3);
            s32 v56 = (s32)b58 + (safeIndex(k, 5) << 2);
            k++;
            field<s32>(v56, 0x0) = bits(pane->mTranslate.x);
        } while (k < 5);
        ItemSlider* slider = mSlider;
        u8 sliderIndex = sMenuMgr->mSaveData.mSliderIndex;
        f32 x109 = field<f32>(b58, 0x0);
        slider->mPositions[0] = x109;
        slider->mPositions[1] = field<f32>(b58, 0x4);
        slider->mPositions[2] = field<f32>(b58, 0x8);
        slider->mPositions[3] = field<f32>(b58, 0xC);
        f32 x110 = field<f32>(b58, 0x10);
        slider->mPositions[4] = x110;
        slider->mStepWidth = (x110 - x109) * 0.25f;
        slider->mIndex = sliderIndex;
        nw::lyt::Pane* rootPane = slider->mLayout->mLayout->mRootPane;
        f32 x111 = rootPane->mTranslate.x;
        f32 y = rootPane->mTranslate.y;
        vector.z = rootPane->mTranslate.z;
        vector.x = x111;
        vector.y = y;
        vector.x = slider->mPositions[slider->mIndex];
        slider->mLayout->mLayout->mRootPane->setTranslate(&vector);
        AnimLayout* layout = slider->mLayout;
        layout->mFlags |= 2;
        ((LayoutAnim*)((u8*)this + 0x1DC))->setFrame((f32)(u32)mSlider->mIndex);
        unk30F = 1;
    }
}

void ItemMenu::onHidden()
{
    s32 v;
    StateMachine<ItemMenu>* stateMachine;
    if ((u8)mStateMachine.mState == 2) {
        v = 0xB;
        stateMachine = &mStepMachine;
    } else {
        if ((u32)(mButtonX->mStateMachine.mState - 1) >= 5 && (u32)(mButtonY->mStateMachine.mState - 1) >= 5) goto L18;
        mStepMachine.change(0xB);
        v = 2;
        stateMachine = &mStateMachine;
    }
    stateMachine->change(v);
L18:;
    s8 state = mStateMachine.mState;
    if (state == 3) {
        mStateMachine.change(0);
    } else if (state == 1 && (u8)mStepMachine.mState == 0) {
        mStateMachine.change(0);
        playSE(sead::SafeString("SE_S_ITEM_SELECT_DISAPPEAR"), NULL);
    }
    sLayoutMgr->hideCapture();
    WidgetGroup::onHidden();
}

ItemMenu::ItemMenu(s32 a1, s32 a2)
{
    s32 b2048[9];
    s32 b94[1];
    s32 string[2];
    ItemPanel* p8;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mStepMachine.mOwner = NULL;
    mStepMachine.mEnter = NULL;
    mStepMachine.mExecute = NULL;
    mStepMachine.mExit = NULL;
    mMessageRequest = 0;
    mMessageItem = -1;
    unk116 = 0;
    unk1B8.mMode = 0;
    unk1B8.mIndex = -1;
    unk1B8.mFrame = 0.0f;
    unk1B8.mLayout = NULL;
    field<u16>(this, 0x1C4) = 0;
    field<u16>(this, 0x1C6) = -1;
    field<f32>(this, 0x1C8) = 0.0f;
    field<s32>(this, 0x1CC) = 0;
    field<u16>(this, 0x1D0) = 0;
    field<u16>(this, 0x1D2) = -1;
    field<f32>(this, 0x1D4) = 0.0f;
    field<s32>(this, 0x1D8) = 0;
    field<u16>(this, 0x1DC) = 0;
    field<u16>(this, 0x1DE) = -1;
    field<f32>(this, 0x1E0) = 0.0f;
    field<s32>(this, 0x1E4) = 0;
    field<u16>(this, 0x1E8) = 0;
    field<u16>(this, 0x1EA) = -1;
    field<f32>(this, 0x1EC) = 0.0f;
    field<s32>(this, 0x1F0) = 0;
    mButtonX = NULL;
    mButtonY = NULL;
    field<s32>(this, 0x1FC) = 0;
    mDrag = NULL;
    mSwapDrag = NULL;
    mSlider = NULL;
    field<s32>(this, 0x20C) = 0;
    mGuideX = NULL;
    mGuideY = NULL;
    mGuideMask = NULL;
    mWaitTimer = 0;
    unk29C = 1.0f;
    if (a1 > 0 && a2 != 0) {
        unk300 = a1;
        unk304 = a2;
    }
    mSelected = -1;
    mLastSelected = -1;
    mGrabbed = -1;
    mNewPanel = -1;
    mIsOpening = false;
    unk30D = 0;
    mIsShown = false;
    unk30F = 0;
    unk310 = 0;
    unk311 = 0;
    mEventPlayer = new EventPlayer();
    mEffectPosition = *&sead::Vector3f::zero;
    new (((sead::SafeString*)string)) sead::SafeString(data_00713568);
    init((*(sead::SafeString*)string), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(9);
    layout->addTrack(0, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Win_00"))->cstr()));
    layout->addTrack(1, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Close_00"))->cstr()));
    layout->addTrack(2, "OutBtn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Xbtn_00"))->cstr()));
    layout->addTrack(3, "OutBtn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Ybtn_00"))->cstr()));
    layout->addTrack(4, "InBtn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Xbtn_00"))->cstr()));
    layout->addTrack(5, "InBtn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Ybtn_00"))->cstr()));
    layout->addTrack(6, "InOutSlide", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Slide_00"))->cstr()));
    layout->addTrack(7, "Slide", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Slide_00"))->cstr()));
    layout->addTrack(8, "LoopSlide", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Slide_00"))->cstr()));
    unk1B8.mLayout = layout;
    unk1B8.mIndex = 0;
    unk1B8.mMode = 0;
    field<s32>(this, 0x1CC) = (s32)layout;
    field<u16>(this, 0x1C6) = 1;
    field<u16>(this, 0x1C4) = 0;
    field<s32>(this, 0x1D8) = (s32)layout;
    field<u16>(this, 0x1D2) = 6;
    field<u16>(this, 0x1D0) = 0;
    field<s32>(this, 0x1E4) = (s32)layout;
    field<u16>(this, 0x1DE) = 7;
    field<u16>(this, 0x1DC) = 0;
    field<s32>(this, 0x1F0) = (s32)layout;
    field<u16>(this, 0x1EA) = 8;
    field<u16>(this, 0x1E8) = 0;
    ((LayoutAnim*)((u8*)this + 0x1D0))->showFirstFrame();
    void* p2 = operator new(0xF8);
    void* p3 = p2;
    if (p3) {
        new (p3) ItemButton(mLayout, "L_Xbtn_00", this, false);
        p2 = p3;
    }
    mButtonX = (ItemButton*)p2;
    void* p4 = operator new(0xF8);
    void* p5 = p4;
    if (p5) {
        new (p5) ItemButton(mLayout, "L_Ybtn_00", this, true);
        p4 = p5;
    }
    mButtonY = (ItemButton*)p4;
    ItemButton* buttonX = mButtonX;
    buttonX->mInLayout = layout;
    buttonX->mInAnim = 4;
    buttonX->mInMode = 0;
    ItemButton* buttonX2 = mButtonX;
    buttonX2->mOutLayout = layout;
    buttonX2->mOutAnim = 2;
    buttonX2->mOutMode = 0;
    ItemButton* buttonY = mButtonY;
    buttonY->mInLayout = layout;
    buttonY->mInAnim = 5;
    buttonY->mInMode = 0;
    ItemButton* buttonY2 = mButtonY;
    buttonY2->mOutLayout = layout;
    buttonY2->mOutAnim = 3;
    buttonY2->mOutMode = 0;
    addChild(mButtonX);
    addChild(mButtonY);
    mButtonX->mNextState = 1;
    mButtonY->mNextState = 1;
    s32 i = 0;
    do {
        ItemPanel** p6 = &mPanelsByItem[safeIndex(i, 0x14)];
        i++;
        *p6 = NULL;
    } while (i < 0x14);
    sead::FixedSafeString<16> string2;
    for (s32 j = 0; j < 0x14; j++) {
        string2.format("L_ItemPanel_%02d", j);
        p8 = new ItemPanel(mLayout, string2);
        mPanels[safeIndex(j, 0x14)] = p8;
        addChild(mPanels[safeIndex(j, 0x14)]);
    }
    void* p9 = operator new(0xB8);
    void* p10 = p9;
    if (p10) {
        new (p10) ItemDrag(mLayout, "L_Drag_00");
        p9 = p10;
    }
    mSwapDrag = (ItemDrag*)p9;
    addChild((LayoutWidget*)p9);
    ItemDrag* p11 = new ItemDrag(mLayout, "L_Drag_01");
    mDrag = p11;
    addChild((LayoutWidget*)p11);
    mDrag->mNextState = 1;
    mSwapDrag->mNextState = 1;
    sead::FixedSafeString<16> string2_2;
    for (s32 k = 0; k < 0x14; k++) {
        string2_2.format("P_Cursor_%02d", k);
        const char* p12 = string2_2.cstr();
        nw::lyt::Pane* pane = mLayout->findPane(p12);
        if (pane) {
            u8 flags = pane->mFlags;
            if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
        }
    }
    nw::lyt::Pane* pane2 = mLayout->findPane("P_CursorX_00");
    if (pane2) mLayout->setPaneVisible(pane2, 0);
    nw::lyt::Pane* pane3 = mLayout->findPane("P_CursorY_00");
    if (pane3) mLayout->setPaneVisible(pane3, 0);
    addChild(&mSelectFrame);
    void* p13 = operator new(0x7C);
    void* p14 = p13;
    if (p14) {
        new (p14) ItemSlider(mLayout, "L_SlideBtn_00", this);
        p13 = p14;
    }
    mSlider = (ItemSlider*)p13;
    addChild((LayoutWidget*)p13);
    void* p15 = operator new(0x70);
    void* p16 = p15;
    if (p16) {
        new (p16) AnimTouchButton(mLayout, "L_Close_00");
        p15 = p16;
    }
    field<s32>(this, 0x1FC) = (s32)p15;
    addChild((LayoutWidget*)p15);
    mTouchArea = new TouchArea();
    mPriority = 0x18;
    new (b2048) EventPlayerArg("UI_ItemSelect", (EventPlayerHost*)&((C_006F8080&)*this));
    field<s32>(b2048, 0xC) = (s32)&mEffectPosition;
    mEventPlayer->initialize((EventPlayerArg*)b2048, NULL);
    field<u8>(b94, 0x0) = 0x11;
    func_0066E870(&mStepMachine, this, (u8*)b94);
    ((StateMachineBase*)&mStepMachine)->setName(0, "cStep_Choice");
    f32 x149 = data_006A52D0;
    f32 x150 = data_006A52D4;
    f32 x151 = data_006A52D8;
    f32 x152 = data_006A52DC;
    f32 x153 = data_006A52E0;
    f32 x154 = flt(data_006A52E4);
    field<u8>(b94, 0x0) = 0;
    StateMachine<ItemMenu>::Enter* enter = mStepMachine.mEnter;
    field<f32>(enter, 0x0) = x149;
    field<f32>(enter, 0x4) = x150;
    StateMachine<ItemMenu>::Execute* execute = mStepMachine.mExecute;
    field<f32>(execute, 0x0) = x151;
    field<f32>(execute, 0x4) = x152;
    StateMachine<ItemMenu>::Exit* exit = mStepMachine.mExit;
    field<f32>(exit, 0x0) = x153;
    field<f32>(exit, 0x4) = x154;
    ((StateMachineBase*)&mStepMachine)->setName(1, "cStep_Drag");
    s32 v66 = data_006A52FC;
    s32 v67 = data_006A52EC;
    f32 x159 = data_006A52F0;
    f32 x160 = data_006A52F4;
    f32 x161 = data_006A52F8;
    f32 x162 = data_006A52E8;
    field<u8>(b94, 0x0) = 1;
    StateMachine<ItemMenu>::Enter* enter2 = mStepMachine.mEnter;
    field<f32>(enter2, 0x8) = x162;
    field<s32>(enter2, 0xC) = v67;
    StateMachine<ItemMenu>::Execute* execute2 = mStepMachine.mExecute;
    field<f32>(execute2, 0x8) = x159;
    field<f32>(execute2, 0xC) = x160;
    StateMachine<ItemMenu>::Exit* exit2 = mStepMachine.mExit;
    field<f32>(exit2, 0x8) = x161;
    field<s32>(exit2, 0xC) = v66;
    ((StateMachineBase*)&mStepMachine)->setName(2, "cStep_Drop");
    f32 x167 = data_006A5300;
    f32 x168 = data_006A5304;
    f32 x169 = data_006A5308;
    f32 x170 = data_006A530C;
    f32 x171 = data_006A52E0;
    f32 x172 = flt(data_006A52E4);
    field<u8>(b94, 0x0) = 2;
    StateMachine<ItemMenu>::Enter* enter3 = mStepMachine.mEnter;
    field<f32>(enter3, 0x10) = x167;
    field<f32>(enter3, 0x14) = x168;
    StateMachine<ItemMenu>::Execute* execute3 = mStepMachine.mExecute;
    field<f32>(execute3, 0x10) = x169;
    field<f32>(execute3, 0x14) = x170;
    StateMachine<ItemMenu>::Exit* exit3 = mStepMachine.mExit;
    field<f32>(exit3, 0x10) = x171;
    field<f32>(exit3, 0x14) = x172;
    ((StateMachineBase*)&mStepMachine)->setName(3, "cStep_DropXY");
    f32 x177 = data_006A5318;
    f32 x178 = data_006A531C;
    f32 x179 = data_006A52E0;
    f32 x180 = flt(data_006A52E4);
    f32 x181 = data_006A5310;
    f32 x182 = data_006A5314;
    field<u8>(b94, 0x0) = 3;
    StateMachine<ItemMenu>::Enter* enter4 = mStepMachine.mEnter;
    field<f32>(enter4, 0x18) = x181;
    field<f32>(enter4, 0x1C) = x182;
    StateMachine<ItemMenu>::Execute* execute4 = mStepMachine.mExecute;
    field<f32>(execute4, 0x18) = x177;
    field<f32>(execute4, 0x1C) = x178;
    StateMachine<ItemMenu>::Exit* exit4 = mStepMachine.mExit;
    field<f32>(exit4, 0x18) = x179;
    field<f32>(exit4, 0x1C) = x180;
    ((StateMachineBase*)&mStepMachine)->setName(4, "cStep_SetItem");
    f32 x187 = data_006A5328;
    f32 x188 = data_006A532C;
    f32 x189 = data_006A52E0;
    f32 x190 = flt(data_006A52E4);
    f32 x191 = data_006A5320;
    f32 x192 = data_006A5324;
    field<u8>(b94, 0x0) = 4;
    StateMachine<ItemMenu>::Enter* enter5 = mStepMachine.mEnter;
    field<f32>(enter5, 0x20) = x191;
    field<f32>(enter5, 0x24) = x192;
    StateMachine<ItemMenu>::Execute* execute5 = mStepMachine.mExecute;
    field<f32>(execute5, 0x20) = x187;
    field<f32>(execute5, 0x24) = x188;
    StateMachine<ItemMenu>::Exit* exit5 = mStepMachine.mExit;
    field<f32>(exit5, 0x20) = x189;
    field<f32>(exit5, 0x24) = x190;
    ((StateMachineBase*)&mStepMachine)->setName(5, "cStep_EndDrop");
    f32 x197 = data_006A5338;
    f32 x198 = data_006A533C;
    f32 x199 = data_006A52E0;
    f32 x200 = flt(data_006A52E4);
    f32 x201 = data_006A5330;
    f32 x202 = data_006A5334;
    field<u8>(b94, 0x0) = 5;
    StateMachine<ItemMenu>::Enter* enter6 = mStepMachine.mEnter;
    field<f32>(enter6, 0x28) = x201;
    field<f32>(enter6, 0x2C) = x202;
    StateMachine<ItemMenu>::Execute* execute6 = mStepMachine.mExecute;
    field<f32>(execute6, 0x28) = x197;
    field<f32>(execute6, 0x2C) = x198;
    StateMachine<ItemMenu>::Exit* exit6 = mStepMachine.mExit;
    field<f32>(exit6, 0x28) = x199;
    field<f32>(exit6, 0x2C) = x200;
    ((StateMachineBase*)&mStepMachine)->setName(6, "cStep_Config");
    f32 x207 = data_006A5340;
    f32 x208 = data_006A5344;
    f32 x209 = data_006A5348;
    f32 x210 = data_006A534C;
    f32 x211 = data_006A5350;
    f32 x212 = data_006A5354;
    field<u8>(b94, 0x0) = 6;
    StateMachine<ItemMenu>::Enter* enter7 = mStepMachine.mEnter;
    field<f32>(enter7, 0x30) = x207;
    field<f32>(enter7, 0x34) = x208;
    StateMachine<ItemMenu>::Execute* execute7 = mStepMachine.mExecute;
    field<f32>(execute7, 0x30) = x209;
    field<f32>(execute7, 0x34) = x210;
    StateMachine<ItemMenu>::Exit* exit7 = mStepMachine.mExit;
    field<f32>(exit7, 0x30) = x211;
    field<f32>(exit7, 0x34) = x212;
    ((StateMachineBase*)&mStepMachine)->setName(7, "cStep_SlotSelectX");
    f32 x217 = data_006A5360;
    f32 x218 = data_006A5364;
    f32 x219 = data_006A5358;
    f32 x220 = data_006A535C;
    f32 x221 = data_006A52E0;
    f32 x222 = flt(data_006A52E4);
    field<u8>(b94, 0x0) = 7;
    StateMachine<ItemMenu>::Enter* enter8 = mStepMachine.mEnter;
    field<f32>(enter8, 0x38) = x219;
    field<f32>(enter8, 0x3C) = x220;
    StateMachine<ItemMenu>::Execute* execute8 = mStepMachine.mExecute;
    field<f32>(execute8, 0x38) = x217;
    field<f32>(execute8, 0x3C) = x218;
    StateMachine<ItemMenu>::Exit* exit8 = mStepMachine.mExit;
    field<f32>(exit8, 0x38) = x221;
    field<f32>(exit8, 0x3C) = x222;
    ((StateMachineBase*)&mStepMachine)->setName(8, "cStep_SlotSelectY");
    f32 x227 = data_006A5370;
    f32 x228 = data_006A5374;
    f32 x229 = data_006A52E0;
    f32 x230 = flt(data_006A52E4);
    f32 x231 = data_006A5368;
    f32 x232 = data_006A536C;
    field<u8>(b94, 0x0) = 8;
    StateMachine<ItemMenu>::Enter* enter9 = mStepMachine.mEnter;
    field<f32>(enter9, 0x40) = x231;
    field<f32>(enter9, 0x44) = x232;
    StateMachine<ItemMenu>::Execute* execute9 = mStepMachine.mExecute;
    field<f32>(execute9, 0x40) = x227;
    field<f32>(execute9, 0x44) = x228;
    StateMachine<ItemMenu>::Exit* exit9 = mStepMachine.mExit;
    field<f32>(exit9, 0x40) = x229;
    field<f32>(exit9, 0x44) = x230;
    ((StateMachineBase*)&mStepMachine)->setName(9, "cStep_SlotDecide");
    f32 x237 = data_006A5380;
    f32 x238 = data_006A5384;
    f32 x239 = data_006A52E0;
    f32 x240 = flt(data_006A52E4);
    f32 x241 = data_006A5378;
    f32 x242 = data_006A537C;
    field<u8>(b94, 0x0) = 9;
    StateMachine<ItemMenu>::Enter* enter10 = mStepMachine.mEnter;
    field<f32>(enter10, 0x48) = x241;
    field<f32>(enter10, 0x4C) = x242;
    StateMachine<ItemMenu>::Execute* execute10 = mStepMachine.mExecute;
    field<f32>(execute10, 0x48) = x237;
    field<f32>(execute10, 0x4C) = x238;
    StateMachine<ItemMenu>::Exit* exit10 = mStepMachine.mExit;
    field<f32>(exit10, 0x48) = x239;
    field<f32>(exit10, 0x4C) = x240;
    ((StateMachineBase*)&mStepMachine)->setName(0xA, "cStep_SlotOut");
    f32 x247 = data_006A52E0;
    f32 x248 = flt(data_006A52E4);
    f32 x249 = data_006A5390;
    f32 x250 = data_006A5394;
    f32 x251 = data_006A5388;
    f32 x252 = data_006A538C;
    field<u8>(b94, 0x0) = 0xA;
    StateMachine<ItemMenu>::Enter* enter11 = mStepMachine.mEnter;
    field<f32>(enter11, 0x50) = x251;
    field<f32>(enter11, 0x54) = x252;
    StateMachine<ItemMenu>::Execute* execute11 = mStepMachine.mExecute;
    field<f32>(execute11, 0x50) = x249;
    field<f32>(execute11, 0x54) = x250;
    StateMachine<ItemMenu>::Exit* exit11 = mStepMachine.mExit;
    field<f32>(exit11, 0x50) = x247;
    field<f32>(exit11, 0x54) = x248;
    ((StateMachineBase*)&mStepMachine)->setName(0xB, "cStep_SlotCancel");
    f32 x257 = data_006A53A0;
    f32 x258 = data_006A53A4;
    f32 x259 = data_006A52E0;
    f32 x260 = flt(data_006A52E4);
    f32 x261 = data_006A5398;
    f32 x262 = data_006A539C;
    field<u8>(b94, 0x0) = 0xB;
    StateMachine<ItemMenu>::Enter* enter12 = mStepMachine.mEnter;
    field<f32>(enter12, 0x58) = x261;
    field<f32>(enter12, 0x5C) = x262;
    StateMachine<ItemMenu>::Execute* execute12 = mStepMachine.mExecute;
    field<f32>(execute12, 0x58) = x257;
    field<f32>(execute12, 0x5C) = x258;
    StateMachine<ItemMenu>::Exit* exit12 = mStepMachine.mExit;
    field<f32>(exit12, 0x58) = x259;
    field<f32>(exit12, 0x5C) = x260;
    ((StateMachineBase*)&mStepMachine)->setName(0xC, "cStep_GetDemo");
    f32 x267 = data_006A53B0;
    f32 x268 = data_006A53B4;
    f32 x269 = data_006A52E0;
    f32 x270 = flt(data_006A52E4);
    f32 x271 = data_006A53A8;
    f32 x272 = data_006A53AC;
    field<u8>(b94, 0x0) = 0xC;
    StateMachine<ItemMenu>::Enter* enter13 = mStepMachine.mEnter;
    field<f32>(enter13, 0x60) = x271;
    field<f32>(enter13, 0x64) = x272;
    StateMachine<ItemMenu>::Execute* execute13 = mStepMachine.mExecute;
    field<f32>(execute13, 0x60) = x267;
    field<f32>(execute13, 0x64) = x268;
    StateMachine<ItemMenu>::Exit* exit13 = mStepMachine.mExit;
    field<f32>(exit13, 0x60) = x269;
    field<f32>(exit13, 0x64) = x270;
    ((StateMachineBase*)&mStepMachine)->setName(0xD, "cStep_Effect");
    f32 x277 = data_006A52E0;
    f32 x278 = flt(data_006A52E4);
    f32 x279 = data_006A53C0;
    f32 x280 = data_006A53C4;
    f32 x281 = data_006A53B8;
    f32 x282 = data_006A53BC;
    field<u8>(b94, 0x0) = 0xD;
    StateMachine<ItemMenu>::Enter* enter14 = mStepMachine.mEnter;
    field<f32>(enter14, 0x68) = x281;
    field<f32>(enter14, 0x6C) = x282;
    StateMachine<ItemMenu>::Execute* execute14 = mStepMachine.mExecute;
    field<f32>(execute14, 0x68) = x279;
    field<f32>(execute14, 0x6C) = x280;
    StateMachine<ItemMenu>::Exit* exit14 = mStepMachine.mExit;
    field<f32>(exit14, 0x68) = x277;
    field<f32>(exit14, 0x6C) = x278;
    ((StateMachineBase*)&mStepMachine)->setName(0xE, "cStep_GetLost");
    f32 x287 = data_006A53D0;
    f32 x288 = data_006A53C8;
    f32 x289 = data_006A52E0;
    f32 x290 = data_006A53CC;
    f32 x291 = data_006A53D4;
    f32 x292 = flt(data_006A52E4);
    field<u8>(b94, 0x0) = 0xE;
    StateMachine<ItemMenu>::Enter* enter15 = mStepMachine.mEnter;
    field<f32>(enter15, 0x70) = x288;
    field<f32>(enter15, 0x74) = x290;
    StateMachine<ItemMenu>::Execute* execute15 = mStepMachine.mExecute;
    field<f32>(execute15, 0x70) = x287;
    field<f32>(execute15, 0x74) = x291;
    StateMachine<ItemMenu>::Exit* exit15 = mStepMachine.mExit;
    field<f32>(exit15, 0x70) = x289;
    field<f32>(exit15, 0x74) = x292;
    ((StateMachineBase*)&mStepMachine)->setName(0xF, "cStep_BarDemo");
    f32 x297 = data_006A53E0;
    f32 x298 = data_006A53E4;
    s32 v96 = data_006A53E8;
    f32 x299 = data_006A53EC;
    f32 x300 = data_006A53D8;
    f32 x301 = data_006A53DC;
    field<u8>(b94, 0x0) = 0xF;
    StateMachine<ItemMenu>::Enter* enter16 = mStepMachine.mEnter;
    field<f32>(enter16, 0x78) = x300;
    field<f32>(enter16, 0x7C) = x301;
    StateMachine<ItemMenu>::Execute* execute16 = mStepMachine.mExecute;
    field<f32>(execute16, 0x78) = x297;
    field<f32>(execute16, 0x7C) = x298;
    StateMachine<ItemMenu>::Exit* exit16 = mStepMachine.mExit;
    field<s32>(exit16, 0x78) = v96;
    field<f32>(exit16, 0x7C) = x299;
    ((StateMachineBase*)&mStepMachine)->setName(16, "cStep_None");
    StateMachine<ItemMenu>::Enter* enter17 = mStepMachine.mEnter;
    f32 x306 = data_006A52E0;
    f32 x307 = flt(data_006A52E4);
    f32 x308 = data_006A53F4;
    f32 x309 = data_006A53F8;
    f32 x310 = data_006A53FC;
    field<f32>(enter17, 0x80) = data_006A53F0;
    field<f32>(enter17, 0x84) = x308;
    StateMachine<ItemMenu>::Execute* execute17 = mStepMachine.mExecute;
    field<f32>(execute17, 0x80) = x309;
    field<f32>(execute17, 0x84) = x310;
    StateMachine<ItemMenu>::Exit* exit17 = mStepMachine.mExit;
    field<f32>(exit17, 0x80) = x306;
    field<f32>(exit17, 0x84) = x307;
    field<u8>(b94, 0x0) = 5;
    func_0066E870(&mStateMachine, this, (u8*)b94);
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Idle");
    f32 x319 = data_006A5400;
    f32 x320 = data_006A5404;
    f32 x321 = data_006A5408;
    f32 x322 = data_006A540C;
    f32 x323 = data_006A5410;
    f32 x324 = data_006A5414;
    field<u8>(b94, 0x0) = 0;
    StateMachine<ItemMenu>::Enter* enter18 = mStateMachine.mEnter;
    field<f32>(enter18, 0x0) = x319;
    field<f32>(enter18, 0x4) = x320;
    StateMachine<ItemMenu>::Execute* execute18 = mStateMachine.mExecute;
    field<f32>(execute18, 0x0) = x321;
    field<f32>(execute18, 0x4) = x322;
    StateMachine<ItemMenu>::Exit* exit18 = mStateMachine.mExit;
    field<f32>(exit18, 0x0) = x323;
    field<f32>(exit18, 0x4) = x324;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_Select");
    f32 x329 = data_006A5418;
    f32 x330 = data_006A541C;
    f32 x331 = data_006A5420;
    f32 x332 = data_006A5424;
    f32 x333 = data_006A5428;
    f32 x334 = data_006A542C;
    field<u8>(b94, 0x0) = 1;
    StateMachine<ItemMenu>::Enter* enter19 = mStateMachine.mEnter;
    field<f32>(enter19, 0x8) = x329;
    field<f32>(enter19, 0xC) = x330;
    StateMachine<ItemMenu>::Execute* execute19 = mStateMachine.mExecute;
    field<f32>(execute19, 0x8) = x331;
    field<f32>(execute19, 0xC) = x332;
    StateMachine<ItemMenu>::Exit* exit19 = mStateMachine.mExit;
    field<f32>(exit19, 0x8) = x333;
    field<f32>(exit19, 0xC) = x334;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_Slot");
    f32 x339 = data_006A5430;
    f32 x340 = data_006A5434;
    f32 x341 = data_006A5438;
    f32 x342 = data_006A543C;
    f32 x343 = data_006A5440;
    f32 x344 = data_006A5444;
    field<u8>(b94, 0x0) = 2;
    StateMachine<ItemMenu>::Enter* enter20 = mStateMachine.mEnter;
    field<f32>(enter20, 0x10) = x339;
    field<f32>(enter20, 0x14) = x340;
    StateMachine<ItemMenu>::Execute* execute20 = mStateMachine.mExecute;
    field<f32>(execute20, 0x10) = x341;
    field<f32>(execute20, 0x14) = x342;
    StateMachine<ItemMenu>::Exit* exit20 = mStateMachine.mExit;
    field<f32>(exit20, 0x10) = x343;
    field<f32>(exit20, 0x14) = x344;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_Show");
    f32 x349 = data_006A5448;
    f32 x350 = data_006A544C;
    f32 x351 = data_006A5450;
    f32 x352 = data_006A5454;
    f32 x353 = data_006A5458;
    f32 x354 = data_006A545C;
    field<u8>(b94, 0x0) = 3;
    StateMachine<ItemMenu>::Enter* enter21 = mStateMachine.mEnter;
    field<f32>(enter21, 0x18) = x349;
    field<f32>(enter21, 0x1C) = x350;
    StateMachine<ItemMenu>::Execute* execute21 = mStateMachine.mExecute;
    field<f32>(execute21, 0x18) = x351;
    field<f32>(execute21, 0x1C) = x352;
    StateMachine<ItemMenu>::Exit* exit21 = mStateMachine.mExit;
    field<f32>(exit21, 0x18) = x353;
    field<f32>(exit21, 0x1C) = x354;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_Out");
    s32 v110 = data_006A5468;
    s32 v111 = data_006A546C;
    s32 v112 = data_006A5460;
    s32 v113 = data_006A5464;
    s32 v114 = data_006A5470;
    s32 v115 = data_006A5474;
    field<u8>(b94, 0x0) = 4;
    StateMachine<ItemMenu>::Enter* enter22 = mStateMachine.mEnter;
    field<s32>(enter22, 0x20) = v112;
    field<s32>(enter22, 0x24) = v113;
    StateMachine<ItemMenu>::Execute* execute22 = mStateMachine.mExecute;
    field<s32>(execute22, 0x20) = v110;
    field<s32>(execute22, 0x24) = v111;
    StateMachine<ItemMenu>::Exit* exit22 = mStateMachine.mExit;
    field<s32>(exit22, 0x20) = v114;
    field<s32>(exit22, 0x24) = v115;
    mStateMachine.change(0);
}

bool isWindowTouched(void* windowFocusMgr, LayoutWindow* window)
{
    s32 v = field<s32>(windowFocusMgr, 0x18);
    if (v != 0) {
        if (window) {
            s32 v2 = (u32)v > (u32)(v - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4) : 0;
            if ((u32)v2 != (u32)(s32)window) return false;
        }
        u8 v3 = field<u8>((u32)v > (u32)(v - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4) : 0, 0x70);
        s32 v4 = sPadMgr->mPads[v3].mBase.mPointerFlag & 1;
        if (v4 != 0) v4 = 1;
        return v4;
    }
    return false;
}

nw::lyt::Pane* AnimLayout::findPane(const sead::SafeString& name)
{
    nw::lyt::Pane* rootPane = mLayout->mRootPane;
    return rootPane->findPaneByName(name.cstr(), true);
}

void func_00573720(S_00573720* a0, S_00573720_* a1)
{
    S_00573720_10C* s_00573720_10C = a0->unk10C;
    a1->unk0 = flt(s_00573720_10C->unk54);
    a1->unk4 = flt(s_00573720_10C->unk64);
}

s32 func_005880A8(SoundMgr* a0, const sead::SafeString& a1, s32 a2, f32 f0)
{
    s32 v2;
    SoundHandle* soundHandle2 = (SoundHandle*)a2;
    SoundHandle soundHandle;
    SEPlayer* sEPlayer = a0->mSEPlayer;
    if (!soundHandle2) soundHandle2 = &soundHandle;
    SndObj* sndObj = sEPlayer->play(a1);
    if (!sndObj) {
        v2 = 0;
    } else {
        SoundHandle* soundHandle9 = soundHandle2;
        v2 = 1;
        if (soundHandle9) soundHandle9->set(sndObj);
        f32 x5 = f0 * 0.0025f;
        if (x5 < -0.6f) {
            x5 = -0.6f;
        } else if (x5 > 0.6f) {
            x5 = 0.6f;
        }
        soundHandle2->setPan(0, x5);
    }
    return v2;
}

void func_0058D7B8(MenuMgr* a0, S_00573720_* a1)
{
    MainSystemBase* mainSystemBase = a0->mMainSystemBase;
    if (!mainSystemBase) return;
    func_00573720((S_00573720*)mainSystemBase, a1);
}

S_0066E870* func_0066E870(StateMachine<ItemMenu>* a0, ItemMenu* a1, u8* a2)
{
    u8 a22 = *a2;
    a0->mStateNum = a22;
    a0->mOwner = a1;
    void* p = operator new[](a22 * 16);
    a0->mEnter = (StateMachine<ItemMenu>::Enter*)p;
    a0->mExecute = (StateMachine<ItemMenu>::Execute*)((u8*)p + a0->mStateNum * 8);
    if (a22 << 1 > 0) {
        s32 v2 = (s32)((u8*)p + -0x8);
        if ((a22 << 1 & 1) != 0) {
            v2 += 8;
            copy<2>((void*)v2, (void*)data_006A5498);
        }
        s32 v3 = a22 << 1 >> 1;
        if (v3 != 0) {
            do {
                s32 v4 = v2 + 8;
                v2 += 16;
                v3--;
                copy<2>((void*)v4, (void*)data_006A5498);
                copy<2>((void*)v2, (void*)data_006A5498);
            } while (v3 != 0);
        }
    }
    u8 stateNum = a0->mStateNum;
    void* p2 = operator new[](stateNum << 3);
    a0->mExit = (StateMachine<ItemMenu>::Exit*)p2;
    if (stateNum > 0) {
        p2 = (u8*)p2 + -0x8;
        if ((stateNum & 1) != 0) {
            p2 = (u8*)p2 + 0x8;
            copy<2>(p2, (void*)&data_006A52E0);
        }
        s32 v6 = stateNum >> 1;
        if (v6 != 0) {
            do {
                s32 v7 = (s32)((u8*)p2 + 0x8);
                p2 = (u8*)p2 + 0x10;
                s32 v8 = data_006A52E4;
                v6--;
                field<s32>(v7, 0x0) = bits(data_006A52E0);
                field<s32>(v7, 0x4) = v8;
                copy<2>(p2, (void*)&data_006A52E0);
            } while (v6 != 0);
        }
    }
    u8 a23 = *a2;
    if (a23 > 0) {
        p2 = operator new[](a23 * 0x24 + 8, NULL, 4);
        if (p2) {
            field<s32>(p2, 0x0) = 0x24;
            field<s32>(p2, 0x4) = a23;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p2 + 0x8, (void*)&func_0010BDF0, 0x24, a23);
            p2 = (u8*)p2 + 0x8;
        }
        if (p2) {
            field<s32>(a0, 0x8) = a23;
            field<s32>(a0, 0xC) = (s32)p2;
        }
    }
    return (S_0066E870*)p2;
}
