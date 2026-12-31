#include "Menu/CollectContents.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Input/Pad.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/CollectIcon.hpp"
#include "Menu/CollectLoadState.hpp"
#include "Menu/CollectTutorial.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectFrame.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/BackgroundThread.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 sCollectIconNeighbors[104];
extern u8 data_006F68C4[];

void WidgetGroup::removeChild(LayoutWidget* widget)
{
    s32 i;
    LayoutWidget** p2;
    s32 ptrNum = mWidgets.mPtrNum;
    if (ptrNum <= 0) {
        i = 0;
    } else {
        i = ptrNum & 1;
        s32 j = 0;
        if (i > 0) {
            LayoutWidget** p = mWidgets.ptrs();
            while (p[j] != widget) {
                j++;
                if (i <= j) goto L14;
            }
            i = j;
            goto L20;
        }
    }
L14:;
    if (i >= ptrNum) goto L25;
    p2 = mWidgets.ptrs();
    for (;;) {
        if (p2[i] == widget) goto L20;
        if (p2[i + 1] == widget) break;
        i += 2;
        if (ptrNum <= i) goto L25;
    }
    i++;
L20:;
    if (i >= 0) ((sead::PtrArrayImpl*)&mWidgets)->erase(i, 1);
L25:;
    if (mIsAdded) {
        LayoutWindow* window = mWindow;
        if (window) window->removeWidget(widget);
    }
}

// Whether the player has it: by the levels of the items, or by the event flags of the monster parts and the sages.
bool CollectIcon::isOwned(s32 item)
{
    s32 itemLevel;
    s32 itemLevel2;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    switch (item) {
    case 0:
        if (sPlayerMgr2->getSwordLevel() != 4) return true;
        return false;
    case 2:
        itemLevel = sPlayerMgr2->getItemLevel(1);
        if (itemLevel != 0) return true;
        break;
    case 3:
        itemLevel = sPlayerMgr2->getItemLevel(0x17);
        if (itemLevel != 0) return true;
        break;
    case 4:
        itemLevel = sPlayerMgr2->getItemLevel(0x1E);
        if (itemLevel != 0) return true;
        break;
    case 5:
        itemLevel = sPlayerMgr2->getItemLevel(32);
        if (itemLevel != 0) return true;
        break;
    case 6:
        if (sPlayerMgr2->getItemLevel(0x1C) != 0) return true;
        itemLevel = sPlayerMgr2->getItemLevel(0x1D);
        if (itemLevel != 0) return true;
        break;
    case 7:
        itemLevel = sPlayerMgr2->getItemLevel(0x21);
        if (itemLevel != 0) return true;
        break;
    case 8:
        itemLevel = sPlayerMgr2->getItemLevel(0x26);
        if (itemLevel != 0) return true;
        break;
    case 9:
        itemLevel = sPlayerMgr2->getItemLevel(0x19);
        if (itemLevel != 0) return true;
        break;
    case 10:
        itemLevel = sPlayerMgr2->getItemLevel(0x18);
        if (itemLevel != 0) return true;
        break;
    case 11:
        if (sPlayerMgr2->getItemLevel(0x1A) != 0) return true;
        itemLevel2 = sPlayerMgr2->getItemLevel(0x1B);
        if (itemLevel2 != 0) return true;
        return itemLevel2;
    case 14:
        if (sPlayerMgr2->getKinStaTotal() <= 0) return false;
        return true;
    case 15:
        return sEventMgr->isFlagOn(0x38B);
    case 16:
        return sEventMgr->isFlagOn(0x38C);
    case 17:
        return sEventMgr->isFlagOn(0x38A);
    case 18:
        return sEventMgr->isFlagOn(0x3BB);
    case 19:
        return sEventMgr->isFlagOn(0x219);
    case 20:
        return sEventMgr->isFlagOn(0x22D);
    case 21:
        return sEventMgr->isFlagOn(0x269);
    case 22:
        return sEventMgr->isFlagOn(0x291);
    case 23:
        return sEventMgr->isFlagOn(0x27D);
    case 24:
        return sEventMgr->isFlagOn(0x255);
    case 25:
        return sEventMgr->isFlagOn(0x241);
    case 1: case 12: case 13: default:
        return true;
    }
    return itemLevel;
}

