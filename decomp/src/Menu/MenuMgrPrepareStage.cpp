#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/FrameHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/MainGameScene.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Layout/Wipe.hpp"
#include "Menu/DemoSkipButton.hpp"
#include "Menu/DigitalTimer.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/GiriGiriResult.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MaskKinstaButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/SellKimo.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/Stadium.hpp"
#include "Minigame/StadiumBottom.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void MenuMgr::prepareStage()
{
    s32 hidesScene;
    s32 prevHeap;
    MainSystemBase* mainSystemBase2;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        sead::Heap* heap = sead::FrameHeap::tryCreate(0, "UIMgrGame", NULL, 1, false);
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2->mLocation.mCourse == cCourse_FieldLight) {
            s32 stage = sStageMgr2->mLocation.mStage;
            if (stage == 0x28 || stage == 0x2B) {
                sLayoutArchiveMgr->load(6, NULL);
                Epilogue* epilogue_ = new Epilogue();
                mEpilogue = epilogue_;
                ((LayoutWindow*)epilogue_)->addToDrawList(2);
                mCreateFlags |= 32;
                mFlags |= 0x100;
            }
        }
        if ((mCreateFlags & 32) != 0) {
            if (mDemoSkipButton) goto L5C;
            sLayoutArchiveMgr->load(4, NULL);
            DemoSkipButton* demoSkipButton_ = new DemoSkipButton();
            mDemoSkipButton = demoSkipButton_;
            ((LayoutWindow*)demoSkipButton_)->addToDrawList(4);
            mDemoSkipButton->requestIn();
            mDemoSkipButton->skipIn();
            mCreateFlags &= ~32;
        }
        if (!mDemoSkipButton && !isDemo10Stage()) {
            Course course = sStageMgr2->mLocation.mCourse;
            if (course == cCourse_FieldLight) {
                if (sStageMgr2->mLocation.mStage != 0x2A) goto L7F;
            } else if (course != cCourse_CaveDark || sStageMgr2->mLocation.mStage != 9) {
                goto L7F;
            }
            mFlags |= 0x240;
        L7F:;
            if ((mFlags & 128) == 0 && !hidesMainGameScene()) {
                hidesScene = 0;
                Event* current = sEventMgr->mCurrent;
                RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
                if (!roomChangeEvent || roomChangeEvent->mKind != cRoomChangeKind_Menu) goto LAA;
            }
            hidesScene = 1;
        LAA:;
            mFlags &= ~128;
            if (hidesScene == 0) {
                u8 createFlags = mCreateFlags;
                if (createFlags << 0x1D >= 0) {
                    mMainGameScene->requestIn();
                    mMainGameScene->skipIn();
                    mMainGameScene->updateVisibility();
                    goto LC2;
                }
            }
            mMainGameScene->requestClose();
            mMainGameScene->skipOut();
        LC2:;
            Course course2 = sStageMgr->mLocation.mCourse;
            Course v30 = course2;
            s32 v31 = 7;
            if (v30 != v31) {
                v30 = course2;
                v31 = 0x25;
            }
            MainSystemBase* mainSystemBase = mMainSystemBase;
            if (v30 == v31) {
                mainSystemBase->requestClose();
                mMainSystemBase->skipOut();
            } else {
                mainSystemBase->enterStage();
                mMainSystemBase->requestIn();
                mMainSystemBase->skipIn();
                if ((mFlags & 64) != 0) removeFocusWindow(sWindowFocusMgr, mMainSystemBase);
            }
            mShadowLinkMenu->prepareStage();
            mCounterDisplay->prepareStage();
            goto LDC;
        }
    L5C:;
        mainSystemBase2 = mMainSystemBase;
        if ((u8)mainSystemBase2->mState != 0 || (u8)mainSystemBase2->mNextState != 0) {
            s32 v47 = mainSystemBase2->mFlags & ~1;
            mainSystemBase2->mFlags = v47;
            mMainSystemBase->mFlags = v47 & ~2;
        }
        mMainGameScene->requestClose();
        mMainGameScene->skipOut();
        mFlags |= 4;
    LDC:;
        Course course3 = sStageMgr->mLocation.mCourse;
        if (course3 != cCourse_CrossBattle) {
            if (course3 != cCourse_TestCrossBattle) {
                if ((u32)(course3 - 9) <= 0xC) {
                    if ((mCreateFlags & 16) == 0) {
                        if ((mCreateFlags & 64) == 0) goto L15A;
                        goto L14C;
                    }
                } else {
                    if ((mCreateFlags & 1) != 0) {
                        sLayoutArchiveMgr->load(0xD, NULL);
                        mSelectPowerUp = new SelectPowerUp();
                        mCreateFlags &= ~1;
                        MaskKinstaButton* maskKinstaButton_ = new MaskKinstaButton();
                        mMaskKinstaButton = maskKinstaButton_;
                        ((LayoutWindow*)maskKinstaButton_)->addToDrawList(4);
                    }
                    if ((mCreateFlags & 4) != 0) {
                        sLayoutArchiveMgr->load(0xF, NULL);
                        mStadium = new Stadium();
                        StadiumBottom* stadiumBottom_ = new StadiumBottom();
                        mStadiumBottom = stadiumBottom_;
                        field<u8>(stadiumBottom_, 0xE) = 1;
                        mStadiumBottom->skipIn();
                        mCreateFlags &= ~4;
                        MainSystemBase* mainSystemBase3 = mMainSystemBase;
                        s32 v63 = mainSystemBase3->mFlags & ~1;
                        mainSystemBase3->mFlags = v63;
                        mMainSystemBase->mFlags = v63 & ~2;
                    }
                    if ((mCreateFlags & 8) == 0) {
                        if ((mCreateFlags & 16) == 0) {
                            if ((mCreateFlags & 64) == 0) goto L15A;
                            goto L14C;
                        }
                    } else {
                        mGiriGiriResult = new GiriGiriResult();
                        mCreateFlags &= ~8;
                        if ((mCreateFlags & 16) == 0) {
                            if ((mCreateFlags & 64) == 0) goto L15A;
                            goto L14C;
                        }
                    }
                }
            } else if ((mCreateFlags & 16) == 0) {
                if ((mCreateFlags & 64) == 0) goto L15A;
                goto L14C;
            }
        } else if ((mCreateFlags & 16) == 0) {
            if ((mCreateFlags & 64) == 0) goto L15A;
            goto L14C;
        }
        mDigitalTimer = new DigitalTimer();
        mCreateFlags &= ~16;
        if ((mCreateFlags & 64) == 0) goto L15A;
    L14C:;
        sLayoutArchiveMgr->load(0xC, NULL);
        mSellKimo = new SellKimo();
        mCreateFlags &= ~64;
    L15A:;
        heap->adjust();
        sead::Heap* heap2 = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void MenuMgr::skipWipe()
{
    Wipe* wipe = mWipe;
    s32 isClosed = (u8)wipe->mState != 0 || (u8)wipe->mNextState != 0 ? 0 : 1;
    if ((isClosed ^ 1) == 0) return;
    wipe->requestClose();
    mWipe->skipOut();
}

