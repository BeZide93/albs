#include "Layout/InOutWidget.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/CurrentHeartIcon.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/ShortCutItem.hpp"
#include "Input/ControllerBase.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/ButtonWidget.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnalogTimer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DestinationIcon.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileSelectBtnSelected.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemDragTypes.hpp"
#include "Menu/ItemGuide.hpp"
#include "Menu/ItemGuideMask.hpp"
#include "Menu/ItemGuideMode.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemPanelTypes.hpp"
#include "Menu/ItemSelectFrame.hpp"
#include "Menu/ItemSliderTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapArrowButton.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Menu/SelectWarpPointArrow.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Minigame/Stadium.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 sShortCutItemOrder[29];
extern s32 data_006A63EC;
extern s32 data_006A63F0;
extern s32 data_0071356C;

void ButtonWidget::executeStanby()
{
    u16 flags = mTouchArea->mFlags;
    if ((flags & 8) == 0) {
        if ((flags & 2) == 0) return;
    } else {
        mTouchAnim.play(1.0f);
    }
    mStateMachine.change(cState_Select);
}

void ButtonWidget::enterStanby()
{
    mIsDecided = false;
    mReleaseAnim.play(1.0f);
}

void InOutWidget::startInCancel()
{
    AnimLayoutTrack* tracks;
    if (mInLayout && mInAnim >= 0) {
        bool v = ((LayoutAnim*)&mInMode)->isPlaying();
        if (!v) {
            AnimLayout* layout = mLayout;
            s16 inAnim = mInAnim;
            s32 v3 = layout->mTrackNum;
            layout->play(inAnim, ((u32)v3 > (u32)inAnim ? &layout->mTracks[inAnim] : layout->mTracks)->mEndFrame, -((u32)v3 > (u32)inAnim ? &layout->mTracks[inAnim] : layout->mTracks)->mRate);
            return;
        }
        AnimLayout* layout2 = mLayout;
        s32 inAnim2 = mInAnim;
        s32 v5 = layout2->mTrackNum;
        s32 v6 = inAnim2;
        if ((u32)v5 > (u32)v6) {
            s32 v7 = inAnim2 * 7;
            inAnim2 *= 7;
            tracks = (AnimLayoutTrack*)((u8*)layout2->mTracks + v7 * 8);
        } else {
            tracks = layout2->mTracks;
        }
        field<f32>((u32)v5 > (u32)v6 ? (u8*)layout2->mTracks + inAnim2 * 8 : (u8*)(layout2->mTracks), 0x1C) = -tracks->mRate;
    }
}

// Played backwards from frame 0, the animation starts at its end.
AnimLayoutTrack* AnimLayout::play(s32 index, f32 frame, f32 rate)
{
    AnimLayoutTrack* tracks = mTracks;
    if ((u32)mTrackNum > (u32)index) tracks = &tracks[index];
    if (!tracks->mIsPlaying || tracks->mFrame != frame || tracks->mRate != rate) {
        if (!(0.0f <= rate) && frame == 0.0f) {
            f32 endFrame = tracks->mEndFrame;
            tracks->mPrevFrame = endFrame;
            tracks->mFrame = endFrame;
        } else {
            tracks->mPrevFrame = frame;
            tracks->mFrame = frame;
        }
        tracks->mRate = rate;
        tracks->mLoopCount = 0;
        tracks->mTransform->mFrame = frame;
        tracks->mIsChanged = true;
        tracks->mIsPlaying = true;
    }
    return tracks;
}

// Shows the widget at once if it is just about to appear.
bool InOutWidget::skipIn()
{
    s32 v;
    if ((u8)mNextState != 1) {
        v = 0;
    } else {
        if ((u8)mState != 1) startIn();
        ((LayoutAnim*)&mInMode)->finish();
        mNextState = 3;
        startWait();
        mState = (u8)mNextState;
        v = 1;
    }
    return v;
}

bool InOutWidget::isInDone()
{
    s32 v;
    s16 inAnim = mInAnim;
    if (inAnim >= 0) {
        AnimLayout* layout = mLayout;
        AnimLayoutTrack* tracks = layout->mTracks;
        if ((u32)layout->mTrackNum > (u32)inAnim) tracks = &tracks[inAnim];
        if (tracks->mIsPlaying) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

void InOutWidget::startIn()
{
    LayoutWidget::startIn();
    ((LayoutAnim*)&mInMode)->play(1.0f);
}

void MainSystemBase::onShortCutShown()
{
    mShortCutButton->requestIn();
}

s32 InOutWidget::requestIn()
{
    s32 nextState = mNextState;
    s8 state = mState;
    if (nextState == 4) {
        if (state != 4) startOut();
        ((LayoutAnim*)&mOutMode)->finish();
        onHidden();
        mNextState = 0;
        mState = 0;
    } else if (nextState == 2) {
        if (state != 2) startInCancel();
        ((LayoutAnim*)&mInMode)->finish();
        onHidden();
        mNextState = 0;
        mState = 0;
    } else if (state != 0 || nextState != 0) {
        return nextState;
    }
    nextState = 1;
    mNextState = nextState;
    return nextState;
}

bool InOutWidget::isOutDone()
{
    s32 v;
    s16 outAnim = mOutAnim;
    if (outAnim >= 0) {
        AnimLayout* layout = mLayout;
        AnimLayoutTrack* tracks = layout->mTracks;
        if ((u32)layout->mTrackNum > (u32)outAnim) tracks = &tracks[outAnim];
        if (tracks->mIsPlaying) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

void InOutWidget::startOut()
{
    ((LayoutAnim*)&mOutMode)->play(1.0f);
}

bool InOutWidget::isInCancelDone()
{
    s32 v;
    s16 inAnim = mInAnim;
    if (inAnim >= 0) {
        AnimLayout* layout = mLayout;
        AnimLayoutTrack* tracks = layout->mTracks;
        if ((u32)layout->mTrackNum > (u32)inAnim) tracks = &tracks[inAnim];
        if (tracks->mIsPlaying) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

void InOutWidget::onHidden()
{
    LayoutWidget::onHidden();
    AnimLayout* layout = mLayout;
    if (!layout) return;
    layout->stopAll();
}

InOutWidget::InOutWidget()
{
    mInMode = 0;
    mInAnim = -1;
    mInFrame = 0.0f;
    mInLayout = NULL;
    mOutMode = 0;
    mOutAnim = -1;
    mOutFrame = 0.0f;
    mOutLayout = NULL;
}

void LayoutAnim::showLastFrame()
{
    AnimLayoutTrack* tracks;
    AnimLayoutTrack* tracks2;
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            layout->play(index, 0.0f, 0.0f);
            AnimLayout* layout2 = mLayout;
            s16 index2 = mIndex;
            if ((u32)layout2->mTrackNum > (u32)index2) {
                tracks = &layout2->mTracks[index2];
                tracks2 = &layout2->mTracks[index2];
            } else {
                tracks = layout2->mTracks;
                tracks2 = layout2->mTracks;
            }
            s32 endFrame = bits(tracks->mEndFrame);
            tracks2->mFrame = flt(endFrame);
            layout = (AnimLayout*)tracks2->mTransform;
            field<s32>(layout, 0x10) = endFrame;
        }
    }
}

// Lights up the panels of the rows that the slider puts in the shortcut list.
void ItemMenu::markShortCutPanels()
{
    s32 i = 0;
    s32 v = (u32)(5 - mSlider->mIndex << 0x18) >> 0x16;
    if (v > 0) {
        do {
            ItemPanel** p = &mPanels[safeIndex(i, 0x14)];
            if ((*p)->mHasItem) {
                ItemPanel* panels = mPanels[safeIndex(i, 0x14)];
                panels->mIsSelected = true;
                if (((u8)panels->mState != 0 || (u8)panels->mNextState != 0) && (u8)panels->mStateMachine.mState == 0) {
                    panels->mEmptyAnim.showLastFrame();
                    panels->mIcon.setSelected(1);
                }
            }
            i++;
        } while (i < v);
        if (i >= 0x14) goto L46;
    }
    do {
        ItemPanel** p2 = &mPanels[safeIndex(i, 0x14)];
        if ((*p2)->mHasItem) {
            ItemPanel* panels2 = mPanels[safeIndex(i, 0x14)];
            panels2->mIsSelected = false;
            if (((u8)panels2->mState != 0 || (u8)panels2->mNextState != 0) && (u8)panels2->mStateMachine.mState == 0) {
                panels2->mEmptyAnim.showFirstFrame();
                panels2->mIcon.setSelected(0);
            }
        }
        i++;
    } while (i < 0x14);
L46:;
    ((LayoutAnim*)((u8*)this + 0x1DC))->setFrame((f32)(u32)mSlider->mIndex);
}

void LayoutAnim::setFrame(f32 frame)
{
    f32 x = frame;
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            layout->play(index, 0.0f, 0.0f);
            AnimLayout* layout2 = mLayout;
            s16 index2 = mIndex;
            s32 trackNum = layout2->mTrackNum;
            f32 endFrame = ((u32)trackNum > (u32)index2 ? &layout2->mTracks[index2] : layout2->mTracks)->mEndFrame;
            if (x < 0.0f) {
                x = 0.0f;
            } else if (x > endFrame) {
                x = endFrame;
            }
            AnimLayoutTrack* animLayoutTrack2 = (u32)trackNum > (u32)index2 ? &layout2->mTracks[index2] : layout2->mTracks;
            animLayoutTrack2->mFrame = x;
            layout = (AnimLayout*)animLayoutTrack2->mTransform;
            field<f32>(layout, 0x10) = x;
        }
    }
}

void CurrentHeartIcon::enterDown()
{
    mHeartFlags &= ~4;
    mLifeAnim.stop();
    s32 v3 = (mLife << 1) - 1;
    mLifeAnim.mLayout = mLayout;
    mLifeAnim.mIndex = v3;
    mLifeAnim.mMode = 0;
    mLifeAnim.play(mLifeAnimRate);
}

// mMode: 0 plays forward, 1 shows the first frame, 2 plays backward, 3 shows the last frame, 4 starts at mFrame.
AnimLayoutTrack* LayoutAnim::play(f32 rate)
{
    AnimLayout* layout2;
    s16 index2;
    AnimLayoutTrack* tracks;
    AnimLayout* layout3;
    s32 index3;
    s32 v5;
    s32 v6;
    AnimLayoutTrack* tracks2;
    AnimLayoutTrack* tracks3;
    f32 endFrame;
    nw::lyt::AnimTransformBasic* transform;
    s16 index4;
    s32 frame;
    AnimLayout* layout4;
    AnimLayoutTrack* animLayoutTrack5;
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            switch ((s16)mMode) {
            case 0:
                return layout->play(index, 0.0f, rate);
            case 1:
                layout->play(index, 0.0f, 0.0f);
                layout2 = mLayout;
                index2 = mIndex;
                tracks = layout2->mTracks;
                if ((u32)layout2->mTrackNum > (u32)index2) tracks = &tracks[index2];
                tracks->mFrame = 0.0f;
                layout = (AnimLayout*)tracks->mTransform;
                field<f32>(layout, 0x10) = 0.0f;
                break;
            case 2:
                return layout->play(index, ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mEndFrame, -rate);
            case 3:
                layout->play(index, 0.0f, 0.0f);
                layout3 = mLayout;
                index3 = mIndex;
                v5 = layout3->mTrackNum;
                v6 = index3;
                if ((u32)v5 > (u32)v6) {
                    s32 v7 = index3 * 7;
                    index3 *= 7;
                    tracks2 = (AnimLayoutTrack*)((u8*)layout3->mTracks + v7 * 8);
                } else {
                    tracks2 = layout3->mTracks;
                }
                tracks3 = layout3->mTracks;
                endFrame = tracks2->mEndFrame;
                if ((u32)v5 > (u32)v6) tracks3 = (AnimLayoutTrack*)((u8*)tracks3 + index3 * 8);
                tracks3->mFrame = endFrame;
                transform = tracks3->mTransform;
                transform->mFrame = endFrame;
                return (AnimLayoutTrack*)transform;
            case 4:
                if (!(rate >= 0.0f)) {
                    layout->play(index, ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mEndFrame, -rate);
                } else {
                    layout->play(index, 0.0f, rate);
                }
                index4 = mIndex;
                frame = bits(mFrame);
                layout4 = mLayout;
                animLayoutTrack5 = (u32)layout4->mTrackNum > (u32)index4 ? &layout4->mTracks[index4] : layout4->mTracks;
                animLayoutTrack5->mFrame = flt(frame);
                animLayoutTrack5->mTransform->mFrame = flt(frame);
                return (AnimLayoutTrack*)frame;
            default:
                break;
            }
        }
    }
    return (AnimLayoutTrack*)layout;
}

void nw::lyt::Pane::appendChild(nw::lyt::Pane* child)
{
    mChildren.insert(&mChildren.mNode, &child->mLink);
    child->mParent = this;
    child->mFlags = child->mFlags & 0xEF | 16;
}

void nw::lyt::Pane::insertChild(nw::lyt::Pane* next, nw::lyt::Pane* child)
{
    mChildren.insert(&next->mLink, &child->mLink);
    child->mParent = this;
    child->mFlags = child->mFlags & 0xEF | 16;
}

void nw::lyt::Pane::removeChild(nw::lyt::Pane* child)
{
    mChildren.erase(&child->mLink);
    child->mParent = NULL;
}

void func_00421E00(S_00421E00_* a0, S_00421E00* a1)
{
    sead::Vector3f vector;
    s32 v6;
    s32 v5;
    nw::lyt::Pane* pane = a0->unk1C->unk0->unk10;
    nw::lyt::Pane* pane2 = pane;
    s32 v = 0;
    nw::lyt::Pane* pane3 = a1->unk1C->unk0->unk10;
    if ((u32)(s32)pane2 != (u32)v) {
        pane2 = pane3;
        v = 0;
    }
    if ((u32)(s32)pane2 != (u32)v) {
        f32 x = pane->mTranslate.x;
        f32 y = pane->mTranslate.y;
        vector.z = pane->mTranslate.z;
        vector.x = x;
        vector.y = y;
        pane->setTranslate(&pane3->mTranslate);
        pane3->setTranslate(&vector);
        S_00421E00__1C* s_00421E00__1C = a0->unk1C;
        s_00421E00__1C->unk70 |= 2;
        S_00421E00_1C* s_00421E00_1C = a1->unk1C;
        s_00421E00_1C->unk70 |= 2;
        nw::lyt::Pane* pane4 = pane->mParent;
        nw::lyt::Pane* pane5 = pane3->mParent;
        if (pane4 && pane5) {
            s32 v4 = 0;
            nw::ut::internal::LinkListNode* next = pane4->mChildren.mNode.mNext;
            if (next != &pane4->mChildren.mNode) {
                for (;;) {
                    if (a0->unk5C.isEqual((const char*)((u8*)next + 0x7C))) {
                        v5 = 1;
                    } else {
                        v5 = 0;
                    }
                    if (v5 != 0) break;
                    next = next->mNext;
                    if (next == &pane4->mChildren.mNode) goto L67;
                }
                nw::ut::internal::LinkListNode* next2 = next->mNext;
                if (next2 != &pane4->mChildren.mNode) v4 = (s32)((u8*)next2 + -0x4);
            }
        L67:;
            nw::lyt::Pane* pane6 = NULL;
            nw::ut::internal::LinkListNode* next3 = pane5->mChildren.mNode.mNext;
            if (next3 != &pane5->mChildren.mNode) {
                for (;;) {
                    if (a1->unk5C.isEqual((const char*)((u8*)next3 + 0x7C))) {
                        v6 = 1;
                    } else {
                        v6 = 0;
                    }
                    if (v6 != 0) break;
                    next3 = next3->mNext;
                    if (next3 == &pane5->mChildren.mNode) goto L9B;
                }
                nw::ut::internal::LinkListNode* next4 = next3->mNext;
                if (next4 != &pane5->mChildren.mNode) pane6 = (nw::lyt::Pane*)((u8*)next4 + -0x4);
            }
        L9B:;
            pane4->removeChild(pane);
            pane5->removeChild(pane3);
            nw::lyt::Pane* pane7 = (nw::lyt::Pane*)v4;
            if (!pane7) {
                pane4->appendChild(pane3);
            } else {
                pane4->insertChild(pane7, pane3);
            }
            if (!pane6) {
                pane5->appendChild(pane);
                return;
            }
            pane5->insertChild(pane6, pane);
        }
    }
}

void func_0043C0F0(S_0043C0F0* a0)
{
    FieldMap* fieldMap = a0->unk154;
    if (fieldMap && (u32)a0->unk148 == (u32)(s32)fieldMap) {
        fieldMap->closeControls();
        return;
    }
    DungeonMap* dungeonMap = a0->unk150;
    if (!dungeonMap || (u32)a0->unk148 != (u32)(s32)dungeonMap) return;
    dungeonMap->disableTouch();
}

void func_0043C694(MainSystemBase* a0)
{
    a0->mBaseAnim.mLayout = a0->mLayout;
    a0->mBaseAnim.mIndex = 0x12;
    a0->mBaseAnim.mMode = 2;
    a0->mBaseAnim.play(1.0f);
}