// The frame of the icon animation, which depends on the item's level.
s32 CollectIcon::getIconFrame(s32 item)
{
    s32 swordLevel;
    s32 itemLevel;
    s32 itemLevel2;
    s32 flagFrame;
    s32 itemLevel3;
    s32 frame;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    switch (item) {
    case 0:
        swordLevel = sPlayerMgr2->getSwordLevel();
        if (swordLevel != 0 && swordLevel != 1 && swordLevel != 2 && swordLevel != 3) swordLevel = 0;
        break;
    case 1:
        itemLevel = sPlayerMgr2->getItemLevel(0x1F);
        if (itemLevel != 2) {
            if (itemLevel == 3) {
                swordLevel = 5;
                break;
            }
            if (itemLevel == 4) {
                swordLevel = 6;
                break;
            }
        }
        return 4;
    case 2:
        itemLevel2 = sPlayerMgr2->getItemLevel(1);
        if (itemLevel2 == 2 || itemLevel2 != 3) return 7;
        swordLevel = 8;
        break;
    case 3:
        if (sEventMgr->isFlagOn(0xFA)) {
            flagFrame = 0xA;
        } else {
            flagFrame = 9;
        }
        return flagFrame;
    case 4:
        itemLevel3 = sPlayerMgr2->getItemLevel(0x1E);
        if (itemLevel3 == 2 || itemLevel3 != 3) return 0xB;
        swordLevel = 0xC;
        break;
    case 5:
        return 0xD;
    case 6:
        if (sPlayerMgr2->getItemLevel(0x1C) != 0) {
            frame = 0xF;
        } else {
            frame = 0xE;
        }
        return frame;
    case 7:
        return 16;
    case 8:
        return 0x11;
    case 9:
        return 0x12;
    case 10:
        return 0x13;
    case 11:
        return 0x14;
    case 12:
        return sPlayerMgr2->getHeartPieceNum() + 0x15;
    case 13:
        return 0x19;
    case 14:
        return 0x1A;
    case 15:
        return 0x1B;
    case 16:
        return 0x1D;
    case 17:
        return 0x1C;
    case 18:
        return 0x1E;
    case 19:
        return 32;
    case 20:
        return 0x24;
    case 21:
        return 0x25;
    case 22:
        return 0x1F;
    case 23:
        return 0x21;
    case 24:
        return 0x22;
    case 25:
        return 0x23;
    default:
        return 0x26;
    }
    return swordLevel;
}

void CollectContents::updateWait()
{
    CollectIcon* oldIcon;
    s32 i = 0;
    s32 v = i;
    s32 selected = mSelected;
    for (;;) {
        if (selected != i) {
            CollectIcon** p = &mIcons[safeIndex(i, 0x1A)];
            if ((*p)->mIsTouched) {
                mIcons[safeIndex(i, 0x1A)]->select(true);
                s32 selected4 = mSelected;
                if (selected4 <= -1) goto L9A;
                oldIcon = mIcons[safeIndex(selected4, 0x1A)];
                if (!oldIcon->mIsSelected) goto L8E;
                goto L21;
            }
        }
        i++;
        if ((u32)i < 0x1A) continue;
        break;
    L8E:;
        oldIcon->mTouchAnim.stop();
        oldIcon->mDecideAnim.stop();
        oldIcon->mReleaseAnim.mMode = 2;
        oldIcon->mReleaseAnim.play(1.0f);
    L21:;
        oldIcon->mIsTouched = v;
        oldIcon->mIsSelected = v;
    L9A:;
        mSelected = i;
        return;
    }
    bool isFocused = hasWindowFocus(sWindowFocusMgr, mWindow);
    if (isFocused) {
        u8 padIndex = mWindow->mPadIndex;
        Pad* pad = &sPadMgr->mPads[padIndex];
        if ((s32)((pad->mBase.mPadTrig | pad->mBase.mPadRepeat) & 0xFF0000) != 0 && (s32)(pad->mBase.mPadHold & 0x8000) == 0) {
            bool isFrameShown = sMenuMgr->isSelectFrameShown();
            if (!isFrameShown) {
                mIcons[0]->select(true);
                s32 selected2 = mSelected;
                if (selected2 > -1) {
                    CollectIcon* oldIcon2 = mIcons[safeIndex(selected2, 0x1A)];
                    if (!oldIcon2->mIsSelected) {
                        oldIcon2->mTouchAnim.stop();
                        oldIcon2->mDecideAnim.stop();
                        oldIcon2->mReleaseAnim.mMode = 2;
                        oldIcon2->mReleaseAnim.play(1.0f);
                    }
                    oldIcon2->mIsTouched = v;
                    oldIcon2->mIsSelected = v;
                }
                mSelected = v;
            } else {
                u32 triggered = pad->mBase.mPadTrig;
                i = -1;
                s32 buttons = pad->mBase.mPadRepeat | triggered;
                if ((buttons & 0x110000) == 0) {
                    if ((buttons & 0x220000) == 0) {
                        if ((buttons & 0x440000) == 0) {
                            if ((buttons & 0x880000) != 0) i = sCollectIconNeighbors[mSelected * 4 + 3];
                        } else {
                            i = sCollectIconNeighbors[mSelected * 4 + 2];
                        }
                    } else {
                        i = sCollectIconNeighbors[mSelected * 4 + 1];
                    }
                } else {
                    i = sCollectIconNeighbors[mSelected * 4];
                }
                if (i > -1) {
                    mIcons[safeIndex(i, 0x1A)]->select((s32)(triggered & 0xFF0000) != 0 ? 1 : 0);
                    s32 selected3 = mSelected;
                    if (selected3 <= -1) goto L9A;
                    oldIcon = mIcons[safeIndex(selected3, 0x1A)];
                    if (oldIcon->mIsSelected) goto L21;
                    goto L8E;
                }
            }
        }
    }
}