void MenuMgr::closeWarpMap()
{
    LayoutWindow* window = mBottomSlot.mWindow;
    if (window && (u8)window->mState == 3 && (u8)window->mNextState == 3 && (u16)mBottomSlot.mIndex == 2) {
        s8 state = field<s8>(window, 0xCC);
        if (state != 4) {
            if (state != -1) {
                s32 exitTable = field<s32>(window, 0xE8);
                if (field<s32>(exitTable, state * 8) == 0) {
                    s32 v3 = field<s32>(exitTable, state * 8 + 0x4);
                    if ((v3 & 1) == 0 || v3 == 0) goto L2A;
                }
                pcall<void>(field<s32>(window, 0xDC), (void*)(exitTable + (state << 3)), 4);
            }
        L2A:;
            s32 events = field<s32>(window, 0xD8);
            u8 prevState = field<u8>(window, 0xCC);
            field<u8>(window, 0xCC) = 4;
            field<s32>(window, 0xC8) = 0;
            field<u8>(window, 0xCD) = prevState;
            if (events != 0) {
                const char* p = ((u32)field<s32>(window, 0xD0) > 4 ? (sead::SafeString*)(field<s32>(window, 0xD4) + 0x90) : (sead::SafeString*)field<s32>(window, 0xD4))->cstr();
                ((EventPlayer*)field<s32>(window, 0xD8))->start(p);
            }
            s8 newState = field<s8>(window, 0xCC);
            s32 enterTable = field<s32>(window, 0xE0);
            if (field<s32>(enterTable, newState * 8) == 0) {
                s32 v12 = field<s32>(enterTable, newState * 8 + 0x4);
                if ((v12 & 1) == 0 || v12 == 0) goto L59;
            }
            pcall<void>(field<s32>(window, 0xDC), (void*)(enterTable + (newState << 3)));
        }
    }
L59:;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && (u8)mainSystemBase->mState == 3 && (u8)mainSystemBase->mNextState == 3) mainSystemBase->requestCloseWarpMap();
    LayoutWindow* window2 = mTopSlot.mWindow;
    if (!window2) return;
    window2->requestClose();
}