void MainSystemBase::showButtons()
{
    mCollectAnim.stop();
    mItemAnim.stop();
    if ((mShownFlags & 1) == 0) {
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 0xB;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xF;
        mItemAnim.mMode = 0;
    } else {
        if ((u16)mBellAnim.mIndex != 7) {
            mBellAnim.stop();
            mBellAnim.mLayout = mLayout;
            mBellAnim.mIndex = 7;
            mBellAnim.mMode = 0;
            mBellAnim.play(1.0f);
        }
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 9;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xD;
        mItemAnim.mMode = 0;
    }
    mCollectAnim.play(1.0f);
    s32 v9 = data_006A63EC;
    s32 v10 = data_006A63F0;
    mAnimDelegate.mOwner = this;
    mAnimDelegate.mFunction[0] = v9;
    mAnimDelegate.mFunction[1] = v10;
    mShowAnim = &mItemAnim;
    mShowDelegate = &mAnimDelegate;
    if (&mItemAnim) mItemAnim.play(1.0f);
    mAnimStep = 1;
}

void MainSystemBase::onButtonsShown()
{
    sead::Vector2f vector;
    f32 x;
    mBellButton->requestIn();
    mCollectButton->requestIn();
    mItemButton->requestIn();
    bool v7 = mItemMenu->isGuideOnButton();
    if (v7) {
        vector.x = 94.0f;
        vector.y = -108.0f;
        mItemMenu->guideToItem(&vector, (mShownFlags & 1) != 0 ? 1 : 0);
    }
}

void func_0043D830(S_0043D830* a0)
{
    FieldMap* fieldMap = a0->unk154;
    if (fieldMap && (u32)a0->unk148 == (u32)(s32)fieldMap) {
        fieldMap->openControls();
        return;
    }
    DungeonMap* dungeonMap = a0->unk150;
    if (!dungeonMap || (u32)a0->unk148 != (u32)(s32)dungeonMap) return;
    dungeonMap->enableTouch();
}

void FieldMap::closeControls()
{
    mIsTouchDisabled = true;
    if (!mKinStaButton->mIsOn) {
        mScopeInAnim.stop();
        mScopeOutAnim.play(1.0f);
        mScopeButton->setTouchable(false);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 v7 = 0;
        if (v7 != 0) v7 = 1;
        touchArea->mPane = NULL;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = v7 != 0 ? flags | 64 : flags & ~64;
        mMapSwitch->requestClose();
        if ((u8)mPinStockNum != 0) hidePinBase();
        for (s32 i = 0; i < 4; i++) {
            mArrows[safeIndex(i, 4)]->requestClose();
        }
    }
    mKinStaInAnim.stop();
    mKinStaOutAnim.play(1.0f);
    mKinStaButton->setTouchable(false, false);
    mIsWarpRequested = false;
}

void FieldMap::executeEndWarp()
{
    s16 index = mSetMapAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    if (!mKinStaButton->mIsOn) {
        s16 index2 = mScopeInAnim.mIndex;
        if (index2 >= 0) {
            AnimLayoutTrack* animLayoutTrack2 = (u32)layout->mTrackNum > (u32)index2 ? &layout->mTracks[index2] : layout->mTracks;
            if (animLayoutTrack2->mIsPlaying) return;
        }
    }
    mPriority = 0x84;
    mWindow->sortWidgets();
    if (!mKinStaButton->mIsOn) {
        if (!mIsArea) {
            mStateMachine.change(cState_Field);
        } else {
            mStateMachine.change(cState_Area);
        }
        showMarkers();
        bool v9 = sEventMgr->isFlagOn(0x20A);
        if (v9) {
            MapSwitchButton* mapSwitch = mMapSwitch;
            if ((u8)mapSwitch->mState == 0 && (u8)mapSwitch->mNextState == 0) mapSwitch->mNextState = 1;
        }
    } else {
        mStateMachine.change(cState_Kinsta);
        sMenuMgr->showLinkChecker();
    }
    mIsWarpEndRequested = false;
}

void FieldMap::updateTouchViewport()
{
    nw::lyt::Pane* mapTouchPane = mMapTouchPane;
    if (mapTouchPane && mLayout->mLayout) {
        f32 m = mapTouchPane->mGlobalMtx.m[0][3];
        f32 m2 = mapTouchPane->mGlobalMtx.m[1][3];
        f32 x = mapTouchPane->mSize.x * mapTouchPane->mGlobalMtx.m[0][0] * 0.5f;
        f32 x2 = mapTouchPane->mSize.y * mapTouchPane->mGlobalMtx.m[1][1] * 0.5f;
        f32 x3 = m + (x + 160.0f);
        f32 x4 = m - x + 160.0f;
        f32 x5 = m2 + (x2 + 120.0f);
        f32 x6 = m2 - x2 + 120.0f;
        if (!(x3 > x4)) {
            mTouchViewport.mMin.x = x3;
            mTouchViewport.mMax.x = x4;
        } else {
            mTouchViewport.mMin.x = x4;
            mTouchViewport.mMax.x = x3;
        }
        if (x6 < x5) {
            mTouchViewport.mMin.y = x6;
            mTouchViewport.mMax.y = x5;
        } else {
            mTouchViewport.mMin.y = x5;
            mTouchViewport.mMax.y = x6;
        }
    }
}

void FieldMap::turnOffKinStaButton()
{
    MapKinStaButton* kinStaButton = mKinStaButton;
    if (!kinStaButton->mIsOn) return;
    kinStaButton->turnOff(true);
    kinStaButton->mOffAnim.play(1.0f);
}

void FieldMap::resetState()
{
    s8 state = mStateMachine.mState;
    if (state == 2) {
        enterArea();
        if ((u8)mPinStockNum != 0) goto L12;
    } else {
        if (state != 0) {
            sMenuMgr->showLinkChecker();
            return;
        }
        enterField();
        if ((u8)mPinStockNum != 0) goto L12;
    }
    resetPinBaseHidden();
    goto L19;
L12:;
    resetPinBase();
L19:;
    showMarkers();
}

void FieldMap::showMarkers()
{
    sMenuMgr->showPins();
    for (s32 i = 0; i < 0x14; i++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        void* p = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(p, 0x6C) != 0) {
            ((u32)ptrNum > (u32)i ? (InOutWidget*)mStuckPins.mPtrs[i] : NULL)->requestIn();
            field<u8>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0xF) = 0x15 - i;
            field<u8>(field<s32>((u32)mStuckPins.mPtrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL, 0x14), 0x14) = mTouchArea->mPriority - i - 1;
        }
    }
    mWindow->sortWidgets();
    mWindow->sortTouchAreas();
}

void FieldMap::executeAreaAnim()
{
    RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(sEventMgr->mCurrent);
    if (roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_NextStage) {
        scrollToPlayer();
        if (mScrollFramesLeft <= 0.0f) mScrollFramesLeft = 1.0f;
        updateArrows();
    }
    if (mScrollFramesLeft == 0.0f) {
        s16 index = mZoomAnim.mIndex;
        AnimLayout* layout = mLayout;
        if (index >= 0) {
            AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
            if (animLayoutTrack->mIsPlaying) goto L40;
        }
        mStateMachine.change(cState_Area);
    }
L40:;
    mNeedsSlitUpdate = true;
}

void FieldMap::enterArea()
{
    f32 x;
    mIsArea = true;
    mZoomAnim.showLastFrame();
    mScroll.x = mTargetScroll.x;
    mScroll.y = mTargetScroll.y;
    mScrollFramesLeft = 0.0f;
    if ((u8)mState != 4 || (u8)mNextState != 4) {
        if (!mIsTouchDisabled) {
            mScopeOutAnim.stop();
            mScopeInAnim.showLastFrame();
            mScopeOutAnim.stop();
            mScopeInAnim.showLastFrame();
            mTouchArea->reset();
            TouchArea* touchArea = mTouchArea;
            s32 mapTouchPane = (s32)mMapTouchPane;
            touchArea->mPane = (nw::lyt::Pane*)mapTouchPane;
            if (mapTouchPane != 0) mapTouchPane = 1;
            u16 flags = touchArea->mFlags;
            touchArea->mFlags = mapTouchPane != 0 ? flags | 64 : flags & ~64;
            for (s32 i = 0; i < 4; i++) {
                MapArrowButton* arrows = mArrows[safeIndex(i, 4)];
                if ((u8)arrows->mState == 0) {
                    s32 v12 = (u8)arrows->mNextState;
                    if (v12 == 0) {
                        s32 v13 = (u8)i;
                        if (v13 == 0) {
                            if (mScroll.y <= -163.0f) goto L53;
                        } else if (v13 == 1) {
                            if (mScroll.y >= 163.0f) goto L53;
                        } else if (v13 == 2) {
                            if (mScroll.x >= 163.0f) goto L53;
                        } else if (v13 == 3 && mScroll.x <= -163.0f) {
                            goto L53;
                        }
                        mArrows[safeIndex(i, 4)]->mNextState = 1;
                    }
                }
            L53:;
            }
            if ((u8)mPinStockNum != 0) showPinBase();
            mScopeButton->setTouchable(true);
            mKinStaButton->setTouchable(true, false);
            MapSwitchButton* mapSwitch = mMapSwitch;
            if ((u8)mapSwitch->mStateMachine.mState == cState_FieldAnim) mapSwitch->mStateMachine.change(MapSwitchButton::cState_Idle);
        }
        if ((u8)mState != 0 || (u8)mNextState != 0) {
            sMenuMgr->showLinkChecker();
            sMenuMgr->reopenDestinationIcons();
            sMenuMgr->reopenRaceGoalIcon();
        }
        mScrollVelocity.x = 0.0f;
        mScrollVelocity.y = 0.0f;
        mDoubleTapTimer = 0;
    }
}

void FieldMap::enterWarp()
{

}

void FieldMap::setMapTexture(s32 index, nw::lyt::Pane* pane, s32 isOtherWorld)
{
    nw::lyt::TextureInfo textureInfo;
    s32 r12;
    s32 r7;
    s32 r9;
    s32 v19;
    s32 v12;
    s32 memory = (s32)(isOtherWorld != 0 ? mOtherWorldMapResource : mMapResource);
    if (memory != 0) {
        memory = field<s32>(memory, 0xC4);
        if (memory != 0) {
            memory = field<s32>(memory, 0x30);
            if (field<u16>(memory, 0x28) != 0) {
                s32 v = 0;
                s32 v2 = v;
                s32 v3 = v;
                s32 v4 = field<s32>(field<s32>(memory, 0x24), index * 4);
                s32 v5 = field<s32>(v4, 0x0);
                s32 v6 = v5;
                s32 v7 = v5 + (field<s32>(v4, 0x4) << 2);
                memory = 1;
                if (v5 != v7) {
                    s32 v8 = field<s32>(v5, 0x4);
                    r9 = (u32)r9 >> 16 << 16 | (u16)v8;
                    r12 = v6;
                    s32 v9 = (r7 & ~0xFF | memory) & ~0xFF00 | (u32)(v8 << 0xC) >> 0x1C << 8 & 0xFF00;
                    s32 v10 = (u32)v8 >> 0x1F;
                    s32 v11 = (u32)(v8 << 4) >> 0x18;
                    if (v10 != 0) v10 = 1;
                    v6 = v5 + (v11 << 2) + 8;
                    if ((u32)v6 >= (u32)v7) v6 = v7;
                    v12 = (v9 & ~0xFF0000 | v11 << 16 & 0xFF0000) & 0xFFFFFF | v10 << 0x18;
                    if (v6 != v7) {
                        s32 v13 = (v6 - v5) * 0x20000000;
                        if ((s32)((u32)v13 >> 0x1F) != 0) v6 += 4;
                    }
                } else {
                    v12 = r7 & ~0xFF;
                }
                if ((s8)v12 != 0) {
                    do {
                        s32 v14 = (u16)r9;
                        if (v14 == 0x82) {
                            s32 v15 = field<s32>(r12, 0x0);
                            v2 = (u16)v15;
                            v = (u32)v15 >> 16;
                        } else if (v14 == 0x85) {
                            v3 = field<s32>(r12, 0x0) << 3;
                        }
                        if (v6 != v7) {
                            r12 = v6;
                            s32 v16 = field<s32>(v6, 0x4);
                            s32 v17 = (u32)(v16 << 4) >> 0x18;
                            r9 = (u16)v16 | (u32)r9 >> 16 << 16;
                            v12 = ((v12 & (-0x10000) | 1 | (u32)(v16 << 0xC) >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v17 << 16 & 0xFF0000) & 0xFFFFFF | (u32)v16 >> 0x1F << 0x18;
                            v6 = v6 + (v17 << 2) + 8;
                            if ((u32)v7 <= (u32)v6) v6 = v7;
                            if (v6 != v7) {
                                s32 v18 = (v6 - v5) * 0x20000000;
                                if ((s32)((u32)v18 >> 0x1F) != 0) v6 += 4;
                            }
                        } else {
                            v12 &= ~0xFF;
                        }
                        memory = (s8)v12;
                    } while (memory != 0);
                    if (v3 != 0) {
                        switch (field<u8>(v4, 0x18)) {
                        case 0:
                            v19 = 9;
                            break;
                        case 1:
                            v19 = 6;
                            break;
                        case 2:
                            v19 = 7;
                            break;
                        case 3:
                            v19 = 5;
                            break;
                        case 4:
                            v19 = 8;
                            break;
                        case 5:
                            v19 = 3;
                            break;
                        case 6:
                            v19 = 4;
                            break;
                        case 7:
                            v19 = 0;
                            break;
                        case 8:
                            v19 = 1;
                            break;
                        case 9:
                            v19 = 2;
                            break;
                        case 10:
                            v19 = 0x12;
                            break;
                        case 12:
                            v19 = 0xA;
                            break;
                        case 13:
                            v19 = 0xB;
                            break;
                        case 11: default:
                            v19 = 0x13;
                            break;
                        }
                        textureInfo.mWidth = 0;
                        textureInfo.mHeight = 0;
                        field<s32>(&textureInfo, 0x4) = (u16)v | v2 << 16;
                        textureInfo.mBufferWidth = 0;
                        textureInfo.mBufferHeight = 0;
                        textureInfo.mTexture = 1;
                        field<s32>(&textureInfo, 0xC) = (u16)v | v2 << 16;
                        textureInfo.mAddress = v3;
                        textureInfo.mFormat = v19;
                        textureInfo.unk9 = 0;
                        nw::lyt::Material* material = pane->getMaterial(0);
                        memory = (s32)material->mMemory;
                        ((nw::lyt::TexMap*)memory)->set(&textureInfo);
                        material->mFlags &= 0xFB;
                    }
                }
            }
        }
    }
}

void FieldMap::executeEndKinsta()
{
    s32 v = 1;
    s32 ptrNum = mStuckPins.mPtrNum;
    for (s32 i = 0; i < 0x14; i++) {
        void* p = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(p, 0xD) != 3 || field<u8>(p, 0xE) != 3) {
            void* p2 = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
            if (field<u8>(p2, 0x6C) != 0) {
                v = 0;
                break;
            }
        }
    }
    bool v2 = sMenuMgr->isKinStaWindowReady();
    if (v2) sMenuMgr->requestCloseKinStaWindow();
    if (mScrollFramesLeft <= 0.0f && sMenuMgr->isKinStaWindowClosed() && !mScopeInAnim.isPlaying()) {
        MapSwitchButton* mapSwitch = mMapSwitch;
        if (((u8)mapSwitch->mState != 1 || (u8)mapSwitch->mNextState != 1) && v != 0) {
            if (!mIsArea) {
                mStateMachine.change(cState_Field);
                return;
            }
            mStateMachine.change(cState_Area);
        }
    }
}

void FieldMap::executeFieldAnim()
{
    s16 index = mZoomAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) goto L12;
    }
    mStateMachine.change(cState_Field);
L12:;
    mNeedsSlitUpdate = true;
}

void FieldMap::enterField()
{
    f32 x;
    mIsArea = false;
    mIsZoomedByStage = false;
    mZoomAnim.mMode = 0;
    mZoomAnim.showFirstFrame();
    if ((u8)mState != 4 || (u8)mNextState != 4) {
        if (!mIsTouchDisabled) {
            mScopeOutAnim.stop();
            mScopeInAnim.showLastFrame();
            mKinStaOutAnim.stop();
            mKinStaInAnim.showLastFrame();
            mTouchArea->reset();
            TouchArea* touchArea = mTouchArea;
            s32 mapTouchPane = (s32)mMapTouchPane;
            touchArea->mPane = (nw::lyt::Pane*)mapTouchPane;
            if (mapTouchPane != 0) mapTouchPane = 1;
            u16 flags = touchArea->mFlags;
            touchArea->mFlags = mapTouchPane != 0 ? flags | 64 : flags & ~64;
            if ((u8)mPinStockNum != 0) showPinBase();
            mScopeButton->setTouchable(true);
            mKinStaButton->setTouchable(true, false);
            MapSwitchButton* mapSwitch = mMapSwitch;
            if ((u8)mapSwitch->mStateMachine.mState == cState_FieldAnim) mapSwitch->mStateMachine.change(MapSwitchButton::cState_Idle);
        }
        if ((u8)mState != 0 || (u8)mNextState != 0) {
            sMenuMgr->showLinkChecker();
            sMenuMgr->reopenDestinationIcons();
            sMenuMgr->reopenRaceGoalIcon();
        }
        mTargetScroll.x = 0.0f;
        mTargetScroll.y = 0.0f;
        mScroll.x = 0.0f;
        mScroll.y = 0.0f;
        mScrollFramesLeft = 0.0f;
        mDoubleTapTimer = 0;
    }
}