// Shows what the player has and writes the numbers under rupees, Maiamai, monster parts and ore.
void CollectContents::startIn()
{
    s32 text[7];
    s32 isOwned;
    s32 noOre;
    CollectIcon* icon2;
    sLayoutMgr->showCapture(false);
    s32 i = 0;
    s32 zero_ = i;
    do {
        CollectIcon* icon = mIcons[safeIndex(i, 0x1A)];
        isOwned = CollectIcon::isOwned(icon->mItem);
        nw::lyt::Pane* pane = icon->mLayout->findPane("P_Icon_00");
        if (!pane) {
            if (isOwned == 0) goto L48;
        } else {
            icon->mIconAnim.setFrame((f32)CollectIcon::getIconFrame(icon->mItem));
            if (isOwned == 0) {
                AnimLayout* layout = icon->mLayout;
                layout->mFlags |= 2;
                u8 flags = pane->mFlags;
                if ((flags & 1) == 0) goto L48;
                pane->mFlags = flags & 0xFE;
                goto L48;
            }
            u8 flags2 = pane->mFlags;
            AnimLayout* layout2 = icon->mLayout;
            if ((flags2 & 1) == 0) {
                pane->mFlags = flags2 & 0xFE | 1;
                layout2->mFlags |= 2;
            }
        }
        icon2 = mIcons[safeIndex(i, 0x1A)];
        if ((u8)icon2->mState == 0 && (u8)icon2->mNextState == 0) mIcons[safeIndex(i, 0x1A)]->mNextState = 1;
    L48:;
        addChild(mIcons[safeIndex(i, 0x1A)]);
        i++;
    } while ((u32)i < 0x1A);
    WidgetGroup::startIn();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 itemLevel = sPlayerMgr2->getItemLevel(0x2C);
    if ((u32)itemLevel < 3) {
        nw::lyt::Pane* pane2 = mLayout->findPane("P_PowerUpSword_00");
        if (pane2) {
            u8 flags3 = pane2->mFlags;
            if ((flags3 & 1) != 0) pane2->mFlags = flags3 & 0xFE;
        }
    } else {
        AnimLayout* layout3 = mLayout;
        nw::lyt::Pane* pane3 = mLayout->findPane("P_PowerUpSword_00");
        if (pane3) {
            u8 flags4 = pane3->mFlags;
            if ((flags4 & 1) == 0) {
                pane3->mFlags = flags4 & 0xFE | 1;
                layout3->mFlags |= 2;
            }
        }
    }
    field<s32>(text, 0x4) = (s32)text + 0xC;
    field<s32>(text, 0x8) = 8;
    field<u16>(text, 0x1A) = zero_;
    field<u16>(text, 0xC) = zero_;
    field<s32>(text, 0x0) = (s32)data_006F68C4;
    ((sead::WBufferedSafeString*)text)->format(L"%d", sPlayerMgr2->getRupeeNum());
    nw::lyt::Pane* pane4 = mLayout->findPane(sCollectRupeePaneName);
    if (pane4) {
        s32 runtimeTypeInfo = pane4->getRuntimeTypeInfo();
        while ((u32)runtimeTypeInfo != (u32)(s32)&sGameTextBoxTypeInfo) {
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
            if (runtimeTypeInfo == 0) goto LB8;
        }
        if (pane4) {
            const char* p = ((sead::SafeString*)text)->cstr();
            s32 j = 0;
            for (;;) {
                if (field<u16>(p, j * 2) != 0) {
                    j++;
                    if (j <= 0x40000) continue;
                    break;
                }
                if (j > 0x40000) break;
            LAC:;
                const char* p2 = ((sead::SafeString*)text)->cstr();
                vcall<void>(pane4, 0x60, (s32)p2, 0, (u16)j);
                goto LB8;
            }
            j = zero_;
            goto LAC;
        }
    }
LB8:;
    bool v20 = CollectIcon::isOwned(0xE);
    if (v20) {
        ((sead::WBufferedSafeString*)text)->format(L"%d", sPlayerMgr2->getKinStaTotal());
        nw::lyt::Pane* pane5 = mLayout->findPane(sCollectKinstaPaneName);
        if (pane5) {
            s32 runtimeTypeInfo7 = pane5->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo7 != (u32)(s32)&sGameTextBoxTypeInfo) {
                runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
                if (runtimeTypeInfo7 == 0) goto LF2;
            }
            if (pane5) {
                const char* p3 = ((sead::SafeString*)text)->cstr();
                s32 k = 0;
                while (field<u16>(p3, k * 2) != 0) {
                    k++;
                    if (k <= 0x40000) continue;
                LE5:;
                    k = zero_;
                LE6:;
                    const char* p4 = ((sead::SafeString*)text)->cstr();
                    vcall<void>(pane5, 0x60, (s32)p4, 0, (u16)k);
                    goto LF2;
                }
                if (k <= 0x40000) goto LE6;
                goto LE5;
            }
        }
    }