void FieldMap::enterEndWarp()
{
    f32 x;
    mSetWarpAnim.stop();
    mSetMapAnim.play(1.0f);
    func_0043C694(sMenuMgr->mMainSystemBase);
    mKinStaOutAnim.stop();
    mKinStaInAnim.play(1.0f);
    if (mKinStaButton->mIsOn) return;
    if (mIsArea) {
        mZoomAnim.mMode = 0;
        mZoomAnim.play(1.0f);
        mStartScroll.x = mScroll.x;
        mStartScroll.y = mScroll.y;
        mTargetScroll = mAreaScroll;
        mScrollFramesLeft = 24.0f;
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
    }
    mScopeOutAnim.stop();
    mScopeInAnim.play(1.0f);
}

void FieldMap::executeStartKinsta()
{
    if (sMenuMgr->isKinStaWindowClosed() && (sMenuMgr->isItemSelectionDone() || mIsDisabledForKinsta) && sMenuMgr->isItemTutorialClosed() && sMenuMgr->isCollectMenuClosed()) sMenuMgr->openKinStaWindow();
    if (sMenuMgr->isKinStaWindowReady()) mStateMachine.change(cState_Kinsta);
}

void FieldMap::disableTouch()
{
    mIsTouchDisabled = true;
    if (!mKinStaButton->mIsOn) {
        mScopeButton->setTouchable(false);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 v4 = 0;
        if (v4 != 0) v4 = 1;
        touchArea->mPane = NULL;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = v4 != 0 ? flags | 64 : flags & ~64;
        mMapSwitch->setTouchable(false);
        if ((u8)mPinStockNum != 0) {
            TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
            pinBaseTouchArea->mFlags &= ~64;
        }
    }
    mKinStaButton->setTouchable(false, false);
    mIsWarpRequested = false;
}

void FieldMap::openControls()
{
    mIsTouchDisabled = false;
    if (!mKinStaButton->mIsOn) {
        mScopeOutAnim.stop();
        mScopeInAnim.play(1.0f);
        mScopeButton->setTouchable(true);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 mapTouchPane = (s32)mMapTouchPane;
        touchArea->mPane = (nw::lyt::Pane*)mapTouchPane;
        if (mapTouchPane != 0) mapTouchPane = 1;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = mapTouchPane != 0 ? flags | 64 : flags & ~64;
        bool v7 = sEventMgr->isFlagOn(0x20A);
        if (v7) mMapSwitch->requestIn();
        if ((u8)mPinStockNum != 0) showPinBase();
        s8 state = mStateMachine.mState;
        if (state == 2 || state == 1) updateArrows();
    }
    mKinStaOutAnim.stop();
    mKinStaInAnim.play(1.0f);
    mKinStaButton->setTouchable(true, false);
}

void FieldMap::hidePinBase()
{
    updatePinStock();
    TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
    s32 v3 = 0;
    if (v3 != 0) v3 = 1;
    pinBaseTouchArea->mPane = NULL;
    u16 flags = pinBaseTouchArea->mFlags;
    pinBaseTouchArea->mFlags = v3 != 0 ? flags | 64 : flags & ~64;
    mPinBaseTouchArea->reset();
    if ((u8)mPinStockAnim.mMode != 2 && mPinStockAnim.getFrame() != 0) return;
    mPinStockAnim.mMode = 0;
    mPinStockAnim.play(1.0f);
    bool v6 = mLeaveBaseAnim.isPlaying();
    if (!v6) {
        mBackToBaseAnim.stop();
        mLeaveBaseAnim.showFirstFrame();
        mBaseValidAnim.mMode = 0;
        mBaseValidAnim.play(1.0f);
    } else {
        mBackToBaseAnim.stop();
        mBaseValidAnim.showFirstFrame();
    }
    mPinValidAnim.mMode = 0;
    mPinValidAnim.play(1.0f);
}

void func_0044F468(S_0044F468* a0)
{
    a0->unk9A = 1;
    a0->unk18 |= 64;
}

void func_0044F480(S_0044F468* a0)
{
    a0->unk9A = 0;
    a0->unk18 &= ~64;
}

void SelectWarpPoint::clearPoint()
{
    copyText(&mPrevPointName, mPointName, -1);
    mPointName.format(L"");
    *((char16*)mNextPointName.mStringTop) = 0;
    mStateMachine.change(cState_TouchOut);
}

// Puts the chosen items on the buttons and hides the list.
void ItemShortCut::close()
{
    if ((u8)mState == 0 && (u8)mNextState == 0) return;
    if ((u8)mStateMachine.mState != cState_Decide) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        sPlayerMgr2->setButtonItem(mButton, mButtonItem);
        sPlayerMgr2->setButtonItem(mOtherButton, mOtherButtonItem);
        sMenuMgr->mCounterDisplay->mStateMachine.change(2);
        sMenuMgr->onItemShortCutClose();
    }
    requestClose();
    sMenuMgr->endItemShortCut();
    skipOut();
}

bool ItemShortCut::decide()
{
    s32 v;
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        v = 1;
    } else if ((u8)mStateMachine.mState != cState_Hold) {
        v = 0;
    } else {
        mStateMachine.change(cState_Decide);
        v = 1;
    }
    return v;
}

void ItemShortCut::setItems(sead::PtrArrayImpl* items, bool isLong)
{
    s32 b38[1];
    mItemNum = 0;
    mFirstItem = 0;
    field<u8>(b38, 0x1) = 1;
    void** p = &items->mPtrs[items->mPtrNum];
    for (s32 v = 0; v < 0x1D; v++) {
        void** ptrs = items->mPtrs;
        u8 sShortCutItemOrder2 = sShortCutItemOrder[v];
        while (ptrs != p) {
            if (getUsableItemIconKind((ItemId)(s8)field<s32>(*ptrs, 0x0)) == sShortCutItemOrder2) {
                field<u8>(b38, 0x0) = field<s32>(*ptrs, 0x0);
                s32 itemNum = mItemNum;
                s32 itemNumMax = mItemNumMax;
                if (itemNum < itemNumMax) {
                    mItemNum = itemNum + 1;
                    ShortCutItem* items2 = mItems;
                    s32 v2 = itemNum + mFirstItem;
                    if (v2 >= itemNumMax) v2 -= itemNumMax;
                    field<u16>(items2, v2 * 2) = field<u16>(b38, 0x0);
                }
            }
            ptrs = &ptrs[1];
        }
    }
    field<u8>(b38, 0x0) = 0xFF;
    s32 itemNum2 = mItemNum;
    s32 itemNumMax2 = mItemNumMax;
    if (itemNumMax2 > itemNum2) {
        mItemNum = itemNum2 + 1;
        s32 v3 = itemNum2 + mFirstItem;
        ShortCutItem* items3 = mItems;
        if (itemNumMax2 <= v3) v3 -= itemNumMax2;
        field<u16>(items3, v3 * 2) = field<u16>(b38, 0x0);
    }
    s32 itemNum3 = mItemNum;
    if (itemNum3 >= 7) {
        if (isLong) return;
        itemNum3 = 0x15 - itemNum3;
        if (itemNum3 < 4) return;
        itemNum3 = 4;
    } else {
        itemNum3 = 0xA - itemNum3;
        if (itemNum3 <= 0) return;
    }
    s32 v4 = itemNum3 + 1;
    field<u8>(b38, 0x1) = 0;
    s32 i = 1;
    if (v4 > 1) {
        u16 v5 = field<u16>(b38, 0x0);
        do {
            s32 itemNum4 = mItemNum;
            s32 itemNumMax3 = mItemNumMax;
            itemNum3 = (s32)&mItems;
            if (itemNumMax3 > itemNum4) {
                field<s32>(itemNum3, 0xC) = itemNum4 + 1;
                s32 v6 = field<s32>(itemNum3, 0x0);
                s32 v7 = itemNum4 + field<s32>(itemNum3, 0x8);
                if (v7 >= itemNumMax3) v7 -= itemNumMax3;
                itemNum3 = v6 + (v7 << 1);
                field<u16>(itemNum3, 0x0) = v5;
            }
            i++;
        } while (i < v4);
    }
}

void WarpButton::enterWait()
{
    mIsSelected = false;
    mPriority = 0x78;
    mWindow->sortWidgets();
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
    mBalloon->requestClose();
    mIsTouched = false;
    mIsTouchCanceled = false;
}

void WarpButton::executeWait()
{
    f32 x;
    u16 flags;
    mIsTouchCanceled = false;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L30;
    } else if (touchArea->mTouchFrames != 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L30;
    } else {
        mBalloon->requestIn();
        mBalloon->setPoint(mMessageFile, mMessageLabel, mPosition.x, mPosition.y);
        mBalloon->mWaitAnim.showFirstFrame();
        sMenuMgr->showWarpPoint(mMessageFile, mMessageLabel, cWarpPointScroll_None);
        mPriority = 0x64;
        mWindow->sortWidgets();
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 0;
        mAnim.mMode = 0;
        mAnim.play(1.0f);
        mIsTouched = true;
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L30;
    }
    if ((flags & 32) == 0 && ((flags & 8) != 0 || !mIsTouched)) return;
    mBalloon->requestClose();
    func_0051B404(sMenuMgr);
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 2;
    mAnim.play(1.0f);
    mIsTouched = false;
    mIsTouchCanceled = true;
    return;
L30:;
    mStateMachine.change(cState_Decide);
}

void MapSwitchButton::enterIdle()
{
    mPushAnim.mLayout = mLayout;
    mPushAnim.mIndex = 1;
    mPushAnim.mMode = 1;
    mPushAnim.play(1.0f);
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    mTouchArea->reset();
}

void MapSwitchButton::enterPush()
{
    mPushAnim.mLayout = mLayout;
    mPushAnim.mIndex = 1;
    mPushAnim.mMode = 0;
    mPushAnim.play(1.0f);
}

void MapSwitchButton::setTouchable(bool isTouchable)
{
    u16* p;
    s32 v3;
    if (!isTouchable || !sEventMgr->isFlagOn(0x20A)) {
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        p = &touchArea->mFlags;
        v3 = touchArea->mFlags & ~64;
    } else {
        TouchArea* touchArea2 = mTouchArea;
        p = &touchArea2->mFlags;
        v3 = touchArea2->mFlags | 64;
    }
    *p = v3;
}

void MapSwitchButton::enterInvalid()
{
    mPushAnim.stop();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mTouchArea->reset();
}

void MapSwitchButton::executePop()
{
    if ((mTouchArea->mFlags & 8) == 0) {
        if (!mPushAnim.isPlaying()) mStateMachine.change(cState_Idle);
    } else {
        mPushAnim.finish();
        mStateMachine.change(cState_Push);
    }
}

void MapSwitchButton::executeIdle()
{
    if ((mTouchArea->mFlags & 8) == 0) return;
    mStateMachine.change(cState_Push);
}

void func_00472E5C(InOutWidget* a0)
{
    a0->requestIn();
}

void FileSelectBtn::enterWait()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 7;
    mAnim.mMode = 0;
    mAnim.showLastFrame();
}

void FileSelectBtn::executeWait()
{
    u16 flags = mTouchArea->mFlags;
    if ((flags & 8) == 0) {
        if ((flags & 16) == 0) {
            if ((mTouchArea->mFlags & 32) != 0) goto L37;
        } else {
            mStateMachine.change(cState_Decide);
        }
    } else {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 2;
        mAnim.mMode = 0;
        mAnim.showLastFrame();
        nw::lyt::Pane* pane = mLayout->findPane(sFileSelectFramePaneName);
        sFileSelectLayoutMgr->moveCursor(pane);
        if ((u8)mStateMachine.mState == cState_Wait) sFileSelectLayoutMgr->showFile(mFile);
        TouchArea* touchArea = mTouchArea;
        if ((touchArea->mFlags & 8) == 0) {
            if ((mTouchArea->mFlags & 32) != 0) goto L37;
        } else if (touchArea->mTouchFrames != 0) {
            if ((mTouchArea->mFlags & 32) != 0) goto L37;
        } else {
            playSE(sead::SafeString("SE_S_SELECT"), NULL);
            if ((mTouchArea->mFlags & 32) != 0) goto L37;
        }
    }
    return;
L37:;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void InOutWidget::func_00477784()
{
    if (field<s8>(this, 0x30B) >= 0) return;
    ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(0xE);
}

void InOutWidget::func_004777AC()
{
    s32 v8;
    s32 v10;
    s32 v12;
    if (field<u8>(this, 0x114) != 0 && func_0058DEB8((S_0058DEB8*)sMenuMgr) == 0) {
        u8 v2 = field<u8>(this, 0x114);
        if (v2 == 1) {
            sMenuMgr->showItemMessage(field<s8>(this, 0x115), field<s8>(this, 0x116));
        } else {
            if (v2 != 2) goto L1C;
            func_0051BDF0(sMenuMgr);
        }
        field<u8>(this, 0x114) = 0;
    }
L1C:;
    s8 v7 = field<s8>(this, 0xF4);
    if ((u32)(v7 - 2) > 3) {
        v8 = (s32)((u8*)this + 0xF0);
        s32 v9 = field<s32>(this, 0x10C);
        v10 = v9 + (v7 << 3);
        s32 v11 = field<s32>(v9, v7 * 8 + 0x4);
        v12 = field<s32>(this, 0x104) + (v11 >> 1);
        if ((v11 & 1) == 0) goto L38;
    } else {
        s32 v13 = field<s32>(this, 0x1FC);
        if (field<u8>(v13, 0xD) == 3) {
            if (field<u8>(v13, 0xE) != 3) {
                v8 = (s32)((u8*)this + 0xF0);
                s32 v14 = field<s32>(this, 0x10C);
                v10 = v14 + (v7 << 3);
                s32 v15 = field<s32>(v14, v7 * 8 + 0x4);
                v12 = field<s32>(this, 0x104) + (v15 >> 1);
                if ((v15 & 1) == 0) goto L38;
            } else if ((mTouchArea->mFlags & 4) != 0) {
                field<u8>(this, 0x30D) = 1;
                v8 = (s32)((u8*)this + 0xF0);
                s32 v16 = field<s32>(this, 0x10C);
                v10 = v16 + (v7 << 3);
                s32 v17 = field<s32>(v16, v7 * 8 + 0x4);
                v12 = field<s32>(this, 0x104) + (v17 >> 1);
                if ((v17 & 1) == 0) goto L38;
            } else {
                v8 = (s32)((u8*)this + 0xF0);
                s32 v18 = field<s32>(this, 0x10C);
                v10 = v18 + (v7 << 3);
                s32 v19 = field<s32>(v18, v7 * 8 + 0x4);
                v12 = field<s32>(this, 0x104) + (v19 >> 1);
                if ((v19 & 1) == 0) goto L38;
            }
        } else {
            v8 = (s32)((u8*)this + 0xF0);
            s32 v20 = field<s32>(this, 0x10C);
            v10 = v20 + (v7 << 3);
            s32 v21 = field<s32>(v20, v7 * 8 + 0x4);
            v12 = field<s32>(this, 0x104) + (v21 >> 1);
            if ((v21 & 1) == 0) goto L38;
        }
    }
    v10 = field<s32>(v10, 0x0) + field<s32>(v12, 0x0);
L38:;
    ((void (*)(s32))field<s32>(v10, 0x0))(v12);
    EventPlayer* eventPlayer = (EventPlayer*)field<s32>(v8, 0x10);
    s32 v24 = field<s32>(v8, 0x0) + 1;
    field<s32>(v8, 0x0) = v24;
    if (!eventPlayer) return;
    eventPlayer->update(true, (f32)(u32)v24);
}

// Returns the panel that the buttons moved to, or -1.
s32 ItemMenu::selectByButtons()
{
    s32 v18;
    ItemButton* buttonY;
    ItemSelectFrame* itemSelectFrame;
    s32 v19;
    s32 v20;
    s32 v = -1;
    s32 v2 = 0;
    LayoutWindow* window = mWindow;
    bool v3 = hasWindowFocus(sWindowFocusMgr, window);
    if (v3) {
        u8 padIndex = window->mPadIndex;
        sead::ControllerBase* controllerBase = &sPadMgr->mPads[padIndex].mBase;
        s32 selected = mSelected;
        if (selected >= 0) {
            s32 v4 = (u8)mSelectFrame.mState;
            s32 v5 = 0;
            if (v4 == v5) {
                v4 = (u8)mSelectFrame.mNextState;
                v5 = 0;
            }
            u32 padTrig = controllerBase->mPadTrig;
            if (v4 != v5) {
                if ((s32)(padTrig & 8) == 0) {
                    if ((s32)(padTrig & 16) == 0) goto LDC;
                } else {
                    ItemButton* buttonX = mButtonX;
                    if (buttonX->mIsEnabled) {
                        if ((u8)buttonX->mStateMachine.mState != 0xB) {
                            ItemPanel** p = &mPanels[safeIndex(selected, 0x14)];
                            if (!(*p)->mHasItem) return v;
                            s8 state = mPanels[safeIndex(selected, 0x14)]->mStateMachine.mState;
                            if (state == 2 || state == 3) return v;
                            mGrabbed = selected;
                            ItemPanel* panels = mPanels[safeIndex(selected, 0x14)];
                            panels->mStateMachine.change(ItemPanel::cState_Off);
                            panels->mStateAnim.finish();
                            s8 grabbed = mGrabbed;
                            ItemDrag* drag = mDrag;
                            ItemPanel* panels2 = mPanels[safeIndex(grabbed, 0x14)];
                            s8 item = panels2->mItem;
                            drag->mIcon.setItem(item, 0);
                            drag->mItem = item;
                            nw::lyt::Pane* rootPane = panels2->mLayout->mLayout->mRootPane;
                            drag->mTargetX = rootPane->mGlobalMtx.m[0][3];
                            drag->mTargetY = rootPane->mGlobalMtx.m[1][3];
                            drag->mStateMachine.change(ItemDrag::cState_Pick);
                            mSelected = 0x14;
                            mStepMachine.change(3);
                            ((TouchButton*)field<s32>(this, 0x1FC))->disableTouch();
                            itemSelectFrame = &mSelectFrame;
                            v18 = mSelectFrame.mPattern == 0 ? 7 : 5;
                            goto L6B;
                        }
                        if ((s32)(padTrig & 16) == 0) goto LDC;
                    } else if ((s32)(padTrig & 16) == 0) {
                        goto LDC;
                    }
                }
                buttonY = mButtonY;
                if (buttonY->mIsEnabled && (u8)buttonY->mStateMachine.mState != 0xB) {
                    ItemPanel** p2 = &mPanels[safeIndex(selected, 0x14)];
                    if (!(*p2)->mHasItem) return v;
                    s8 state2 = mPanels[safeIndex(selected, 0x14)]->mStateMachine.mState;
                    if (state2 == 2 || state2 == 3) return v;
                    mGrabbed = selected;
                    ItemPanel* panels3 = mPanels[safeIndex(selected, 0x14)];
                    panels3->mStateMachine.change(ItemPanel::cState_Off);
                    panels3->mStateAnim.finish();
                    s8 grabbed2 = mGrabbed;
                    ItemDrag* drag2 = mDrag;
                    ItemPanel* panels4 = mPanels[safeIndex(grabbed2, 0x14)];
                    s8 item2 = panels4->mItem;
                    drag2->mIcon.setItem(item2, 0);
                    drag2->mItem = item2;
                    nw::lyt::Pane* rootPane2 = panels4->mLayout->mLayout->mRootPane;
                    drag2->mTargetX = rootPane2->mGlobalMtx.m[0][3];
                    drag2->mTargetY = rootPane2->mGlobalMtx.m[1][3];
                    drag2->mStateMachine.change(ItemDrag::cState_Pick);
                    mSelected = 0x15;
                    mStepMachine.change(3);
                    ((TouchButton*)field<s32>(this, 0x1FC))->disableTouch();
                    mSelectFrame.mShowsAttention = false;
                    if ((u8)mSelectFrame.mState != 0 || (u8)mSelectFrame.mNextState != 0) {
                        if (true) {
                            mSelectFrame.mLoopButtonYAnim.stop();
                            mSelectFrame.mLayout->setPaneVisible(mSelectFrame.mAttentionPane, 0);
                        } else {
                            mSelectFrame.mLoopButtonYAnim.play(1.0f);
                        }
                    }
                    itemSelectFrame = &mSelectFrame;
                    v18 = mSelectFrame.mPattern == 0 ? 8 : 6;
                    goto L6B;
                }
            LDC:;
                v19 = selected;
                v20 = controllerBase->mPadRepeat | padTrig;
                if ((v20 & 0x880000) == 0) {
                    if ((v20 & 0x440000) == 0) {
                        if ((v20 & 0x110000) == 0) {
                            if ((v20 & 0x220000) != 0) {
                                selected = v19 + 1;
                                if ((selected & 3) == 0) selected -= 4;
                            }
                        } else {
                            selected = v19 - 1;
                            if ((3 & ~selected) == 0) selected += 4;
                        }
                    } else {
                        selected = v19 + 4;
                        if (selected >= 0x14) selected -= 0x14;
                    }
                } else {
                    selected = v19 - 4;
                    if (selected < 0) selected += 0x14;
                }
                if (v19 == selected) return v;
                v = selected;
                if ((s32)(padTrig & 0xFF0000) != 0) goto LFC;
                v2 = 1;
                goto LFC;
            L6B:;
                itemSelectFrame->mDecideAnim.mLayout = itemSelectFrame->mLayout;
                itemSelectFrame->mDecideAnim.mIndex = v18;
                itemSelectFrame->mDecideAnim.mMode = 0;
                itemSelectFrame->mDecideAnim.play(1.0f);
                return v;
            }
            if ((s32)(padTrig & 0xFF0000) == 0) return v;
            v = selected;
        LFC:;
            if (v < 0) return v;
        } else {
            if ((s32)(controllerBase->mPadTrig & 0xFF0000) == 0) return v;
            v = 16;
        }
        select(v, v2);
        mSelected = v;
        mLastSelected = v;
    }
    return v;
}

void func_00477CE4(ItemMenu* a0, s32 a1)
{
    const char* p;
    ItemButton* buttonX = NULL;
    s8 selected = a0->mSelected;
    if (selected == 0x14) buttonX = a0->mButtonX;
    if ((u32)selected >= 0x14) {
        if (selected != 0x14 && selected == 0x15) buttonX = a0->mButtonY;
    } else {
        buttonX = (ItemButton*)a0->mPanels[selected];
    }
    if (a1 == 0 || !buttonX) {
        f32 x15 = a0->unk29C;
        if (x15 < 1.0f) {
            f32 x16 = x15 + 0.01f;
            a0->unk29C = x16;
            if (x16 > 1.0f) x16 = 1.0f;
            a0->unk29C = x16;
        }
    } else {
        if (selected >= 0x14) {
            p = "SE_S_ITEM_POINT_BUTTON";
        } else {
            p = "SE_S_ITEM_POINT_CONTAINER";
            if (sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p))) {
                f32 x5 = a0->unk29C;
                if (x5 > 0.75f) {
                    f32 x6 = x5 - 0.1f;
                    a0->unk29C = x6;
                    if (x6 <= 0.75f) x6 = 0.75f;
                    a0->unk29C = x6;
                }
            }
        }
        if (!a0->unk2A0.isAttached() || func_005391C4((S_005391C4*)&a0->unk2A0) >= 2) {
            SoundHandle soundHandle;
            buttonX->playSE(sead::SafeString(p), &soundHandle);
            if (soundHandle.isAttached()) soundHandle.setVolume(0, a0->unk29C);
        }
    }
}

void InOutWidget::func_00477E94()
{

}

void func_00477E98(S_00477E98* a0)
{
    a0->unk200->unk20.change(ItemDrag::cState_Idle);
    ((ItemMenu*)a0)->placeCursor(a0->unk308);
    a0->unkF0.change(0);
}

void InOutWidget::func_00477ED0()
{
    ((InOutWidget*)field<s32>(this, 0x1F4))->requestIn();
    ((InOutWidget*)field<s32>(this, 0x1F8))->requestIn();
}

void InOutWidget::func_00477EEC()
{

}

void InOutWidget::func_00477EF0()
{
    if (field<u8>(field<s32>(this, 0x1F4), 0xF7) == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->getItemLevel(0x27) != 0) {
            s32 v = field<s32>(this, 0x1F4);
            if (field<u8>(v, 0x3C) == 0xC) ((StateMachine<ItemButton>*)(v + 0x38))->change(ItemButton::cState_Open);
        }
    }
    if (field<u8>(field<s32>(this, 0x1F8), 0xF7) == 0) {
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        if (sPlayerMgr3 && sPlayerMgr3->getItemLevel(0xC) != 0) {
            s32 v4 = field<s32>(this, 0x1F8);
            if (field<u8>(v4, 0x3C) == 0xC) ((StateMachine<ItemButton>*)(v4 + 0x38))->change(ItemButton::cState_Open);
        }
    }
    ((ItemMenu*)this)->updatePanels(false);
    ((ItemMenu*)this)->updateButtonItems();
}

void InOutWidget::func_00477FAC()
{
    ((InOutWidget*)field<s32>(this, 0x1F4))->requestClose();
    ((InOutWidget*)field<s32>(this, 0x1F8))->requestClose();
    ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(16);
}

void func_00477FD4(S_00477FD4* a0)
{
    if ((s32)a0->unkF0.mTimer >= 6) {
        s8 v = a0->unk30A;
        if ((u32)v < 0x14) {
            ((StateMachine<ItemPanel>*)(field<s32>(a0, v * 4 + 0x118) + 0x38))->change(ItemPanel::cState_On);
            a0->unk30A = 0xFF;
        }
        a0->unkF0.change(5);
    }
}

void InOutWidget::func_0047802C()
{
    if ((u32)(field<s8>(field<s32>(this, 0x1F4), 0x3C) - 1) <= 5) return;
    if ((u32)(field<s8>(field<s32>(this, 0x1F8), 0x3C) - 1) <= 5) return;
    ((StateMachine<ItemMenu>*)((u8*)this + 0xCC))->change(0);
}

void ItemMenu::prepareCourse()
{
    if (unk30F == 0) func_0047AF5C();
    if ((u8)mStateMachine.mState == 4) mStateMachine.change(0);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        if (!mGuideY) {
            Course course = sStageMgr2->mLocation.mCourse;
            if (course == cCourse_IndoorLight) {
                if (sStageMgr2->mLocation.mStage != 0) goto L29;
            } else if (course != cCourse_CaveLight || sStageMgr2->mLocation.mStage != 0x11) {
                goto L29;
            }
            ItemGuide* p = new ItemGuide();
            mGuideY = p;
            ((LayoutWindow*)p)->addToDrawList(4);
        }
    L29:;
        if (!mGuideX) {
            if (sStageMgr2->mLocation.mCourse == cCourse_IndoorLight && sStageMgr2->mLocation.mStage == 0) {
                ItemGuide* p2 = new ItemGuide();
                mGuideX = p2;
                ((LayoutWindow*)p2)->addToDrawList(4);
                if (mGuideX) goto L3F;
            }
            if (!mGuideY) return;
        }
    L3F:;
        if (!mGuideMask) {
            ItemGuideMask* p3 = new ItemGuideMask();
            mGuideMask = p3;
            ((LayoutWindow*)p3)->addToDrawList(4);
        }
    }
}

void func_0047819C(S_0047819C* a0)
{
    S_0047819C_214* s_0047819C_214 = a0->unk214;
    if (s_0047819C_214) s_0047819C_214->unk98 = 9;
}

void InOutWidget::func_004781B0(s32 a1)
{
    if (a1 != 1) return;
    sLayoutMgr->showCapture(true);
}

void InOutWidget::func_004781D0()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    func_0051B1F8(sMenuMgr);
}

void func_004781F0(ItemMenu* a0)
{
    sead::Vector2f vector;
    ItemDrag* drag;
    f32 m;
    f32 x;
    s8 grabbed = a0->mGrabbed;
    if (grabbed == 0x14) {
        ItemButton* buttonX = a0->mButtonX;
        s8 state = buttonX->mStateMachine.mState;
        if (state >= 8 && state != 0xA) buttonX->mStateMachine.change(ItemButton::cState_Hide);
        ItemButton* buttonX2 = a0->mButtonX;
        drag = a0->mDrag;
        s8 item = buttonX2->mItem;
        drag->mIcon.setItem(item, 0);
        drag->mItem = item;
        sead::Matrix34f* matrix34f = &buttonX2->mLayout->mLayout->mRootPane->mGlobalMtx;
        drag->mTargetX = matrix34f->m[0][3] - 3.0f;
        m = matrix34f->m[1][3];
    } else {
        if (grabbed == 0x15) {
            ItemButton* buttonY = a0->mButtonY;
            s8 state2 = buttonY->mStateMachine.mState;
            if (state2 >= 8 && state2 != 0xA) buttonY->mStateMachine.change(ItemButton::cState_Hide);
            ItemButton* buttonY2 = a0->mButtonY;
            drag = a0->mDrag;
            s8 item2 = buttonY2->mItem;
            drag->mIcon.setItem(item2, 0);
            drag->mItem = item2;
            sead::Matrix34f* matrix34f2 = &buttonY2->mLayout->mLayout->mRootPane->mGlobalMtx;
            drag->mTargetX = matrix34f2->m[0][3] - 3.0f;
            drag->mTargetY = matrix34f2->m[1][3];
            goto L5C;
        }
        ItemPanel* panels = a0->mPanels[safeIndex(grabbed, 0x14)];
        panels->mStateMachine.change(ItemPanel::cState_Off);
        panels->mStateAnim.finish();
        s8 grabbed2 = a0->mGrabbed;
        drag = a0->mDrag;
        ItemPanel* panels2 = a0->mPanels[safeIndex(grabbed2, 0x14)];
        s8 item3 = panels2->mItem;
        drag->mIcon.setItem(item3, 0);
        drag->mItem = item3;
        nw::lyt::Pane* rootPane = panels2->mLayout->mLayout->mRootPane;
        drag->mTargetX = rootPane->mGlobalMtx.m[0][3];
        m = rootPane->mGlobalMtx.m[1][3];
    }
    drag->mTargetY = m;
L5C:;
    drag->mStateMachine.change(ItemDrag::cState_Pick);
    a0->mDrag->playSE(sead::SafeString("SE_S_ITEM_HOLD"), &a0->unk2A0);
    a0->unk29C = 1.0f;
    a0->select(-1, 0);
    a0->mSelected = 0xFF;
    ((TouchButton*)field<s32>(a0, 0x1FC))->disableTouch();
    s8 item4 = a0->mDrag->mItem;
    a0->mMessageRequest = 1;
    a0->mMessageItem = item4;
    a0->unk116 = 0;
    bool v23 = sMenuMgr->isItemSlideTutorialOpen();
    if (!v23) {
        sMenuMgr->showItemMessage(item4, false);
    } else {
        sMenuMgr->hideMessage();
    }
    bool v29 = a0->isGuideOnButton();
    if (v29) {
        sead::Matrix34f* matrix34f3 = &a0->mButtonY->mLayout->mLayout->mRootPane->mGlobalMtx;
        vector.x = matrix34f3->m[0][3] - 3.0f;
        vector.y = matrix34f3->m[1][3];
        a0->mGuideY->setMode(cItemGuideMode_HeldItem, &vector);
        ((InOutWidget*)field<s32>(a0, 0x1FC))->requestClose();
        if ((u8)field<u16>(a0, 0x1C4) == 0) {
            field<u16>(a0, 0x1C4) = 2;
            ((LayoutAnim*)((u8*)a0 + 0x1C4))->play(1.0f);
        }
    }
}

void func_004784B8(S_004784B8* a0)
{
    sead::Vector3f vector;
    f32 x23;
    f32 x24;
    f32 x;
    s8 v = a0->unk308;
    S_004784B8_200* s_004784B8_200 = a0->unk200;
    if ((u32)v >= 0x14) {
        s_004784B8_200->unk20.change(ItemDrag::cState_Drop);
        ((LayoutWidget*)a0->unk200)->playSE(sead::SafeString("SE_S_ITEM_RETURN"), NULL);
        return;
    }
    s32 v6 = field<s32>(field<s32>(field<s32>(field<s32>(a0, v * 4 + 0x168), 0x1C), 0x0), 0x10) + 0x48;
    f32 x9 = field<f32>(v6, 0x1C) + 4.0f;
    s_004784B8_200->unkAC = field<s32>(v6, 0xC);
    s_004784B8_200->unkB0 = x9;
    s_004784B8_200->unk20.change(ItemDrag::cState_Drop);
    s8 v9 = a0->unk308;
    s32 v10 = (s32)((u8*)a0 + safeIndex(v9, 0x14) * 4 + 0x168);
    s8 v11 = a0->unk200->unkB4;
    if (field<s8>(field<s32>(v10, 0x0), 0xE0) != v11) {
        s32 v12 = (s32)((u8*)a0 + safeIndex(v9, 0x14) * 4 + 0x168);
        if (field<u8>(field<s32>(v12, 0x0), 0xE1) != 0) {
            s8 v13 = field<s8>(field<s32>(a0, safeIndex(v9, 0x14) * 4 + 0x168), 0x3C);
            if (v13 != 2 && v13 != 3) {
                s32 itemPanelIndex = getItemPanelIndex(v11);
                if (itemPanelIndex >= 0) {
                    s8 v17 = a0->unk308;
                    s32 v18 = field<s32>(a0, safeIndex(v17, 0x14) * 4 + 0x168);
                    ((StateMachine<ItemPanel>*)(v18 + 0x38))->change(ItemPanel::cState_Off);
                    ((LayoutAnim*)(v18 + 0xD4))->finish();
                    s8 v23 = a0->unk30A;
                    if (v23 == 0x14) {
                        s32 v24 = (s32)((u8*)a0->unk1F4->unk1C->unk0->unk10 + 0x48);
                        x23 = field<f32>(v24, 0xC) - 3.0f;
                        x24 = field<f32>(v24, 0x1C) + 18.0f;
                        ((LayoutWidget*)a0->unk1F4)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON"), NULL);
                    } else if (v23 == 0x15) {
                        s32 v27 = (s32)((u8*)a0->unk1F8->unk1C->unk0->unk10 + 0x48);
                        x23 = field<f32>(v27, 0xC) - 3.0f;
                        x24 = field<f32>(v27, 0x1C) + 18.0f;
                        ((LayoutWidget*)a0->unk1F8)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON"), NULL);
                    } else {
                        s32 v30 = field<s32>(field<s32>(field<s32>(field<s32>(a0, safeIndex(itemPanelIndex, 0x14) * 4 + 0x118), 0x1C), 0x0), 0x10) + 0x48;
                        x23 = field<f32>(v30, 0xC);
                        s8 v31 = a0->unk308;
                        x24 = field<f32>(v30, 0x1C) + 4.0f;
                        ((LayoutWidget*)field<s32>(a0, safeIndex(v31, 0x14) * 4 + 0x168))->playSE(sead::SafeString("SE_S_ITEM_SET_CONTAINER_START"), NULL);
                        ((LayoutWidget*)field<s32>(a0, safeIndex(itemPanelIndex, 0x14) * 4 + 0x118))->playSE(sead::SafeString("SE_S_ITEM_SET_CONTAINER_END"), NULL);
                    }
                    s8 v36 = a0->unk308;
                    S_004784B8_204* s_004784B8_204 = a0->unk204;
                    s32 v37 = field<s32>(a0, safeIndex(v36, 0x14) * 4 + 0x168);
                    s8 v38 = field<s8>(v37, 0xE0);
                    s_004784B8_204->unk44.setItem(v38, 0);
                    s_004784B8_204->unkB4 = v38;
                    s32 v41 = field<s32>(field<s32>(field<s32>(v37, 0x1C), 0x0), 0x10) + 0x48;
                    f32 x45 = field<f32>(v41, 0xC);
                    s_004784B8_204->unkAC = x45;
                    f32 x46 = field<f32>(v41, 0x1C);
                    s_004784B8_204->unkB0 = x46;
                    nw::lyt::Pane* rootPane = s_004784B8_204->unk1C->mLayout->mRootPane;
                    vector.x = x45;
                    vector.y = x46;
                    vector.z = 0.0f;
                    rootPane->setTranslate(&vector);
                    AnimLayout* animLayout = s_004784B8_204->unk1C;
                    animLayout->mFlags |= 2;
                    s_004784B8_204->unk1C->setPaneVisible(rootPane, 1);
                    s_004784B8_204->unkAC = x23;
                    s_004784B8_204->unkB0 = x24;
                    s_004784B8_204->unk20.change(ItemDrag::cState_Drop);
                    return;
                }
            }
        }
    }
    s8 v14 = a0->unk308;
    ((LayoutWidget*)field<s32>(a0, safeIndex(v14, 0x14) * 4 + 0x168))->playSE(sead::SafeString("SE_S_ITEM_SET_CONTAINER"), NULL);
}