LF2:;
    bool v27 = CollectIcon::isOwned(0xF);
    if (v27) {
        ((sead::WBufferedSafeString*)text)->format(L"%d", sPlayerMgr2->getLiverBlueNum());
        nw::lyt::Pane* pane6 = mLayout->findPane(sCollectKimoBluePaneName);
        if (pane6) {
            s32 runtimeTypeInfo13 = pane6->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo13 != (u32)(s32)&sGameTextBoxTypeInfo) {
                runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
                if (runtimeTypeInfo13 == 0) goto L13C;
            }
            if (pane6) {
                const char* p5 = ((sead::SafeString*)text)->cstr();
                s32 m = 0;
                while (field<u16>(p5, m * 2) != 0) {
                    m++;
                    if (m <= 0x40000) continue;
                L12F:;
                    m = zero_;
                L130:;
                    const char* p6 = ((sead::SafeString*)text)->cstr();
                    vcall<void>(pane6, 0x60, (s32)p6, 0, (u16)m);
                    goto L13C;
                }
                if (m <= 0x40000) goto L130;
                goto L12F;
            }
        }
    }
L13C:;
    bool v34 = CollectIcon::isOwned(16);
    if (v34) {
        ((sead::WBufferedSafeString*)text)->format(L"%d", sPlayerMgr2->getLiverYellowNum());
        nw::lyt::Pane* pane7 = mLayout->findPane(sCollectKimoYellowPaneName);
        if (pane7) {
            s32 runtimeTypeInfo19 = pane7->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo19 != (u32)(s32)&sGameTextBoxTypeInfo) {
                runtimeTypeInfo19 = field<s32>(runtimeTypeInfo19, 0x0);
                if (runtimeTypeInfo19 == 0) goto L176;
            }
            if (pane7) {
                const char* p7 = ((sead::SafeString*)text)->cstr();
                s32 n = 0;
                for (;;) {
                    if (field<u16>(p7, n * 2) != 0) {
                        n++;
                        if (n <= 0x40000) continue;
                        break;
                    }
                    if (n > 0x40000) break;
                L16A:;
                    const char* p8 = ((sead::SafeString*)text)->cstr();
                    vcall<void>(pane7, 0x60, (s32)p8, 0, (u16)n);
                    goto L176;
                }
                n = zero_;
                goto L16A;
            }
        }
    }