void InOutWidget::func_004788A0()
{
    sLayoutMgr->hideCapture();
    ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(16);
}

void InOutWidget::func_004788C8()
{

}

void InOutWidget::func_004788CC()
{
    ((ItemMenu*)this)->showPanels(0);
    u16* p = &sMenuMgr->mFlags;
    *p &= ~0x218;
}

void InOutWidget::func_004788FC()
{
    mTouchArea->mButtons = 0x19;
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    func_00519084(sMenuMgr);
}

void ItemMenu::enableButtons()
{
    sEventMgr->setFlag(0x383, true);
    ItemButton* buttonX = mButtonX;
    if (buttonX->mIsEnabled && (u8)buttonX->mStateMachine.mState == 0) buttonX->mStateMachine.change(ItemButton::cState_Change);
    ItemButton* buttonY = mButtonY;
    if (buttonY->mIsEnabled && (u8)buttonY->mStateMachine.mState == 0) buttonY->mStateMachine.change(ItemButton::cState_Change);
}

void MainSystemBase::enableSlider()
{
    mItemMenu->enableSlider();
}

void ItemMenu::enableSlider()
{
    sEventMgr->setFlag(0x384, true);
    ItemSlider* slider = mSlider;
    slider->mIsEnabled = true;
    if ((u8)slider->mStateMachine.mState == 0) slider->mStateMachine.change(ItemSlider::cState_Open);
}

void ItemMenu::hideGuides()
{
    ItemGuide* guideX = mGuideX;
    if (guideX) {
        guideX->mMode = cItemGuideMode_None;
        ItemGuide* guideX2 = mGuideX;
        guideX2->mFlags |= 64;
    }
    ItemGuide* guideY = mGuideY;
    if (guideY) {
        guideY->mMode = cItemGuideMode_None;
        ItemGuide* guideY2 = mGuideY;
        guideY2->mFlags |= 64;
    }
    ItemGuideMask* guideMask = mGuideMask;
    if (guideMask) {
        guideMask->mMode = 0xFF;
        ItemGuideMask* guideMask2 = mGuideMask;
        guideMask2->mFlags |= 64;
    }
}

s32 ItemMenu::swapPanels(s32 a, s32 b)
{
    s32 v21;
    if (a == b) return (s32)this;
    ItemPanel** p = &mPanels[0];
    ItemPanel** p2 = &p[b];
    if ((u32)b < 0x14) p = p2;
    ItemPanel** p3 = &mPanels[a];
    func_00421E00((S_00421E00_*)*((u32)a < 0x14 ? p3 : &mPanels[0]), (S_00421E00*)*p);
    bool isSelected = (*((u32)a < 0x14 ? p3 : &mPanels[0]))->mIsSelected;
    ItemPanel** p4 = (u32)b < 0x14 ? p2 : &mPanels[0];
    if (!(*p4)->mIsSelected) {
        ItemPanel* p5 = *((u32)a < 0x14 ? p3 : &mPanels[0]);
        p5->mIsSelected = false;
        if (((u8)p5->mState != 0 || (u8)p5->mNextState != 0) && (u8)p5->mStateMachine.mState == 0) {
            p5->mEmptyAnim.showFirstFrame();
            p5->mIcon.setSelected(0);
        }
    } else {
        ItemPanel* p6 = *((u32)a < 0x14 ? p3 : &mPanels[0]);
        p6->mIsSelected = true;
        if (((u8)p6->mState != 0 || (u8)p6->mNextState != 0) && (u8)p6->mStateMachine.mState == 0) {
            p6->mEmptyAnim.showLastFrame();
            p6->mIcon.setSelected(1);
        }
    }
    if (!isSelected) {
        ItemPanel* p7 = *((u32)b < 0x14 ? p2 : &mPanels[0]);
        p7->mIsSelected = false;
        if (((u8)p7->mState != 0 || (u8)p7->mNextState != 0) && (u8)p7->mStateMachine.mState == 0) {
            p7->mEmptyAnim.showFirstFrame();
            p7->mIcon.setSelected(0);
        }
    } else {
        ItemPanel* p8 = *((u32)b < 0x14 ? p2 : &mPanels[0]);
        p8->mIsSelected = true;
        if (((u8)p8->mState != 0 || (u8)p8->mNextState != 0) && (u8)p8->mStateMachine.mState == 0) {
            p8->mEmptyAnim.showLastFrame();
            p8->mIcon.setSelected(1);
        }
    }
    ItemPanel* p9 = *((u32)a < 0x14 ? p3 : &mPanels[0]);
    ItemPanel* p10 = *((u32)b < 0x14 ? p2 : &mPanels[0]);
    if ((u32)a >= 0x14) p3 = &mPanels[0];
    if ((u32)b >= 0x14) p2 = &mPanels[0];
    *p3 = p10;
    *p2 = p9;
    s32 v19 = unk300;
    s32 v20 = (u32)v19 > (u32)a ? unk304 + a : unk304;
    if ((u32)v19 > (u32)b) v21 = unk304;
    u8 v22 = field<u8>(v20, 0x0);
    s32 v23 = unk304;
    u8 v24 = field<u8>((u32)v19 <= (u32)b ? unk304 : v21 + b, 0x0);
    if ((u32)v19 > (u32)a) v23 += a;
    field<u8>(v23, 0x0) = v24;
    s32 v25 = unk304;
    if ((u32)unk300 > (u32)b) v25 += b;
    field<u8>(v25, 0x0) = v22;
    return v25;
}

void ItemMenu::select(s32 index, u8 a2)
{
    s8 selected = mSelected;
    if ((u32)selected < 0x14) {
        ItemPanel* panels = mPanels[selected];
        panels->mIsSelected = false;
        if (((u8)panels->mState != 0 || (u8)panels->mNextState != 0) && (u8)panels->mStateMachine.mState == 0) {
            panels->mEmptyAnim.showFirstFrame();
            panels->mIcon.setSelected(0);
        }
    }
    if ((u32)index < 0x14) {
        ItemPanel* panels2 = mPanels[index];
        if (panels2->mHasItem) {
            s8 item = panels2->mItem;
            mMessageRequest = 1;
            mMessageItem = item;
            unk116 = a2;
            if (!sMenuMgr->isItemSlideTutorialOpen()) {
                sMenuMgr->showItemMessage(item, a2);
            } else {
                sMenuMgr->hideMessage();
            }
        } else {
            mMessageRequest = 0;
            sMenuMgr->hideMessage();
        }
    }
    placeCursor(index);
}

void MainSystemBase::enterStepItemSelect()
{
    InOutWidget* contents = mContents;
    if (contents) {
        FieldMap* fieldMap = mFieldMap;
        if (contents == fieldMap) fieldMap->hideMarkers();
    }
    mItemMenu->show();
}

void ItemMenu::show()
{
    mIsOpening = false;
    mStateMachine.change(1);
}

void ItemMenu::openForGetItem(s32 kind)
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
    if (state == 0 || state == 2) {
        mStateMachine.change(3);
        if (kind == 1) {
            mStepMachine.change(0xC);
            return;
        }
        mStepMachine.change(0xE);
    }
}

void ItemMenu::showNewItem(s32 item)
{
    s32 v8;
    s32 v;
    switch (item) {
    case 0:
        v = 0x16;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 5;
        break;
    case 4:
        v = 3;
        break;
    case 5:
        v = 0x13;
        break;
    case 6:
        v = 1;
        break;
    case 7:
        v = 7;
        break;
    case 8:
        v = 0xA;
        break;
    case 9:
        v = 0xB;
        break;
    case 10:
        v = 6;
        break;
    case 11:
        v = 4;
        break;
    case 12:
        v = 0;
        break;
    case 13:
        v = 8;
        break;
    case 14:
        v = 9;
        break;
    case 15:
        v = 0x17;
        break;
    case 16:
        v = 0x12;
        break;
    case 17:
        v = 0x11;
        break;
    case 18:
        v = 0xC;
        break;
    case 19:
        v = 0xD;
        break;
    case 20:
        v = 0xE;
        break;
    case 21:
        v = 0xF;
        break;
    case 22:
        v = 16;
        break;
    case 39:
        v = 0x14;
        break;
    case 1: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: default:
        v = -1;
        break;
    }
    mNewPanel = v;
    if (mNewPanel >= 0) {
        mEffectPosition = sItemMenuEffectStartPosition;
        mEventPlayer->playNamed((const char*)data_0071356C);
        sSoundMgr->playSystemSound("SE_S_ITEM_GET_FX_START", NULL);
        s8 newPanel = mNewPanel;
        if (newPanel < 0x14) {
            s32 hasItem = mPanelsByItem[safeIndex(newPanel, 0x14)]->mHasItem;
            if (hasItem == 0) {
                for (;;) {
                    ItemPanel** p = &mPanels[safeIndex(hasItem, 0x14)];
                    ItemPanel** p2 = &mPanelsByItem[safeIndex(newPanel, 0x14)];
                    if (*p == *p2) goto LAC;
                    ItemPanel** p3 = &mPanels[safeIndex(hasItem, 0x14)];
                    if (!(*p3)->mHasItem) break;
                    hasItem++;
                    if (hasItem >= 0x14) goto LAC;
                }
                ItemPanel* panelsByItem = mPanelsByItem[safeIndex(newPanel, 0x14)];
                s32 i = 0;
                while (mPanels[i] != panelsByItem) {
                    i++;
                    if (i == 0x14) goto LAC;
                }
                swapPanels(hasItem, i);
            } else {
                ItemPanel** p4 = &mPanelsByItem[safeIndex(newPanel, 0x14)];
                if (mButtonX->mItem == (*p4)->mItem) {
                    v8 = 0x14;
                } else {
                    ItemPanel** p5 = &mPanelsByItem[safeIndex(newPanel, 0x14)];
                    if (mButtonY->mItem != (*p5)->mItem) goto LAC;
                    v8 = 0x15;
                }
                mNewPanel = v8;
            }
        }
    LAC:;
        u16* p6 = &sMenuMgr->mFlags;
        *p6 &= ~0x218;
    }
    if ((u8)mStepMachine.mState == 0xC) mStepMachine.change(0xD);
}

void ItemMenu::updatePanels(bool a1)
{
    sead::Vector3f vector;
    s32 effect[3];
    ItemPanel* id;
    ItemPanel* state;
    f32 x;
    s32 v6;
    f32 y;
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = 0;
        ItemPanel* panels = mPanels[safeIndex(i, 0x14)];
        s32 itemLevel = getItemLevel(panels->mItem);
        if (itemLevel == 0) {
            panels->mHasItem = v;
            state = (ItemPanel*)panels->mState;
            if ((u32)(s32)state != (u32)1) {
                if ((u32)(s32)state != (u32)3) goto L70;
                state = (ItemPanel*)(u8)panels->mNextState;
                if ((u32)(s32)state != (u32)3) goto L70;
            }
            state = panels;
            panels->mSkipsInOutAnim = a1;
            state->requestOut();
            v2 = -1;
        } else {
            panels->mIcon.setItem(panels->mItem, 0);
            panels->mHasItem = true;
            state = (ItemPanel*)(u8)panels->mState;
            if (!state) {
                state = (ItemPanel*)(u8)panels->mNextState;
                if (!state) {
                    panels->mSkipsInOutAnim = a1;
                    panels->mNextState = 1;
                    goto L33;
                }
            }
        }
        v6 = v2;
        if (v6 <= 0) {
            if (v6 >= 0 || a1) goto L70;
            nw::lyt::Pane* rootPane = mPanels[safeIndex(i, 0x14)]->mLayout->mLayout->mRootPane;
            f32 m = rootPane->mGlobalMtx.m[1][3];
            vector.x = rootPane->mGlobalMtx.m[0][3];
            vector.y = m;
            vector.z = 0.0f;
            f32 x5 = sead::Vector3f::zero.x;
            y = sead::Vector3f::zero.y;
            mEffectPosition.z = sead::Vector3f::zero.z;
            mEffectPosition.x = x5;
            mEffectPosition.y = y;
            state = (ItemPanel*)v;
            xlink::UserInstanceELink* effects = mEventPlayer->mEffects;
            if (!effects) {
                id = state;
            } else {
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "DisappearBtm");
                state = (ItemPanel*)((xlink::HandleELink*)effect)->mEvent;
                id = (ItemPanel*)((xlink::HandleELink*)effect)->mId;
            }
            if (!state || (s32)state->mLayout != (s32)id) goto L70;
            ((xlink::EventELink*)state)->setPosition(&vector);
            goto L70;
        }
    L33:;
        state = (ItemPanel*)unk30F;
        if (state) {
            s32 j = 0;
            if (i > 0) {
                for (;;) {
                    state = (ItemPanel*)mPanels[safeIndex(j, 0x14)]->mHasItem;
                    if (!state) break;
                    j++;
                    if (i <= j) goto L70;
                }
                swapPanels(i, j);
            }
        }
    L70:;
        i++;
    } while (i < 0x14);
}

void func_004793F8(S_004793F8* a0)
{
    a0->unk298 = 0xF;
    ((ItemMenu*)a0)->updateButtonItems();
}

void ItemMenu::updateButtonItems()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s8 item = mButtonX->mItem;
    s32 itemPanelIndex = getItemPanelIndex(sPlayerMgr2->getButtonItem(2));
    if (itemPanelIndex >= 0) {
        ItemPanel** p = &mPanelsByItem[safeIndex(itemPanelIndex, 0x14)];
        if ((*p)->mHasItem) {
            ItemButton* buttonX2 = mButtonX;
            s8 item2 = mPanelsByItem[safeIndex(itemPanelIndex, 0x14)]->mItem;
            buttonX2->mIcon.setItem(item2, 0);
            buttonX2->mItem = item2;
            goto L28;
        }
    }
    if (item != -1) {
        ItemButton* buttonX = mButtonX;
        buttonX->mIcon.setItem(-1, 0);
        buttonX->mItem = -1;
    }
L28:;
    s8 item3 = mButtonY->mItem;
    s32 itemPanelIndex2 = getItemPanelIndex(sPlayerMgr2->getButtonItem(1));
    if (itemPanelIndex2 >= 0) {
        ItemPanel** p2 = &mPanelsByItem[safeIndex(itemPanelIndex2, 0x14)];
        if ((*p2)->mHasItem) {
            ItemButton* buttonY2 = mButtonY;
            s8 item4 = mPanelsByItem[safeIndex(itemPanelIndex2, 0x14)]->mItem;
            buttonY2->mIcon.setItem(item4, 0);
            buttonY2->mItem = item4;
            return;
        }
    }
    if (item3 != -1) {
        ItemButton* buttonY = mButtonY;
        buttonY->mIcon.setItem(-1, 0);
        buttonY->mItem = -1;
    }
}

void ItemMenu::setCursorPane(s32 index)
{
    s32 b38[10];
    nw::lyt::Pane* pane = (nw::lyt::Pane*)field<s32>(this, 0x20C);
    if (pane) mLayout->setPaneVisible(pane, 0);
    nw::lyt::Pane* pane2 = NULL;
    if (index >= 0) {
        if (index >= 0x14) {
            if (index != 0x14) {
                pane2 = mLayout->findPane("P_CursorY_00");
            } else {
                pane2 = mLayout->findPane("P_CursorX_00");
            }
        } else {
            field<s32>(b38, 0x4) = (s32)b38 + 0xC;
            field<s32>(b38, 0x8) = 16;
            field<u8>(b38, 0x1B) = 0;
            field<u8>(b38, 0xC) = 0;
            field<s32>(b38, 0x0) = (s32)data_006F5B94;
            ((sead::BufferedSafeString*)b38)->format("P_Cursor_%02d", index);
            pane2 = mLayout->findPane(((sead::SafeString*)b38)->cstr());
        }
        if (pane2) mLayout->setPaneVisible(pane2, 1);
    }
    field<s32>(this, 0x20C) = (s32)pane2;
}

void func_00479694(S_00479694* a0)
{
    a0->unk1D0.showFirstFrame();
    ((LayoutAnim*)((u8*)a0 + 0x1E8))->stop();
    s32 i = 0;
    s32 v5 = i;
    do {
        s32 v6 = (s32)((u8*)a0 + safeIndex(i, 0x14) * 4 + 0x168);
        if (field<u8>(field<s32>(v6, 0x0), 0xE1) != 0) {
            s32 v7 = field<s32>(a0, safeIndex(i, 0x14) * 4 + 0x168);
            field<u8>(v7, 0xE3) = v5;
            if ((field<u8>(v7, 0xD) != 0 || field<u8>(v7, 0xE) != 0) && field<u8>(v7, 0x3C) == 0) {
                ((LayoutAnim*)(v7 + 0xC8))->showFirstFrame();
                ((ItemIcon*)(v7 + 0x78))->setSelected(0);
            }
        }
        i++;
    } while (i < 0x14);
    ((ItemMenu*)a0)->placeCursor(a0->unk308);
    s8 v14 = a0->unk308;
    if ((u32)v14 < 0x14) {
        s32 v15 = field<s32>(a0, v14 * 4 + 0x168);
        if (field<u8>(v15, 0xE1) != 0) {
            s8 v16 = field<s8>(v15, 0xE0);
            a0->unk114 = 1;
            a0->unk115 = v16;
            a0->unk116 = 0;
            bool v17 = sMenuMgr->isItemSlideTutorialOpen();
            if (!v17) {
                sMenuMgr->showItemMessage(v16, false);
                return;
            }
            sMenuMgr->hideMessage();
            return;
        }
    }
    a0->unk114 = v5;
    sMenuMgr->hideMessage();
}

void InOutWidget::func_004797BC()
{
    ((StateMachine<ItemDrag>*)(field<s32>(this, 0x200) + 32))->change(ItemDrag::cState_Idle);
    ((StateMachine<ItemDrag>*)(field<s32>(this, 0x204) + 32))->change(ItemDrag::cState_Idle);
    ((ItemMenu*)this)->setCursorPane(-1);
    ((ItemMenu*)this)->select(-1, 0);
    field<u8>(this, 0x308) = -1;
    field<u8>(this, 0x30A) = -1;
    s32 v9 = field<s32>(this, 0x1F4);
    if (field<u8>(v9, 0xF7) != 0) ((StateMachine<ItemButton>*)(v9 + 0x38))->change(ItemButton::cState_OffIdle);
    s32 v12 = field<s32>(this, 0x1F8);
    if (field<u8>(v12, 0xF7) != 0) ((StateMachine<ItemButton>*)(v12 + 0x38))->change(ItemButton::cState_OffIdle);
    ((ItemMenu*)this)->hidePanels();
    field<u8>(this, 0x114) = 0;
    sMenuMgr->hideMessage();
    sMenuMgr->mGuideWindow->hide();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    sPlayerMgr2->setButtonItem(2, field<s8>(field<s32>(this, 0x1F4), 0xE4));
    sPlayerMgr2->setButtonItem(1, field<s8>(field<s32>(this, 0x1F8), 0xE4));
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    ((ItemMenu*)this)->updateShortCut();
    if (field<u8>(this, 0x311) != 0) sEventMgr->setFlag(0x6D, true);
    S_0044F468* s_0044F468 = (S_0044F468*)field<s32>(this, 0x214);
    if (s_0044F468) {
        func_0044F480(s_0044F468);
        field<u8>(field<s32>(this, 0x214), 0x98) = 9;
    }
    S_0044F468* s_0044F4682 = (S_0044F468*)field<s32>(this, 0x210);
    if (s_0044F4682) {
        func_0044F480(s_0044F4682);
        field<u8>(field<s32>(this, 0x210), 0x98) = 9;
    }
}

AnimLayout* func_00479918(ItemMenu* a0)
{
    TouchButton* touchButton = (TouchButton*)field<s32>(a0, 0x1FC);
    a0->unk29C = 1.0f;
    touchButton->enableTouch();
    s32 layout = a0->isGuideOnButton();
    if (layout != 0) {
        if (a0->mButtonY->mItem == -1) {
            layout = 1;
            a0->mSelectFrame.mShowsAttention = layout;
            if ((u8)a0->mSelectFrame.mState == 0 && (u8)a0->mSelectFrame.mNextState == 0) return (AnimLayout*)layout;
            if (layout == 0 || a0->mSelectFrame.mPattern == 3) goto L2D;
        } else {
            layout = 0;
            a0->mSelectFrame.mShowsAttention = layout;
            if ((u8)a0->mSelectFrame.mState == 0 && (u8)a0->mSelectFrame.mNextState == 0) return (AnimLayout*)layout;
            if (layout == 0 || a0->mSelectFrame.mPattern == 3) goto L2D;
        }
        return (AnimLayout*)a0->mSelectFrame.mLoopButtonYAnim.play(1.0f);
    L2D:;
        a0->mSelectFrame.mLoopButtonYAnim.stop();
        layout = (s32)a0->mSelectFrame.mLayout;
        ((AnimLayout*)layout)->setPaneVisible(a0->mSelectFrame.mAttentionPane, 0);
    }
    return (AnimLayout*)layout;
}

void func_004799F0(S_004799F0* a0)
{
    ((InOutWidget*)((u8*)a0 + 0x21C))->requestClose();
    s32 v2 = field<s32>(a0, 0x208);
    if (field<u8>(v2, 0x24) == 3) ((StateMachine<ItemSlider>*)(v2 + 32))->change(ItemSlider::cState_Move);
    a0->unk1D0.showLastFrame();
    a0->unk1E8.play(1.0f);
    ((ItemMenu*)a0)->markShortCutPanels();
    a0->unk114 = 2;
    bool v10 = sMenuMgr->isItemMessageShown();
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (!v10) {
        func_0051BDF0(sMenuMgr2);
        return;
    }
    sMenuMgr2->hideMessage();
}

void func_00479A74(S_00479A74* a0)
{
    S_00479A74_200* s_00479A74_200 = a0->unk200;
    if (a0->unk308 == 0x14) {
        s32 v = (s32)((u8*)a0->unk1F4->unk1C->unk0->unk10 + 0x48);
        f32 x = field<f32>(v, 0x1C) + 18.0f;
        s_00479A74_200->unkAC = field<f32>(v, 0xC) - 3.0f;
        s_00479A74_200->unkB0 = x;
        s_00479A74_200->unk20.change(ItemDrag::cState_Drop);
        if (a0->unk1F4->unkE4 != a0->unk200->unkB4) {
            ((LayoutWidget*)a0->unk1F4)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON"), NULL);
            return;
        }
        ((LayoutWidget*)a0->unk1F4)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON_SAME"), NULL);
    } else {
        s32 v8 = (s32)((u8*)a0->unk1F8->unk1C->unk0->unk10 + 0x48);
        f32 x14 = field<f32>(v8, 0x1C) + 18.0f;
        s_00479A74_200->unkAC = field<f32>(v8, 0xC) - 3.0f;
        s_00479A74_200->unkB0 = x14;
        s_00479A74_200->unk20.change(ItemDrag::cState_Drop);
        if (a0->unk1F8->unkE4 != a0->unk200->unkB4) {
            ((LayoutWidget*)a0->unk1F8)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON"), NULL);
        } else {
            ((LayoutWidget*)a0->unk1F8)->playSE(sead::SafeString("SE_S_ITEM_SET_BUTTON_SAME"), NULL);
        }
        if (!sEventMgr->isFlagOn(0x6D)) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2) {
                if (sPlayerMgr2->getItemLevel(0xC) != 0) a0->unk311 = 1;
            }
        }
    }
}

void InOutWidget::func_00479C40()
{

}

void InOutWidget::func_00479C44()
{
    S_0044F468* s_0044F468 = (S_0044F468*)field<s32>(this, 0x214);
    field<u8>(this, 0x30D) = 0;
    field<u8>(this, 0x311) = 0;
    if (s_0044F468) func_0044F468(s_0044F468);
    S_0044F468* s_0044F4682 = (S_0044F468*)field<s32>(this, 0x210);
    if (s_0044F4682) func_0044F468(s_0044F4682);
    for (s32 i = 0; i < 0x14; i++) {
        LayoutWidget* layoutWidget = (LayoutWidget*)field<s32>(this, safeIndex(i, 0x14) * 4 + 0x168);
        s32 itemLevel = getItemLevel(field<s8>(layoutWidget, 0xE0));
        if (itemLevel == 0) {
            field<u8>(layoutWidget, 0xE1) = 0;
            s8 state = layoutWidget->mState;
            if (state == 1 || (state == 3 && (u8)layoutWidget->mNextState == 3)) {
                field<u8>(layoutWidget, 0xE2) = 1;
                layoutWidget->requestOut();
            }
        } else {
            ((ItemIcon*)((u8*)layoutWidget + 0x78))->setItem(field<s8>(layoutWidget, 0xE0), 0);
            field<u8>(layoutWidget, 0xE1) = 1;
            if ((u8)layoutWidget->mState == 0 && (u8)layoutWidget->mNextState == 0) {
                field<u8>(layoutWidget, 0xE2) = 1;
                layoutWidget->mNextState = 1;
            }
        }
    }
    s32 v6 = field<s32>(this, 0x1F4);
    s8 v7 = field<s8>(v6, 0xE4);
    ((ItemIcon*)(v6 + 0x60))->setItem(v7, 0);
    field<u8>(v6, 0xE4) = v7;
    s32 v10 = field<s32>(this, 0x1F8);
    s8 v11 = field<s8>(v10, 0xE4);
    ((ItemIcon*)(v10 + 0x60))->setItem(v11, 0);
    field<u8>(v10, 0xE4) = v11;
    ((ItemMenu*)this)->showPanels(1);
    s32 v16 = field<s32>(this, 0x1F4);
    if (field<u8>(v16, 0xF7) != 0) ((StateMachine<ItemButton>*)(v16 + 0x38))->change(ItemButton::cState_OnIdle);
    s32 v19 = field<s32>(this, 0x1F8);
    if (field<u8>(v19, 0xF7) != 0) ((StateMachine<ItemButton>*)(v19 + 0x38))->change(ItemButton::cState_OnIdle);
    sMenuMgr->mGuideWindow->show(0);
    mTouchArea->mButtons = 0x1003;
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    playSE(sead::SafeString("SE_S_ITEM_SELECT_APPEAR"), NULL);
    ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(0);
}

void InOutWidget::func_00479E24()
{
    if ((u32)(field<s8>(field<s32>(this, 0x1F4), 0x3C) - 1) > 5 && (u32)(field<s8>(field<s32>(this, 0x1F8), 0x3C) - 1) > 5) {
        if (field<s32>(this, 0x298) != 0) {
            field<s32>(this, 0x298) = 0;
        } else {
            ((StateMachine<ItemMenu>*)((u8*)this + 0xCC))->change(0);
        }
    }
}

void func_00479E74(S_00479E74* a0)
{
    s32 v = a0->unk298;
    if (v > 0) {
        a0->unk298 = v - 1;
        return;
    }
    a0->unkF0.change(0xA);
}

bool ItemMenu::isSelectionDone()
{
    return (u8)mStateMachine.mState != 2 && (u32)(mButtonX->mStateMachine.mState - 1) > 5 && (u32)(mButtonY->mStateMachine.mState - 1) > 5 ? 1 : 0;
}

void InOutWidget::func_00479EDC()
{
    s32 v = field<s32>(this, 0x208);
    if (field<u8>(v, 0x24) == 6) ((StateMachine<ItemSlider>*)(v + 32))->change(ItemSlider::cState_Idle);
    ((ItemMenu*)this)->updateShortCut();
    ((LayoutAnim*)((u8*)this + 0x1D0))->showFirstFrame();
    ((LayoutAnim*)((u8*)this + 0x1E8))->stop();
    s32 i = 0;
    s32 v10 = i;
    do {
        s32 v11 = (s32)((u8*)this + safeIndex(i, 0x14) * 4 + 0x168);
        if (field<u8>(field<s32>(v11, 0x0), 0xE1) != 0) {
            s32 v12 = field<s32>(this, safeIndex(i, 0x14) * 4 + 0x168);
            field<u8>(v12, 0xE3) = v10;
            if ((field<u8>(v12, 0xD) != 0 || field<u8>(v12, 0xE) != 0) && field<u8>(v12, 0x3C) == 0) {
                ((LayoutAnim*)(v12 + 0xC8))->showFirstFrame();
                ((ItemIcon*)(v12 + 0x78))->setSelected(0);
            }
        }
        i++;
    } while (i < 0x14);
}

void InOutWidget::func_00479F9C()
{
    ((LayoutAnim*)((u8*)this + 0x1D0))->showLastFrame();
    ((LayoutAnim*)((u8*)this + 0x1E8))->play(1.0f);
    ((ItemMenu*)this)->markShortCutPanels();
    s32 v6 = field<s32>(this, 0x208);
    if (field<u8>(v6, 0x24) == 2) ((StateMachine<ItemSlider>*)(v6 + 32))->change(ItemSlider::cState_Demo);
}

void func_00479FE4(ItemMenu* a0)
{
    ItemButton* buttonX = a0->mButtonX;
    if ((u8)buttonX->mStateMachine.mState == 0xA) buttonX->mStateMachine.change(ItemButton::cState_OnIdle);
    ItemButton* buttonY = a0->mButtonY;
    if ((u8)buttonY->mStateMachine.mState == 0xA) buttonY->mStateMachine.change(ItemButton::cState_OnIdle);
    if (a0->isGuideOnButton() && a0->mButtonY->mItem != -1) {
        ((TouchButton*)field<s32>(a0, 0x1FC))->enableTouch();
        ((InOutWidget*)field<s32>(a0, 0x1FC))->requestIn();
        field<u16>(a0, 0x1C4) = 0;
        ((LayoutAnim*)((u8*)a0 + 0x1C4))->play(1.0f);
    }
    s8 selected = a0->mSelected;
    if ((u32)selected < 0x14) a0->mLastSelected = selected;
}

void InOutWidget::func_0047A08C()
{

}

void InOutWidget::func_0047A090()
{

}

void func_0047A094()
{

}

void func_0047A098(S_0047A098* a0)
{
    S_0047A098_1F4* s_0047A098_1F4 = a0->unk1F4;
    if ((u32)(s_0047A098_1F4->unk38.mState - 1) < 5) s_0047A098_1F4->unk38.change(ItemButton::cState_BarOut);
    ((InOutWidget*)a0->unk1F4)->requestIn();
    S_0047A098_1F8* s_0047A098_1F8 = a0->unk1F8;
    if ((u32)(s_0047A098_1F8->unk38.mState - 1) < 5) s_0047A098_1F8->unk38.change(ItemButton::cState_BarOut);
    ((InOutWidget*)a0->unk1F8)->requestIn();
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) {
        itemShortCut->startClose();
        itemShortCut->playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_DISAPPEAR"), NULL);
    }
}

void func_0047A160(S_0047A160* a0)
{
    S_0047A160_1F4* s_0047A160_1F4 = a0->unk1F4;
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (!itemShortCut || (u8)itemShortCut->mStateMachine.mState == 3) {
        if ((u8)s_0047A160_1F4->unk38.mState == 3) s_0047A160_1F4->unk38.change(ItemButton::cState_BarWait);
        a0->unkF0.change(9);
    } else if ((a0->unk14->unk16 & 4) != 0 || (u8)s_0047A160_1F4->unk38.mState == 5) {
        itemShortCut->decide();
    }
}

void func_0047A1E0(S_0047A1E0* a0)
{
    S_0047A1E0_1F8* s_0047A1E0_1F8 = a0->unk1F8;
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (!itemShortCut || (u8)itemShortCut->mStateMachine.mState == 3) {
        if ((u8)s_0047A1E0_1F8->unk38.mState == 3) s_0047A1E0_1F8->unk38.change(ItemButton::cState_BarWait);
        a0->unkF0.change(9);
    } else if ((a0->unk14->unk16 & 4) != 0 || (u8)s_0047A1E0_1F8->unk38.mState == 5) {
        itemShortCut->decide();
    }
}