L176:;
    bool v41 = CollectIcon::isOwned(0x11);
    if (v41) {
        ((sead::WBufferedSafeString*)text)->format(L"%d", sPlayerMgr2->getLiverPurpleNum());
        nw::lyt::Pane* pane8 = mLayout->findPane(sCollectKimoPurplePaneName);
        if (pane8) {
            s32 runtimeTypeInfo25 = pane8->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo25 != (u32)(s32)&sGameTextBoxTypeInfo) {
                runtimeTypeInfo25 = field<s32>(runtimeTypeInfo25, 0x0);
                if (runtimeTypeInfo25 == 0) goto L1B0;
            }
            if (pane8) {
                const char* p9 = ((sead::SafeString*)text)->cstr();
                s32 v46 = 0;
                while (field<u16>(p9, v46 * 2) != 0) {
                    v46++;
                    if (v46 <= 0x40000) continue;
                L1A3:;
                    v46 = zero_;
                L1A4:;
                    const char* p10 = ((sead::SafeString*)text)->cstr();
                    vcall<void>(pane8, 0x60, (s32)p10, 0, (u16)v46);
                    goto L1B0;
                }
                if (v46 <= 0x40000) goto L1A4;
                goto L1A3;
            }
        }
    }
L1B0:;
    bool v49 = CollectIcon::isOwned(0x12);
    if (v49) {
        s32 oreNum = 0;
        s32 itemLevel2 = sPlayerMgr2->getItemLevel(0x2B);
        if (itemLevel2 != 0) oreNum = 1;
        s32 itemLevel3 = sPlayerMgr2->getItemLevel(0x28);
        if (itemLevel3 != 0) oreNum++;
        s32 itemLevel4 = sPlayerMgr2->getItemLevel(0x2A);
        if (itemLevel4 != 0) oreNum++;
        s32 itemLevel5 = sPlayerMgr2->getItemLevel(0x29);
        if (itemLevel5 != 0) oreNum++;
        s32 swordLevel = sPlayerMgr2->getSwordLevel();
        if (swordLevel == 2) {
            oreNum -= 2;
            noOre = 0;
            if (oreNum >= 0) goto L1DD;
        } else {
            s32 swordLevel2 = sPlayerMgr2->getSwordLevel();
            if (swordLevel2 != 3) goto L1DD;
            oreNum -= 4;
            noOre = 0;
            if (oreNum >= 0) goto L1DD;
        }
        oreNum = noOre;
    L1DD:;
        ((sead::WBufferedSafeString*)text)->format(L"%d", oreNum);
        nw::lyt::Pane* pane9 = mLayout->findPane(sCollectKousekiPaneName);
        if (pane9) {
            s32 runtimeTypeInfo31 = pane9->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo31 != (u32)(s32)&sGameTextBoxTypeInfo) {
                runtimeTypeInfo31 = field<s32>(runtimeTypeInfo31, 0x0);
                if (runtimeTypeInfo31 == 0) goto L210;
            }
            if (pane9) {
                const char* p11 = ((sead::SafeString*)text)->cstr();
                s32 v56 = 0;
                while (field<u16>(p11, v56 * 2) != 0) {
                    v56++;
                    if (v56 <= 0x40000) continue;
                L203:;
                    v56 = zero_;
                L204:;
                    const char* p12 = ((sead::SafeString*)text)->cstr();
                    vcall<void>(pane9, 0x60, (s32)p12, 0, (u16)v56);
                    goto L210;
                }
                if (v56 <= 0x40000) goto L204;
                goto L203;
            }
        }
    }
L210:;
    playSE(sead::SafeString("SE_S_COLLECT_APPEAR_ITEM"), NULL);
    mSelected = -1;
}

void CollectContents::startOut()
{
    InOutWidget::startOut();
    s32 selected = mSelected;
    if (selected > -1) {
        CollectIcon* icon = mIcons[safeIndex(selected, 0x1A)];
        if (!icon->mIsSelected) {
            icon->mTouchAnim.stop();
            icon->mDecideAnim.stop();
            icon->mReleaseAnim.mMode = 2;
            icon->mReleaseAnim.play(1.0f);
        }
        sMenuMgr->hideSelectFrame();
        icon->mIsTouched = false;
        icon->mIsSelected = false;
        mSelected = -1;
    }
    sMenuMgr->hideCollectTutorial();
    sLayoutMgr->hideCapture();
}