s32 ItemMenu::placeCursor(s32 index)
{
    sead::Vector3f vector;
    s32 nextState;
    s32 v2;
    if ((u32)index >= 0x14) {
        mSelectFrame.requestClose();
        return (s32)&mSelectFrame;
    }
    ItemPanel** p = &mPanels[index];
    ItemPanel* p2 = *p;
    if (p2->mHasItem) {
        s8 state = p2->mStateMachine.mState;
        if (state != 2 && state != 3) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2 && sPlayerMgr2->getItemLevel(0x27) != 0) {
                v2 = 0;
                goto L23;
            }
            PlayerMgr* sPlayerMgr3 = sPlayerMgr;
            if (sPlayerMgr3 && sPlayerMgr3->getItemLevel(0xC) != 0) {
                v2 = 2;
                goto L23;
            }
        }
    }
    v2 = 3;
L23:;
    sead::Matrix34f* matrix34f = &(*p)->mLayout->mLayout->mRootPane->mGlobalMtx;
    f32 m = matrix34f->m[0][3];
    f32 x = matrix34f->m[1][3] + 4.0f;
    mSelectFrame.requestIn();
    nw::lyt::Pane* rootPane = mSelectFrame.mLayout->mLayout->mRootPane;
    vector.z = 0.0f;
    vector.x = m;
    vector.y = x;
    rootPane->setTranslate(&vector);
    AnimLayout* layout = mSelectFrame.mLayout;
    layout->mFlags |= 2;
    mSelectFrame.mPattern = v2;
    if (!mSelectFrame.mShowsAttention || v2 == 3) {
        mSelectFrame.mLoopButtonYAnim.stop();
        mSelectFrame.mLayout->setPaneVisible(mSelectFrame.mAttentionPane, 0);
        if (v2 == 3) {
            mSelectFrame.mPatternAnim.stop();
            if ((u8)mSelectFrame.mBalloonAnim.mMode == 0) mSelectFrame.mBalloonAnim.mMode = 2;
            mSelectFrame.mBalloonAnim.play(1.0f);
            mSelectFrame.mBalloonAnim.finish();
            goto L6C;
        }
    } else {
        mSelectFrame.mLoopButtonYAnim.play(1.0f);
    }
    if ((u8)mSelectFrame.mBalloonAnim.mMode == 2) {
        mSelectFrame.mBalloonAnim.mMode = 0;
        mSelectFrame.mBalloonAnim.play(1.0f);
    }
    mSelectFrame.mPatternAnim.setFrame((f32)(u32)v2);
L6C:;
    ItemPanel* p3 = *p;
    p3->mIsSelected = true;
    if ((u8)p3->mState == 0) {
        nextState = (u8)p3->mNextState;
        if (nextState == 0) return nextState;
    }
    nextState = (u8)p3->mStateMachine.mState;
    if (nextState == 0) {
        p3->mEmptyAnim.showLastFrame();
        return p3->mIcon.setSelected(1);
    }
    return nextState;
}

void MainSystemBase::endSliderDemo()
{
    mItemMenu->endSliderDemo();
}

void ItemMenu::endSliderDemo()
{
    if ((u8)mStateMachine.mState == 3 && (u8)mStepMachine.mState == 0xF) {
        ItemSlider* slider = mSlider;
        if ((u8)slider->mStateMachine.mState == 6) {
            slider->mDemoTouchX = slider->mPositions[4] + slider->mTouchOffset;
            slider->mDemoSpeed = 0.0f;
        }
    }
}

void MainSystemBase::startSliderDemo()
{
    mItemMenu->startSliderDemo();
}

void ItemMenu::startSliderDemo()
{
    if ((u8)mStateMachine.mState != 3) return;
    mStepMachine.change(0xF);
}

void InOutWidget::func_0047A4FC()
{
    s32 v = field<s32>(this, 0x1F4);
    if ((u32)(field<s8>(v, 0x3C) - 1) < 5) ((StateMachine<ItemButton>*)(v + 0x38))->change(ItemButton::cState_BarOut);
    s32 v4 = field<s32>(this, 0x1F8);
    if ((u32)(field<s8>(v4, 0x3C) - 1) < 5) ((StateMachine<ItemButton>*)(v4 + 0x38))->change(ItemButton::cState_BarOut);
    ((InOutWidget*)field<s32>(this, 0x1F4))->requestIn();
    ((InOutWidget*)field<s32>(this, 0x1F8))->requestIn();
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) itemShortCut->close();
    field<s32>(this, 0x298) = 1;
    s32 v13 = field<s32>(this, 0x1F4);
    s8 v14 = field<s8>(v13, 0xE4);
    ((ItemIcon*)(v13 + 0x60))->setItem(v14, 0);
    field<u8>(v13, 0xE4) = v14;
    s32 v17 = field<s32>(this, 0x1F8);
    s8 v18 = field<s8>(v17, 0xE4);
    ((ItemIcon*)(v17 + 0x60))->setItem(v18, 0);
    field<u8>(v17, 0xE4) = v18;
}

// The place of an item in mPanelsByItem, or -1 if it has none.
s32 getItemPanelIndex(s32 item)
{
    switch (item + 1) {
    case 3:
        return 2;
    case 4:
        return 5;
    case 5:
        return 3;
    case 6:
        return 0x13;
    case 7:
        return 1;
    case 8:
        return 7;
    case 9:
        return 0xA;
    case 10:
        return 0xB;
    case 11:
        return 6;
    case 12:
        return 4;
    case 13:
        return 0;
    case 14:
        return 8;
    case 15:
        return 9;
    case 17:
        return 0x12;
    case 18:
        return 0x11;
    case 19:
        return 0xC;
    case 20:
        return 0xD;
    case 21:
        return 0xE;
    case 22:
        return 0xF;
    case 23:
        return 16;
    case 0: case 1: case 2: case 16: default:
        return -1;
    }
}

void ItemMenu::showPanels(s32 a1)
{
    s8 state3;
    StateMachine<ItemPanel>::Enter* enter;
    s32 v6;
    s32 v8;
    s32 v9;
    ItemPanel* panelsByItem;
    StateMachine<ItemPanel>* stateMachine;
    s8 state;
    EventPlayer* events;
    s32 state2;
    if (!mIsShown) {
        for (s32 i = 0; i < 0x14; i++) {
            ItemPanel** p = &mPanelsByItem[safeIndex(i, 0x14)];
            if ((*p)->mHasItem) {
                ItemPanel** p2 = &mPanelsByItem[safeIndex(i, 0x14)];
                if ((*p2)->mItem != mButtonX->mItem) {
                    ItemPanel** p3 = &mPanelsByItem[safeIndex(i, 0x14)];
                    if ((*p3)->mItem != mButtonY->mItem) {
                        panelsByItem = mPanelsByItem[safeIndex(i, 0x14)];
                        StateMachine<ItemPanel>* stateMachine2 = &panelsByItem->mStateMachine;
                        s8 state4 = panelsByItem->mStateMachine.mState;
                        if (state4 != -1) {
                            StateMachine<ItemPanel>::Exit* exit2 = stateMachine2->mExit;
                            if (field<s32>(exit2, state4 * 8) == 0) {
                                s32 v10 = field<s32>(exit2, state4 * 8 + 0x4);
                                if ((v10 & 1) == 0 || v10 == 0) goto L8E;
                            }
                            (stateMachine2->mOwner->*exit2[state4])(4);
                        }
                    L8E:;
                        EventPlayer* events2 = stateMachine2->mEvents;
                        s32 state5 = (u8)stateMachine2->mState;
                        stateMachine2->mState = 4;
                        stateMachine2->mTimer = 0;
                        stateMachine2->mPrevState = state5;
                        if (events2) {
                            const char* p5 = ((u32)field<s32>(stateMachine2, 0x8) > 4 ? (sead::SafeString*)(field<s32>(stateMachine2, 0xC) + 0x90) : (sead::SafeString*)field<s32>(stateMachine2, 0xC))->cstr();
                            stateMachine2->mEvents->start(p5);
                        }
                        s8 state6 = stateMachine2->mState;
                        StateMachine<ItemPanel>::Enter* enter2 = stateMachine2->mEnter;
                        v6 = field<s32>(enter2, state6 * 8);
                        if (v6 == 0) {
                            s32 v15 = field<s32>(enter2, state6 * 8 + 0x4);
                            if ((v15 & 1) == 0 || v15 == 0) goto LBC;
                        }
                        s32 v16 = field<s32>(enter2, state6 * 8 + 0x4);
                        v9 = (s32)((u8*)stateMachine2->mOwner + (v16 >> 1));
                        if ((v16 & 1) == 0) goto L7A;
                        goto LB9;
                    }
                }
                panelsByItem = mPanelsByItem[safeIndex(i, 0x14)];
                stateMachine = &panelsByItem->mStateMachine;
                state = panelsByItem->mStateMachine.mState;
                if (state != -1) {
                    StateMachine<ItemPanel>::Exit* exit = stateMachine->mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v = field<s32>(exit, state * 8 + 0x4);
                        if ((v & 1) == 0 || v == 0) goto L50;
                    }
                    (stateMachine->mOwner->*exit[state])(2);
                }
            L50:;
                events = stateMachine->mEvents;
                state2 = (u8)stateMachine->mState;
                stateMachine->mState = 2;
                stateMachine->mTimer = 0;
                stateMachine->mPrevState = state2;
                if (events) {
                    const char* p4 = ((u32)field<s32>(stateMachine, 0x8) > 2 ? (sead::SafeString*)(field<s32>(stateMachine, 0xC) + 0x48) : (sead::SafeString*)field<s32>(stateMachine, 0xC))->cstr();
                    stateMachine->mEvents->start(p4);
                }
                state3 = stateMachine->mState;
                enter = stateMachine->mEnter;
                v6 = field<s32>(enter, state3 * 8);
                if (v6 == 0) {
                    s32 v7 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v7 & 1) == 0 || v7 == 0) goto LBC;
                }
                v8 = field<s32>(enter, state3 * 8 + 0x4);
                v9 = (s32)((u8*)stateMachine->mOwner + (v8 >> 1));
                if ((v8 & 1) == 0) goto L7A;
            LB9:;
                v6 = field<s32>(v6, field<s32>(v9, 0x0));
            L7A:;
                ((void (*)(s32))v6)(v9);
            LBC:;
                panelsByItem->mStateAnim.finish();
                if (a1 != 0) {
                    ItemPanel* panelsByItem2 = mPanelsByItem[safeIndex(i, 0x14)];
                    TouchArea* touchArea = panelsByItem2->mTouchArea;
                    s32 v21 = touchArea->mFlags & ~1;
                    touchArea->mFlags = v21;
                    panelsByItem2->mTouchArea->mFlags = v21 | 64;
                }
            }
        }
        bool v22 = sEventMgr->isFlagOn(0x384);
        if (!v22) {
            ItemSlider* slider = mSlider;
            slider->mIsEnabled = false;
            if ((u8)slider->mState != 0 || (u8)slider->mNextState != 0) slider->mStateMachine.change(ItemSlider::cState_Invalid);
        } else {
            ItemSlider* slider2 = mSlider;
            slider2->mIsEnabled = true;
            if ((u8)slider2->mState != 0 || (u8)slider2->mNextState != 0) slider2->mStateMachine.change(ItemSlider::cState_Idle);
        }
        mSlider->mNextState = 1;
        if (a1 != 0 && !isGuideOnButton()) {
            ((TouchButton*)field<s32>(this, 0x1FC))->enableTouch();
            field<u8>(field<s32>(this, 0x1FC), 0xE) = 1;
        } else {
            ((TouchButton*)field<s32>(this, 0x1FC))->disableTouch();
        }
        unk1B8.mMode = 0;
        unk1B8.play(1.0f);
        s32 v32 = field<s32>(this, 0x1FC);
        s32 v33 = vcall<s32>(v32, 0x3C);
        if (v33 != 0) {
            field<u16>(this, 0x1C4) = 0;
            ((LayoutAnim*)((u8*)this + 0x1C4))->play(1.0f);
        }
        mIsShown = true;
    }
}

void MainSystemBase::exitWarp()
{
    showButtons();
    showRupeesAndBButton();
    mItemMenu->showAfterMap();
}

void ItemMenu::showAfterMap()
{
    if ((u8)mStateMachine.mState != 4) return;
    mStateMachine.change(0);
}

void ItemMenu::hidePanels()
{
    if (mIsShown) {
        s32 i = 0;
        do {
            ItemPanel* panelsByItem = mPanelsByItem[safeIndex(i, 0x14)];
            panelsByItem->mTouchArea->reset();
            TouchArea* touchArea = panelsByItem->mTouchArea;
            i++;
            s32 v2 = touchArea->mFlags | 1;
            touchArea->mFlags = v2;
            panelsByItem->mTouchArea->mFlags = v2 & ~64;
        } while (i < 0x14);
        ((InOutWidget*)mSlider)->requestClose();
        ((TouchButton*)field<s32>(this, 0x1FC))->disableTouch();
        ((InOutWidget*)field<s32>(this, 0x1FC))->requestClose();
        unk1B8.mMode = 2;
        unk1B8.play(1.0f);
        if ((u8)field<u16>(this, 0x1C4) == 0) {
            field<u16>(this, 0x1C4) = 2;
            ((LayoutAnim*)((u8*)this + 0x1C4))->play(1.0f);
        }
        mIsShown = false;
    }
}

void InOutWidget::func_0047B4BC()
{

}

void InOutWidget::func_0047B5B0()
{
    field<u8>(this, 0x30B) = 0xFF;
    xlink::UserInstanceELink* userInstanceELink = (xlink::UserInstanceELink*)field<s32>(field<s32>(this, 0x314), 0x20);
    if (userInstanceELink) userInstanceELink->killAll();
    ((ItemMenu*)this)->hidePanels();
    ((ItemMenu*)this)->updateShortCut();
}

void ItemMenu::updateShortCut()
{
    s32 bc8[45];
    s8 item2;
    s32 v = 0;
    s32 i = 0x13;
    field<s32>(bc8, 0x0) = 0;
    field<s32>(bc8, 0x4) = 0;
    field<s32>(bc8, 0x8) = 0;
    field<s32>(bc8, 0x10) = 0;
    field<s32>(bc8, 0xC) = (s32)bc8 + 0x14;
    do {
        i--;
        field<s32>(bc8, v * 4 + 0x14) = (s32)bc8 + (v + 1) * 4 + 0x14;
        v++;
    } while (i != 0);
    field<s32>(bc8, 0x60) = 0;
    field<s32>(bc8, 0x10) = (s32)bc8 + 0x14;
    ((sead::PtrArrayImpl*)bc8)->setBuffer(0x14, (void*)((s32)bc8 + 0x64));
    s32 v3 = 1;
    s32 v4 = v3;
    s32 v5 = (u32)(5 - mSlider->mIndex << 0x18) >> 0x16;
    s32 j = 0;
    if (v5 > 0) {
        do {
            ItemPanel** p = &mPanels[safeIndex(j, 0x14)];
            if ((*p)->mHasItem) {
                s8 item = mPanels[safeIndex(j, 0x14)]->mItem;
                if (field<s32>(bc8, 0x0) < field<s32>(bc8, 0x4)) {
                    s32 v6 = field<s32>(bc8, 0xC);
                    if (v6 != 0) {
                        field<s32>(bc8, 0xC) = field<s32>(v6, 0x0);
                        field<s32>(v6, 0x0) = item;
                    }
                    if (field<s32>(bc8, 0x0) < field<s32>(bc8, 0x4)) {
                        field<s32>(field<s32>(bc8, 0x8), field<s32>(bc8, 0x0) * 4) = v6;
                        field<s32>(bc8, 0x0)++;
                    }
                }
                ItemPanel** p2 = &mPanels[safeIndex(j, 0x14)];
                if ((*p2)->mItem == mButtonX->mItem) v4 = 0;
                ItemPanel** p3 = &mPanels[safeIndex(j, 0x14)];
                if ((*p3)->mItem == mButtonY->mItem) v3 = 0;
            }
            j++;
        } while (v5 > j);
        if (v4 == 0) goto L70;
    }
    item2 = mButtonX->mItem;
    if (item2 != -1 && field<s32>(bc8, 0x4) > field<s32>(bc8, 0x0)) {
        s32 v7 = field<s32>(bc8, 0xC);
        if (v7 != 0) {
            field<s32>(bc8, 0xC) = field<s32>(v7, 0x0);
            field<s32>(v7, 0x0) = item2;
        }
        if (field<s32>(bc8, 0x0) < field<s32>(bc8, 0x4)) {
            field<s32>(field<s32>(bc8, 0x8), field<s32>(bc8, 0x0) * 4) = v7;
            field<s32>(bc8, 0x0)++;
        }
    }
L70:;
    if (v3 != 0) {
        s8 item3 = mButtonY->mItem;
        if (item3 != -1 && field<s32>(bc8, 0x4) > field<s32>(bc8, 0x0)) {
            s32 v8 = field<s32>(bc8, 0xC);
            if (v8 != 0) {
                field<s32>(bc8, 0xC) = field<s32>(v8, 0x0);
                field<s32>(v8, 0x0) = item3;
            }
            if (field<s32>(bc8, 0x0) < field<s32>(bc8, 0x4)) {
                field<s32>(field<s32>(bc8, 0x8), field<s32>(bc8, 0x0) * 4) = v8;
                field<s32>(bc8, 0x0)++;
            }
        }
    }
    s32 v9 = (u8)(5 - mSlider->mIndex) > 2 ? 1 : 0;
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) itemShortCut->setItems((sead::PtrArrayImpl*)bc8, v9);
    s32 k = 0;
    if (field<s32>(bc8, 0x0) > 0) {
        do {
            s32 v12 = field<s32>(field<s32>(bc8, 0x8), k * 4);
            k++;
            field<s32>(v12, 0x0) = field<s32>(bc8, 0xC);
            field<s32>(bc8, 0xC) = v12;
        } while (field<s32>(bc8, 0x0) > k);
    }
    unk310 = 1;
}