// Runs in the thread that loads the layout, so that the game goes on meanwhile.
void CollectContents::createLayout()
{
    sead::Heap* heap = sMenuMgr->mBottomSlot.mHeap;
    sead::Heap* oldHeap = heap ? sHeapMgr->setCurrentHeap(heap) : (sead::Heap*)1;
    sAreTextCommandsDynamic = true;
    init(sCollectContentsLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPriority = 0x43;
    for (s32 i = 0; i < 26; i++) mIcons[i] = new CollectIcon(mLayout, i);
    mLoadState = cCollectLoadState_Ready;
    mLoadThread->requestQuit();
    delete mLoadThread;
    sAreTextCommandsDynamic = false;
    if (oldHeap != (sead::Heap*)1) sHeapMgr->setCurrentHeap(oldHeap);
}

void CollectContents::update()
{
    CollectLoadState loadState = mLoadState;
    if (loadState == cCollectLoadState_Loading) {
        if (field<u8>(mLoadThread, 0x10C) == 0) createLayout();
    } else if (loadState == cCollectLoadState_Ready) {
        Widget::update();
    }
}

void CollectContents::onHidden()
{
    WidgetGroup::onHidden();
    sLayoutMgr->hideCapture();
    s32 i = 0;
    s32 zero_ = i;
    do {
        CollectIcon* icon = mIcons[safeIndex(i, 0x1A)];
        if ((u8)icon->mState != 0 || (u8)icon->mNextState != 0) {
            CollectIcon* icon2 = mIcons[safeIndex(i, 0x1A)];
            icon2->onHidden();
            icon2->mNextState = zero_;
            icon2->mState = zero_;
        }
        removeChild(mIcons[safeIndex(i, 0x1A)]);
        i++;
    } while ((u32)i < 0x1A);
    mLayout = (AnimLayout*)zero_;
    mLoadState = (CollectLoadState)zero_;
    sLayoutArchiveMgr->unload(1);
    sead::Heap* heap = mHeap;
    if (heap) {
        heap->destroy();
        mHeap = (sead::Heap*)zero_;
    }
}

void CollectIcon::select(bool isTouched)
{
    if (!mIsSelected) {
        mTouchAnim.stop();
        mDecideAnim.stop();
        mReleaseAnim.mMode = 0;
        mReleaseAnim.play(1.0f);
    }
    nw::lyt::Pane* pane = mLayout->findPane("N_SelectBtn_00");
    sMenuMgr->setSelectFrame(pane);
    sMenuMgr->showSelectFrame();
    playSE(sead::SafeString("SE_S_COLECT_SELECT"), NULL);
    if (!CollectIcon::isOwned(mItem)) {
        sMenuMgr->hideCollectTutorial();
        return;
    }
    sMenuMgr->showCollectTutorial(mItem, isTouched);
    playSE(sead::SafeString("SE_S_COLECT_MSG_APPEAR"), NULL);
}

void MenuMgr::hideSelectFrame()
{
    SelectFrame* selectFrame = mSelectFrame;
    if (!selectFrame) return;
    selectFrame->requestClose();
}

void MenuMgr::showSelectFrame()
{
    SelectFrame* selectFrame = mSelectFrame;
    if (!selectFrame) return;
    selectFrame->requestIn();
}

void MenuMgr::setSelectFrame(nw::lyt::Pane* pane)
{
    SelectFrame* selectFrame = mSelectFrame;
    if (!selectFrame) return;
    selectFrame->setPane(pane);
}

void MenuMgr::showCollectTutorial(s32 item, bool isTouched)
{
    if ((u16)mTopSlot.mIndex != 2) mTopSlot.SharedWindowSlot::create(2);
    LayoutWindow* window = mTopSlot.mWindow;
    if (!window) return;
    ((CollectTutorial*)window)->show(item, isTouched);
}

void MenuMgr::hideCollectTutorial()
{
    LayoutWindow* window = mTopSlot.mWindow;
    if (!window) return;
    window->requestClose();
}

s32 PlayerMgr::getHeartPieceNum()
{
    return mPlayer->mLife.mPieceNum;
}

bool MenuMgr::isSelectFrameShown()
{
    SelectFrame* selectFrame = mSelectFrame;
    if (selectFrame) selectFrame = (SelectFrame*)(((u8)selectFrame->mState != 0 || (u8)selectFrame->mNextState != 0 ? 0 : 1) ^ 1);
    return (s32)selectFrame;
}