void func_0047B87C(ItemMenu* a0)
{
    s32 v14;
    s32 v = 0;
    bool v2 = isWindowTouched(sWindowFocusMgr);
    if (!v2) {
        s8 selected = a0->mSelected;
        if (selected == 0x14 || selected == 0x15) {
            a0->mStepMachine.change(3);
        } else {
            a0->mStepMachine.change(2);
        }
    } else {
        ItemButton* buttonX = a0->mButtonX;
        s32 v8 = -1;
        if (buttonX->mIsEnabled && buttonX->mTouchArea->findPane(*(sead::SafeString*)((u8*)sWindowFocusMgr + 0x10))) {
            v8 = 0x14;
        } else {
            ItemButton* buttonY = a0->mButtonY;
            if (buttonY->mIsEnabled && buttonY->mTouchArea->findPane(*(sead::SafeString*)((u8*)sWindowFocusMgr + 0x10))) {
                v8 = 0x15;
            } else {
                s32 i = 0;
                for (;;) {
                    nw::lyt::Pane* pane = a0->mPanels[safeIndex(i, 0x14)]->mTouchArea->findPane(*(sead::SafeString*)((u8*)sWindowFocusMgr + 0x10));
                    if (pane) break;
                    i++;
                    if (i >= 0x14) goto L31;
                }
                v8 = i;
            }
        }
    L31:;
        if (a0->mSelected != v8) {
            a0->setCursorPane(v8);
            v = 1;
            a0->mSelected = v8;
            bool v12 = a0->isGuideOnButton();
            if (v12) {
                ItemGuide* guideY = a0->mGuideY;
                ItemGuideMode mode = guideY->mMode;
                if (v8 == 0x15) {
                    if (mode == cItemGuideMode_Drop) goto L53;
                    v14 = 5;
                } else {
                    if (mode == cItemGuideMode_HeldItem) goto L53;
                    v14 = 4;
                }
                guideY->mMode = (ItemGuideMode)v14;
            }
        }
    }
L53:;
    func_00477CE4(a0, v);
}

void func_0047B9F4(S_0047B9F4* a0)
{
    s32 i;
    S_0047B9F4_200* s_0047B9F4_200 = a0->unk200;
    if ((u8)s_0047B9F4_200->unk20.mState == 4) {
        s8 state = a0->unk204->unk20.mState;
        if (state == 0 || state == 4) {
            s32 v = 0;
            s32 v2 = v;
            if ((u32)a0->unk308 >= 0x14) {
                s8 v3 = a0->unk30A;
                if ((u32)v3 < 0x14) {
                    s32 v4 = field<s32>(a0, v3 * 4 + 0x168);
                    ((StateMachine<ItemPanel>*)(v4 + 0x38))->change(ItemPanel::cState_On);
                    ((LayoutAnim*)(v4 + 0xD4))->finish();
                    s8 v9 = a0->unk30A;
                    ((LayoutWidget*)field<s32>(a0, safeIndex(v9, 0x14) * 4 + 0x168))->playSE(sead::SafeString("SE_S_ITEM_RETURN_END"), NULL);
                    sSoundMgr->stopSound(sead::SafeString("SE_S_ITEM_RETURN"), 0);
                    a0->unk308 = (u8)a0->unk30A;
                } else {
                    s8 v14 = s_0047B9F4_200->unkB4;
                    if (v14 != -1) {
                        for (i = 0; i < 0x14; i++) {
                            s32 v15 = (s32)((u8*)a0 + safeIndex(i, 0x14) * 4 + 0x168);
                            if (field<s8>(field<s32>(v15, 0x0), 0xE0) == v14) goto LBB;
                        }
                    }
                    i = -1;
                LBB:;
                    a0->unk308 = i;
                    ((LayoutWidget*)a0->unk1F4)->playSE(sead::SafeString("SE_S_ITEM_RETURN_END_BUTTON"), NULL);
                    sSoundMgr->stopSound(sead::SafeString("SE_S_ITEM_RETURN"), 0);
                }
            } else {
                s8 v20 = a0->unk30A;
                if (v20 == 0x14) {
                    S_0047B9F4_1F4* s_0047B9F4_1F4 = a0->unk1F4;
                    s_0047B9F4_1F4->unk60.setItem(-1, 0);
                    s_0047B9F4_1F4->unkE4 = -1;
                } else if (v20 == 0x15) {
                    S_0047B9F4_1F8* s_0047B9F4_1F8 = a0->unk1F8;
                    s_0047B9F4_1F8->unk60.setItem(-1, 0);
                    s_0047B9F4_1F8->unkE4 = -1;
                }
                s32 itemPanelIndex = getItemPanelIndex(a0->unk200->unkB4);
                if (itemPanelIndex >= 0) {
                    s32 v25 = field<s32>(a0, safeIndex(itemPanelIndex, 0x14) * 4 + 0x118);
                    ((StateMachine<ItemPanel>*)(v25 + 0x38))->change(ItemPanel::cState_On);
                    ((LayoutAnim*)(v25 + 0xD4))->finish();
                    s8 v30 = a0->unk308;
                    S_0047B9F4_200* s_0047B9F4_2002 = a0->unk200;
                    s32 v31 = (s32)((u8*)a0 + safeIndex(v30, 0x14) * 4 + 0x168);
                    if (field<s8>(field<s32>(v31, 0x0), 0xE0) != s_0047B9F4_2002->unkB4) {
                        S_0047B9F4_204* s_0047B9F4_204 = a0->unk204;
                        if ((u8)s_0047B9F4_204->unk20.mState != 0) {
                            s8 v32 = a0->unk30A;
                            if (v32 == 0x14) {
                                s8 v33 = s_0047B9F4_204->unkB4;
                                S_0047B9F4_1F4* s_0047B9F4_1F42 = a0->unk1F4;
                                s_0047B9F4_1F42->unk60.setItem(v33, 1);
                                s_0047B9F4_1F42->unkE4 = v33;
                                S_0047B9F4_1F4* s_0047B9F4_1F43 = a0->unk1F4;
                                if (s_0047B9F4_1F43->unk38.mState >= 8) s_0047B9F4_1F43->unk38.change(ItemButton::cState_Set);
                                v2 = 1;
                            } else if (v32 == 0x15) {
                                s8 v38 = s_0047B9F4_204->unkB4;
                                S_0047B9F4_1F8* s_0047B9F4_1F82 = a0->unk1F8;
                                s_0047B9F4_1F82->unk60.setItem(v38, 1);
                                s_0047B9F4_1F82->unkE4 = v38;
                                S_0047B9F4_1F8* s_0047B9F4_1F83 = a0->unk1F8;
                                if (s_0047B9F4_1F83->unk38.mState >= 8) s_0047B9F4_1F83->unk38.change(ItemButton::cState_Set);
                                v = 1;
                            } else {
                                s32 v43 = field<s32>(a0, safeIndex(v30, 0x14) * 4 + 0x168);
                                ((StateMachine<ItemPanel>*)(v43 + 0x38))->change(ItemPanel::cState_On);
                                ((LayoutAnim*)(v43 + 0xD4))->finish();
                            }
                        }
                        s8 v48 = a0->unk308;
                        s32 v49 = field<s32>(a0, safeIndex(itemPanelIndex, 0x14) * 4 + 0x118);
                        s32 j = 0;
                        while (field<s32>(a0, j * 4 + 0x168) != v49) {
                            j++;
                            if (j == 0x14) goto LCA;
                        }
                        ((ItemMenu*)a0)->swapPanels(v48, j);
                    }
                }
            }
        LCA:;
            a0->unk204->unk20.change(ItemDrag::cState_Idle);
            ((ItemMenu*)a0)->setCursorPane(-1);
            a0->unk30A = 0xFF;
            if ((v2 | v) == 0) {
                a0->unkF0.change(5);
                return;
            }
            a0->unk200->unk20.change(ItemDrag::cState_Idle);
            a0->unkF0.change(4);
        }
    }
}

void InOutWidget::func_0047BDD0()
{
    if (field<u8>(field<s32>(this, 0x1F4), 0xF7) == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->getItemLevel(0x27) != 0 && field<s8>(this, 0x30B) < 0) {
            s32 v = field<s32>(this, 0x1F4);
            if (field<u8>(v, 0x3C) == 0xC) ((StateMachine<ItemButton>*)(v + 0x38))->change(ItemButton::cState_Open);
        }
    }
    if (field<u8>(field<s32>(this, 0x1F8), 0xF7) == 0) {
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        if (sPlayerMgr3 && sPlayerMgr3->getItemLevel(0xC) != 0) {
            s32 v4 = field<s32>(this, 0x1F8);
            if (field<u8>(v4, 0x3C) == 0xC) ((StateMachine<ItemButton>*)(v4 + 0x38))->change(ItemButton::cState_Open);
        }
    }
    if (!sSceneMgr->mIsPaused) {
        ((ItemMenu*)this)->updatePanels(true);
        ((ItemMenu*)this)->updateButtonItems();
    }
    if ((u32)(field<s8>(field<s32>(this, 0x1F4), 0x3C) - 1) >= 5) {
        if ((u32)(field<s8>(field<s32>(this, 0x1F8), 0x3C) - 1) < 5) {
            ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(8);
            ((StateMachine<ItemMenu>*)((u8*)this + 0xCC))->change(2);
        }
    } else {
        ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(7);
        ((StateMachine<ItemMenu>*)((u8*)this + 0xCC))->change(2);
    }
}

void InOutWidget::func_0047BF18()
{

}

void InOutWidget::func_0047BF1C()
{
    pcall<void>(field<s32>(this, 0x104), (void*)(field<s32>(this, 0x10C) + (field<s8>(this, 0xF4) << 3)));
    EventPlayer* eventPlayer = (EventPlayer*)field<s32>(this, 0x100);
    s32 v3 = field<s32>(this, 0xF0) + 1;
    field<s32>(this, 0xF0) = v3;
    if (!eventPlayer) return;
    eventPlayer->update(true, (f32)(u32)v3);
}

void InOutWidget::func_0047BF90()
{
    s32 v;
    StateMachine<ItemMenu>* stateMachine;
    if (field<u8>(this, 0xF4) != 0xB && !hasWindowFocus(sWindowFocusMgr, mWindow)) {
        if (field<u8>(this, 0xD0) == 2) {
            v = 0xB;
            stateMachine = (StateMachine<ItemMenu>*)((u8*)this + 0xF0);
        } else {
            if ((u32)(field<s8>(field<s32>(this, 0x1F4), 0x3C) - 1) >= 5 && (u32)(field<s8>(field<s32>(this, 0x1F8), 0x3C) - 1) >= 5) goto L20;
            ((StateMachine<ItemMenu>*)((u8*)this + 0xF0))->change(0xB);
            v = 2;
            stateMachine = (StateMachine<ItemMenu>*)((u8*)this + 0xCC);
        }
        stateMachine->change(v);
    }
L20:;
    pcall<void>(field<s32>(this, 0x104), (void*)(field<s32>(this, 0x10C) + (field<s8>(this, 0xF4) << 3)));
    EventPlayer* eventPlayer = (EventPlayer*)field<s32>(this, 0x100);
    s32 v8 = field<s32>(this, 0xF0) + 1;
    field<s32>(this, 0xF0) = v8;
    if (!eventPlayer) return;
    eventPlayer->update(true, (f32)(u32)v8);
}

void SelectWarpPointArrow::enterWait()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void SelectWarpPointArrow::enterDecide()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void SelectWarpPointArrow::enterOnAnim()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void SelectWarpPointArrow::enterOnWait()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.showLastFrame();
}

void SelectWarpPointArrow::executeWait()
{

}

void func_00519084(MenuMgr* a0)
{
    MainSystemBase* mainSystemBase = a0->mMainSystemBase;
    if (!mainSystemBase) return;
    func_0043C0F0((S_0043C0F0*)mainSystemBase);
}

void func_0051B1F8(MenuMgr* a0)
{
    MainSystemBase* mainSystemBase = a0->mMainSystemBase;
    if (!mainSystemBase) return;
    func_0043D830((S_0043D830*)mainSystemBase);
}

void func_0051B404(MenuMgr* a0)
{
    if (func_0058DEF4() != 0) {
        if ((u16)a0->mTopSlot.mIndex != 3) {
            LayoutWindow* window = a0->mTopSlot.mWindow;
            if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
                window->requestClose();
                a0->mTopSlot.mWindow->skipOut();
            }
            a0->mTopSlot.SharedWindowSlot::create(3);
        }
        LayoutWindow* window2 = a0->mTopSlot.mWindow;
        if (window2) ((SelectWarpPoint*)window2)->clearPoint();
    }
}

void MenuMgr::showPins()
{
    for (s32 i = 0; i < 3; i++) {
        Pin** p = &mPins[safeIndex(i, 3)];
        if (*p) mPins[safeIndex(i, 3)]->requestIn();
    }
}

void func_0051BDF0(MenuMgr* a0)
{
    if ((u16)a0->mTopSlot.mIndex != 1) {
        LayoutWindow* window = a0->mTopSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            a0->mTopSlot.mWindow->skipOut();
        }
        a0->mTopSlot.SharedWindowSlot::create(1);
    }
    LayoutWindow* window2 = a0->mTopSlot.mWindow;
    if (!window2) return;
    func_00472E5C(window2);
}

void MenuMgr::openAnalogTimer()
{
    AnalogTimer* analogTimer = mAnalogTimer;
    if (analogTimer && (u8)analogTimer->mState == 0 && (u8)analogTimer->mNextState == 0) analogTimer->mNextState = 1;
}

void MenuMgr::showStadiumResult()
{
    Stadium* stadium = mStadium;
    if (!stadium) return;
    stadium->showResult();
}

void MenuMgr::reopenDestinationIcons()
{
    for (s32 i = 0; i < 8; i++) {
        DestinationIcon** p = &mDestinationIcons[safeIndex(i, 8)];
        if (*p) {
            DestinationIcon* destinationIcons = mDestinationIcons[safeIndex(i, 8)];
            if ((u8)destinationIcons->mState == 0 && (u8)destinationIcons->mNextState == 0) {
                DestinationIcon** p2 = &mDestinationIcons[safeIndex(i, 8)];
                if ((*p2)->mIndex > -1) mDestinationIcons[safeIndex(i, 8)]->mNextState = 1;
            }
        }
    }
}

s32 func_005391C4(S_005391C4* a0)
{
    S_005391C4_10* s_005391C4_10 = a0->unk10;
    return s_005391C4_10 ? s_005391C4_10->unkFC : -1;
}

bool SoundHandle::isSoundIdChanged()
{
    SndObj* sndObj = mSndObj;
    if (sndObj) sndObj = (SndObj*)sndObj->mIsSoundIdChanged;
    return (s32)sndObj;
}

nw::snd::SoundAmbientParam* SoundHandle::getAmbientParam()
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return (nw::snd::SoundAmbientParam*)sndObj;
    return sndObj->getAmbientParam();
}

bool SoundHandle::isAttached()
{
    s32 sndObj = (s32)mSndObj;
    if (sndObj != 0) sndObj = 1;
    return sndObj;
}

nw::lyt::Pane* TouchArea::findPane(const sead::SafeString& name)
{
    nw::lyt::Pane* pane = mPane;
    if (!pane) return pane;
    return (nw::lyt::Pane*)pane->isHit((sead::Vector2f*)&name);
}

u8 PlayerMgr::getLiverBlueNum()
{
    return mPlayer->mItems.mLiverBlueNum;
}

s32 PlayerMgr::getButtonItem(s32 button)
{
    return mPlayer->mItemSlots[button].mItem;
}

bool PlayerMgr::isSwimming_00556AC4()
{
    s32 v;
    if (mStateMgr->getStateGroup() == cPlayerStateGroup_Swim) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

u8 PlayerMgr::getLiverPurpleNum()
{
    return mPlayer->mItems.mLiverPurpleNum;
}

u8 PlayerMgr::getLiverYellowNum()
{
    return mPlayer->mItems.mLiverYellowNum;
}

s32 func_0058DEB8(S_0058DEB8* a0)
{
    s32 v2;
    S_0058DEB8_70* s_0058DEB8_70 = a0->unk70;
    if (s_0058DEB8_70 && (s_0058DEB8_70->unkD != 0 || s_0058DEB8_70->unkE != 0)) {
        s16 v = a0->unk74;
        if (v == 0 || v == 1) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

s32 func_0058DEF4()
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if (((u32)course <= 5 || (u32)(course - 0x16) <= 4) && (u32)(course - 2) > 3 && (u32)(course - 0x16) > 1 && (u32)(course - 4) > 1) {
            if (course != cCourse_DungeonWind) {
                if (course > cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) return 1;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    return 1;
                }
                if (!sEventMgr->isAnyFlagOn(0x3A4, 0x3B0)) return 0;
            }
            return 1;
        }
    }
    return 0;
}

bool MenuMgr::isItemMessageShown()
{
    LayoutWindow* window = mTopSlot.mWindow;
    return window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) && (u16)mTopSlot.mIndex == 0 ? 1 : 0;
}
