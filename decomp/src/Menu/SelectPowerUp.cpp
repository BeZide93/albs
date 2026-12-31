#include "Menu/SelectPowerUp.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Viewport.hpp"
#include "Layout/ArrowButton.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconInfo.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/ScrollSelector.hpp"
#include "Menu/SelectPowerUpDelegate.hpp"
#include "Menu/SelectPowerUpEntry.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

extern s32 data_006A6150;
extern s32 data_006A6154;
extern s32 data_006A6158;
extern s32 data_006A615C;
extern s32 data_006A6160;
extern s32 data_006A6164;
extern u8 data_006A6168[];
extern s32 data_006A616C;
extern s32 sPowerUpItems[9];
extern const char* sItemNameLabels[26];

void ItemIcon::setItemVisible(s32 isVisible)
{
    ItemIcon* self = this;
    nw::lyt::Pane* itemPane = self->mItemPane;
    if (itemPane) {
        u8 flags = itemPane->mFlags;
        self = (ItemIcon*)self->LayoutWidget::mLayout;
        s32 v = flags & 1;
        if (v != 0) v = 1;
        if (v != isVisible) {
            itemPane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) field<u8>(self, 0x70) |= 2;
        }
    }
}

// Like setItem, but it knows the sword, the shield and the clothes, too.
void ItemIcon::setAnyItem(s32 item, s32 keepsVisibility)
{
    s32 picture;
    if (LayoutWidget::mLayout) {
        ItemIconKind iconKind = getItemIconKind((ItemId)item);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && (u32)iconKind < 32) {
            s32 level = sPlayerMgr2->getItemLevel(item);
            if (level != 0) {
                if (keepsVisibility == 0) setItemVisible(1);
                ItemIconInfo* entry = &sItemIconInfos[iconKind];
                s32 levels = (u8)entry->mLevelMask;
                if ((levels & lsl(1, level - 1)) == 0) {
                    picture = 0xFF;
                } else {
                    picture = (u8)(sead::BitFlagUtil::countRightOnBit(levels, level - 1) - 1);
                }
                if (picture == 0xFF) return;
                f32 firstPicture = entry->mFirstPicture;
                if (picture > sead::BitFlagUtil::countOnBit((u8)entry->mLevelMask)) return;
                s32 pictureFrame = toInt(firstPicture + (f32)(u32)picture);
                if (mItemFrame == pictureFrame) return;
                mItemAnim.setFrame((f32)pictureFrame);
                ((LayoutWidget&)*this).updateLayout();
                mItemFrame = pictureFrame;
                return;
            }
        }
        setItemVisible(0);
    }
}

void ItemIcon::setItem(s32 item, s32 keepsVisibility)
{
    s32 picture;
    if (LayoutWidget::mLayout) {
        ItemIconKind iconKind = getUsableItemIconKind((ItemId)item);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && (u32)iconKind < 32) {
            s32 level = sPlayerMgr2->getItemLevel(item);
            if (level != 0) {
                if (keepsVisibility == 0) setItemVisible(1);
                ItemIconInfo* entry = &sItemIconInfos[iconKind];
                s32 levels = (u8)entry->mLevelMask;
                if ((levels & lsl(1, level - 1)) == 0) {
                    picture = 0xFF;
                } else {
                    picture = (u8)(sead::BitFlagUtil::countRightOnBit(levels, level - 1) - 1);
                }
                if (picture == 0xFF) return;
                f32 firstPicture = entry->mFirstPicture;
                if (picture > sead::BitFlagUtil::countOnBit((u8)entry->mLevelMask)) return;
                s32 pictureFrame = toInt(firstPicture + (f32)(u32)picture);
                if (mItemFrame == pictureFrame) return;
                mItemAnim.setFrame((f32)pictureFrame);
                ((LayoutWidget&)*this).updateLayout();
                mItemFrame = pictureFrame;
                return;
            }
        }
        setItemVisible(0);
    }
}

ItemIconKind getItemIconKind(ItemId item)
{
    if ((u32)(item - 0x12) > 4) {
        switch (item) {
        case cItem_Sword:
            return cItemIconKind_Sword;
        case cItem_Shield:
            return cItemIconKind_Shield;
        case cItem_Bomb:
            return cItemIconKind_Bomb;
        case cItem_Boomerang:
            return cItemIconKind_Boomerang;
        case cItem_Bow:
            return cItemIconKind_Bow;
        case cItem_BowLight:
            return cItemIconKind_BowLight;
        case cItem_Hammer:
            return cItemIconKind_Hammer;
        case cItem_SandRod:
            return cItemIconKind_SandRod;
        case cItem_FireRod:
            return cItemIconKind_FireRod;
        case cItem_IceRod:
            return cItemIconKind_IceRod;
        case cItem_TornadeRod:
            return cItemIconKind_TornadoRod;
        case cItem_HookShot:
            return cItemIconKind_HookShot;
        case cItem_Kandelaar:
            return cItemIconKind_Kandelaar;
        case cItem_InsectNet:
            return cItemIconKind_Net;
        case cItem_HintGlasses:
            return cItemIconKind_HintGlasses;
        case cItem_EscapeFruit:
            return cItemIconKind_EscapeFruit;
        case cItem_StopFruit:
            return cItemIconKind_StopFruit;
        case cItem_Clothes:
            return cItemIconKind_Clothes;
        case cItem_Bell: case cItem_Bottle0: case cItem_Bottle1: case cItem_Bottle2: case cItem_Bottle3: case cItem_Bottle4: case cItem_RingRental: case cItem_PendantWisdom: case cItem_PendantPower: case cItem_PendantCourage: case cItem_ZeldaAmulet: case cItem_Mizukaki: case cItem_StoneBeauty: case cItem_PowerGlove: default:
            break;
        }
    } else {
        switch (sPlayerMgr->getBottleContent(item - 0x12)) {
        case 0:
            return cItemIconKind_Bottle;
        case 1:
            return cItemIconKind_PotionRed;
        case 2:
            return cItemIconKind_PotionBlue;
        case 3:
            return cItemIconKind_PotionPurple;
        case 4:
            return cItemIconKind_PotionYellow;
        case 5:
            return cItemIconKind_Fairy;
        case 6:
            return cItemIconKind_Bee;
        case 7:
            return cItemIconKind_GoldenBee;
        case 8:
            return cItemIconKind_Heart;
        case 9:
            return cItemIconKind_Apple;
        case 10:
            return cItemIconKind_GreenApple;
        case 11:
            return cItemIconKind_Message;
        case 12:
            return cItemIconKind_Milk;
        case 13:
            return cItemIconKind_MatureMilk;
        default:
            break;
        }
    }
    return cItemIconKind_None;
}

void ScrollSelector::setRange(s32 lastIndex, s32 targetIndex)
{
    mLastIndex = lastIndex;
    if (lastIndex < targetIndex) {
        mTargetIndex = -1;
    } else {
        mTargetIndex = targetIndex;
    }
    mPrevIndex = 0;
    mIndex = 0;
}

void ScrollSelector::scrollNext(s32 goesToTarget)
{
    mDirection = 1;
    mPrevAnim.stop();
    ((LayoutAnim*)this)->play(1.0f);
    s32 lastIndex = mLastIndex;
    if (lastIndex >= 0) {
        s32 index = mIndex;
        mPrevIndex = index;
        s32 newIndex = goesToTarget != 0 ? mTargetIndex : index + 1;
        mIndex = newIndex;
        if (lastIndex < newIndex) mIndex = 0;
    }
    mFlags |= 2;
    SelectPowerUpDelegate* nextStartDelegate = mNextStartDelegate;
    if (!nextStartDelegate) return;
    nextStartDelegate->invoke();
}

void ScrollSelector::scrollPrev(s32 goesToTarget)
{
    mDirection = 2;
    ((LayoutAnim*)this)->stop();
    mPrevAnim.play(1.0f);
    s32 lastIndex = mLastIndex;
    if (lastIndex >= 0) {
        s32 index = mIndex;
        mPrevIndex = index;
        s32 newIndex = goesToTarget != 0 ? mTargetIndex : index - 1;
        mIndex = newIndex;
        if (newIndex < 0) mIndex = lastIndex;
    }
    mFlags &= ~2;
    SelectPowerUpDelegate* prevStartDelegate = mPrevStartDelegate;
    if (!prevStartDelegate) return;
    prevStartDelegate->invoke();
}

bool ScrollSelector::scrollToTarget()
{
    SelectPowerUpDelegate* startDelegate;
    s32 targetIndex = mTargetIndex;
    if (targetIndex >= 0) {
        s32 index = mIndex;
        if (targetIndex != index) {
            f32 lastIndex = (f32)mLastIndex;
            s32 isAhead = targetIndex <= index ? 0 : 1;
            s32 isNear = lastIndex * 0.5f > (f32)((index - targetIndex ^ index - targetIndex >> 0x1F) - (index - targetIndex >> 0x1F)) ? 1 : 0;
            if (isAhead != isNear) {
                mDirection = 2;
                ((LayoutAnim*)this)->stop();
                mPrevAnim.play(1.0f);
                if (mLastIndex >= 0) {
                    mPrevIndex = mIndex;
                    s32 targetIndex2 = mTargetIndex;
                    mIndex = targetIndex2;
                    if (targetIndex2 < 0) mIndex = mLastIndex;
                }
                mFlags &= ~2;
                startDelegate = mPrevStartDelegate;
                if (!startDelegate) return true;
            } else {
                mDirection = 1;
                mPrevAnim.stop();
                ((LayoutAnim*)this)->play(1.0f);
                if (mLastIndex >= 0) {
                    mPrevIndex = mIndex;
                    s32 targetIndex3 = mTargetIndex;
                    mIndex = targetIndex3;
                    if (targetIndex3 > mLastIndex) mIndex = 0;
                }
                mFlags |= 2;
                startDelegate = mNextStartDelegate;
                if (!startDelegate) return true;
            }
            startDelegate->invoke();
            return true;
        }
    }
    return false;
}

void ScrollSelector::setStartDelegates(SelectPowerUpDelegate* next, SelectPowerUpDelegate* prev)
{
    mNextStartDelegate = next;
    mPrevStartDelegate = prev;
}

void ScrollSelector::setEndDelegates(SelectPowerUpDelegate* next, SelectPowerUpDelegate* prev)
{
    mNextEndDelegate = next;
    mPrevEndDelegate = prev;
}

void ScrollSelector::update()
{
    SelectPowerUpDelegate* nextEndDelegate;
    if ((mFlags & 1) != 0) {
        u8 direction = mDirection;
        if (direction == 1) {
            if (!((LayoutAnim*)this)->isDone()) return;
            nextEndDelegate = mNextEndDelegate;
            mDirection = 0;
            if (!nextEndDelegate) goto L20;
        } else {
            if (direction != 2 || !mPrevAnim.isDone()) return;
            nextEndDelegate = mPrevEndDelegate;
            mDirection = 0;
            if (!nextEndDelegate) goto L20;
        }
        nextEndDelegate->invoke();
    L20:;
        mRestAnim->showFirstFrame();
    }
}

void ScrollSelector::showRest()
{
    mRestAnim->showFirstFrame();
}

void ScrollSelector::init(AnimLayout* layout, s16 nextAnim, s32 isNextReversed, s16 prevAnim, s32 isPrevReversed)
{
    mNextAnim.mLayout = layout;
    mNextAnim.mIndex = nextAnim;
    mNextAnim.mMode = isNextReversed != 0 ? 2 : 0;
    mPrevAnim.mLayout = layout;
    mPrevAnim.mIndex = prevAnim;
    mPrevAnim.mMode = isPrevReversed != 0 ? 2 : 0;
}

void ScrollSelector::stop()
{
    mDirection = 0;
    mRestAnim->showFirstFrame();
}

ScrollSelector::ScrollSelector()
{
    mNextAnim.mMode = 0;
    mNextAnim.mIndex = -1;
    mNextAnim.mFrame = 0.0f;
    mNextAnim.mLayout = NULL;
    mPrevAnim.mMode = 0;
    mPrevAnim.mIndex = -1;
    mPrevAnim.mFrame = 0.0f;
    mPrevAnim.mLayout = NULL;
    mNextStartDelegate = NULL;
    mPrevStartDelegate = NULL;
    mNextEndDelegate = NULL;
    mPrevEndDelegate = NULL;
    mIndex = 0;
    mRestAnim = &mNextAnim;
    mLastIndex = -1;
    mPrevIndex = 0;
    mTargetIndex = -1;
    mDirection = 0;
    mFlags = 1;
}

const char* getItemNameLabel(s32 index)
{
    return (u32)index < 0x1A ? sItemNameLabels[index] : NULL;
}

s32 getItemNameIndex(s32 item)
{
    switch (item) {
    case 1:
        return 9;
    case 2:
        return 3;
    case 3:
        return 6;
    case 4:
        return 8;
    case 6:
        return 7;
    case 7:
        return 1;
    case 8:
        return 4;
    case 9:
        return 0;
    case 10:
        return 2;
    case 11:
        return 5;
    case 16:
        return 16;
    case 17:
        return 0x11;
    case 18: case 19: case 20: case 21: case 22:
        switch (sPlayerMgr->getBottleContent(item - 0x12)) {
        case 0:
            return 0xA;
        case 1:
            return 0xB;
        case 2:
            return 0xC;
        case 3:
            return 0xD;
        case 4:
            return 0xE;
        case 5:
            return 0x13;
        case 6:
            return 0x14;
        case 7:
            return 0x15;
        case 8:
            return 0xF;
        case 12:
            return 0x16;
        case 9: case 10: case 11: default:
            break;
        }
        break;
    case 29:
        return 0x12;
    case 0: case 5: case 12: case 13: case 14: case 15: case 23: case 24: case 25: case 26: case 27: case 28: default:
        break;
    }
    return 0x1A;
}

void SelectPowerUp::updateWait()
{
    mSelector->update();
    mStateMachine.execute();
}

void SelectPowerUp::startWait()
{
    LayoutWidget::startWait();
    mStateMachine.change(cState_Wait);
}

void SelectPowerUp::startIn()
{
    InOutWidget::startIn();
    s32 entryIndex = 0;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 itemIndex = entryIndex;
    mEntryNum = entryIndex;
    do {
        s32 itemLevel = sPlayerMgr2->getItemLevel(sPowerUpItems[itemIndex]);
        if (itemLevel == 2) {
            const char* itemNameLabel = getItemNameLabel(getItemNameIndex(sPowerUpItems[itemIndex]));
            if (itemNameLabel) {
                mEntries[entryIndex].mLabel = itemNameLabel;
                SelectPowerUpEntry* selectPowerUpEntry = &mEntries[entryIndex];
                entryIndex++;
                selectPowerUpEntry->mItem = (ItemId)sPowerUpItems[itemIndex];
                mEntryNum++;
            }
        }
        itemIndex++;
    } while (itemIndex < 9);
    s32 entryNum = mEntryNum;
    mSelector->setRange(entryNum, entryNum);
    mSelector->showRest();
    mSelector->stop();
    ScrollSelector* selector = mSelector;
    showEntry(mNameTextR, selector->mLastIndex >= 0 ? selector->mIndex : -1, 1);
    ScrollSelector* selector2 = mSelector;
    showEntry(mNameTextL, selector2->mLastIndex >= 0 ? selector2->mPrevIndex : -1, 0);
    mSelectedItem = cItem_Num;
}

void SelectPowerUp::startOut()
{
    InOutWidget::startOut();
    giveUpInput();
}

void SelectPowerUp::onScrollEnd()
{
    s32 prevIndex;
    ScrollSelector* selector = mSelector;
    showEntry(mNameTextR, selector->mLastIndex >= 0 ? selector->mIndex : -1, 1);
    ScrollSelector* selector2 = mSelector;
    s32 lastIndex = selector2->mLastIndex;
    if (lastIndex >= 0) prevIndex = selector2->mPrevIndex;
    nw::lyt::Pane* nameTextL = mNameTextL;
    if (lastIndex < 0) prevIndex = -1;
    showEntry(nameTextL, prevIndex, 0);
}

void SelectPowerUp::showEntry(nw::lyt::Pane* pane, s32 index, s32 showsIcon)
{
    SelectPowerUp* self = this;
    MessageInfo message;
    SelectPowerUp* selectPowerUp = self;
    SelectPowerUp* selectPowerUp2 = (SelectPowerUp*)index;
    s32 v = 0;
    if ((s32)selectPowerUp2 >= v) self = (SelectPowerUp*)selectPowerUp->mEntryNum;
    if ((s32)selectPowerUp2 >= v) {
        selectPowerUp2 = self;
        v = index;
    }
    if ((s32)selectPowerUp2 > v) {
        SelectPowerUpEntry* selectPowerUpEntry = &selectPowerUp->mEntries[safeIndex(index, 9)];
        const char* label = selectPowerUpEntry->mLabel;
        ItemId item = selectPowerUpEntry->mItem;
        if (pane) {
            message.mText = NULL;
            message.mIndex = -1;
            message.mFile = NULL;
            message.mSize = 0;
            sMessageMgr->getMessage(&message, sSelectPowerUpMessageFileName, label);
            if (message.mText) {
                selectPowerUp->mMessageWriter->start(&message);
                MessageWriter* messageWriter = selectPowerUp->mMessageWriter;
                messageWriter->mDrawnLineNum = 0;
                messageWriter->mDrawnPauseNum = 0;
                MessageWriter* messageWriter2 = selectPowerUp->mMessageWriter;
                vcall<void>(pane, 0x60, (s32)messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
            }
        }
        if (showsIcon != 0) selectPowerUp->mItemIcon->setAnyItem(item, 0);
    } else {
        if (pane) {
            const char16* cancelText = selectPowerUp->mCancelText;
            if (!cancelText) {
                vcall<void>(pane, 0x5C, 0x46DAC0, 0);
            } else {
                vcall<void>(pane, 0x5C, (s32)cancelText, 0);
            }
        }
        if (showsIcon != 0) selectPowerUp->mItemIcon->setItemVisible(0);
    }
}

void SelectPowerUp::updateNameArea()
{
    sead::Matrix34f areaMatrix;
    f32 x;
    nw::lyt::Pane* areaPane = mAreaPane;
    if (!areaPane || !mItemNamePane || !mClippedOutPane) {
        f32 oldRight = mNameArea.mMax.x;
        f32 oldLeft = mNameArea.mMin.x;
        f32 halfRange = (oldRight - oldLeft) * 0.0f;
        f32 middle = (oldLeft + oldRight) * 0.5f;
        mNameArea.mMin.x = middle - halfRange;
        mNameArea.mMax.x = middle + halfRange;
        return;
    }
    nn::math::MTX34Copy(&areaMatrix, &areaPane->mGlobalMtx);
    nw::lyt::Pane* areaPane2 = mAreaPane;
    f32 areaX = areaMatrix.m[0][3];
    f32 areaY = areaMatrix.m[1][3];
    f32 halfWidth = areaPane2->mSize.x * areaMatrix.m[0][0] * 0.5f;
    f32 x6 = areaPane2->mSize.y * areaMatrix.m[1][1] * 0.5f;
    f32 left = areaX - halfWidth + 200.0f;
    f32 right = areaX + (halfWidth + 200.0f);
    f32 bottom = areaY - x6 + 120.0f;
    f32 top = areaY + (x6 + 120.0f);
    if (!(right > left)) {
        mNameArea.mMin.x = right;
        mNameArea.mMax.x = left;
    } else {
        mNameArea.mMin.x = left;
        mNameArea.mMax.x = right;
    }
    if (bottom < top) {
        mNameArea.mMin.y = bottom;
        mNameArea.mMax.y = top;
    } else {
        mNameArea.mMin.y = top;
        mNameArea.mMax.y = bottom;
    }
}

void SelectPowerUp::onScrollNext()
{
    s32 prevIndex;
    ScrollSelector* selector = mSelector;
    showEntry(mNameTextR, selector->mLastIndex >= 0 ? selector->mIndex : -1, 1);
    ScrollSelector* selector2 = mSelector;
    s32 lastIndex = selector2->mLastIndex;
    if (lastIndex >= 0) prevIndex = selector2->mPrevIndex;
    nw::lyt::Pane* nameTextL = mNameTextL;
    if (lastIndex < 0) prevIndex = -1;
    showEntry(nameTextL, prevIndex, 0);
}

void SelectPowerUp::onScrollPrev()
{
    s32 index;
    ScrollSelector* selector = mSelector;
    showEntry(mNameTextR, selector->mLastIndex >= 0 ? selector->mPrevIndex : -1, 0);
    ScrollSelector* selector2 = mSelector;
    s32 lastIndex = selector2->mLastIndex;
    if (lastIndex >= 0) index = selector2->mIndex;
    nw::lyt::Pane* nameTextL = mNameTextL;
    if (lastIndex < 0) index = -1;
    showEntry(nameTextL, index, 1);
}

void SelectPowerUp::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    f32 x;
    if (mLayout) {
        s32 flags = mFlags;
        if ((flags & 4) == 0 && (flags & 16) == 0) {
            updateNameArea();
            if (mNameArea.mMin.x > mNameArea.mMax.x || mNameArea.mMin.y > mNameArea.mMax.y) {
                LayoutWidget::draw(drawer, drawInfo);
                sead::ListNode* next = mWidgets.mStartEnd.mNext;
                s32 widgetsOffset = mWidgetsOffset;
                for (;;) {
                    s32 widget = (s32)((u8*)next + -widgetsOffset);
                    if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
                    if ((field<s32>(widget, 0x18) & 2) != 0) vcall<void>(widget, 0x10, (s32)drawer, (s32)drawInfo);
                    next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
                }
            } else {
                nw::lyt::Pane* itemNamePane = mItemNamePane;
                if (itemNamePane) {
                    u8 flags2 = itemNamePane->mFlags;
                    if ((flags2 & 1) != 0) itemNamePane->mFlags = flags2 & 0xFE;
                }
                AnimLayout* layout = mLayout;
                if (field<s32>(layout, 0x10) == 0) {
                    GameLayout* layout2 = layout->mLayout;
                    if (layout2) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout2, drawInfo));
                }
                sead::Viewport fullViewport(sCurrentFrameBuffer);
                mNameArea.applyScissor();
                nw::lyt::Pane* itemNamePane2 = mItemNamePane;
                AnimLayout* layout3 = mLayout;
                if (itemNamePane2) {
                    u8 flags3 = itemNamePane2->mFlags;
                    if ((flags3 & 1) == 0) {
                        itemNamePane2->mFlags = flags3 & 0xFE | 1;
                        layout3->mFlags |= 2;
                    }
                }
                nw::lyt::Pane* clippedOutPane = mClippedOutPane;
                if (clippedOutPane) {
                    u8 flags4 = clippedOutPane->mFlags;
                    if ((flags4 & 1) != 0) clippedOutPane->mFlags = flags4 & 0xFE;
                }
                AnimLayout* layout4 = mLayout;
                if (field<s32>(layout4, 0x10) == 0) {
                    GameLayout* layout5 = layout4->mLayout;
                    if (layout5) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout5, drawInfo));
                }
                fullViewport.applyScissor();
                AnimLayout* layout6 = mLayout;
                nw::lyt::Pane* clippedOutPane2 = mClippedOutPane;
                if (clippedOutPane2) {
                    u8 flags5 = clippedOutPane2->mFlags;
                    if ((flags5 & 1) == 0) {
                        clippedOutPane2->mFlags = flags5 & 0xFE | 1;
                        layout6->mFlags |= 2;
                    }
                }
            }
        }
    }
}

void SelectPowerUp::executeAnim()
{
    if (mSelector->mDirection != 0) return;
    mStateMachine.change(cState_Wait);
}

void SelectPowerUp::executeWait()
{
    if ((mDecideArea->mFlags & 4) == 0) {
        if ((mTouchArea->mFlags & 4) == 0) {
            bool v = mArrowL->isTriggered();
            if (!v) {
                bool v3 = mArrowR->isTriggered();
                if (!v3) return;
                mSelector->scrollNext(0);
            } else {
                mSelector->scrollPrev(0);
            }
        } else {
            bool v9 = mSelector->scrollToTarget();
            if (!v9) goto L4F;
        }
        playSE(sead::SafeString("SE_S_POWERUP_CHANGE_ITEM"), NULL);
    } else {
        ScrollSelector* selector = mSelector;
        if (selector->mLastIndex >= 0) {
            s32 index = selector->mIndex;
            if (index >= 0 && mEntryNum > index) {
                mSelectedItem = mEntries[safeIndex(index, 9)].mItem;
                playSE(sead::SafeString("SE_S_POWERUP_DECIDE"), NULL);
                goto L30;
            }
        }
        mSelectedItem = cItem_Num;
        playSE(sead::SafeString("SE_S_POWERUP_CANCEL"), NULL);
    L30:;
        requestOut();
    }
L4F:;
    mStateMachine.change(cState_Anim);
}

SelectPowerUp::SelectPowerUp()
    : LayoutWindow(1)
{
    MessageInfo cancelMessage;
    mStateMachine.mOwner = NULL;
    mCancelText = NULL;
    mArrowL = NULL;
    mArrowR = NULL;
    mItemIcon = NULL;
    mSelector = new ScrollSelector();
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mNameTextR = NULL;
    mNameTextL = NULL;
    mDecideArea = NULL;
    mNextDelegate.mOwner = NULL;
    copy<2>((void*)mNextDelegate.mFunction, (void*)data_006A6168);
    mPrevDelegate.mOwner = NULL;
    s32 v3 = (s32&)data_006A6168;
    s32 v4 = data_006A616C;
    mPrevDelegate.mFunction[0] = v3;
    mPrevDelegate.mFunction[1] = v4;
    mScrollEndDelegate.mOwner = NULL;
    s32 v5 = (s32&)data_006A6168;
    s32 v6 = data_006A616C;
    mScrollEndDelegate.mFunction[0] = v5;
    mScrollEndDelegate.mFunction[1] = v6;
    mSelectedItem = cItem_Num;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SelectPowerUp::enterWait, &SelectPowerUp::executeWait, NULL);
    mStateMachine.registerState(cState_Anim, "cState_Anim", NULL, &SelectPowerUp::executeAnim, NULL);
    init(sSelectPowerUpLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sSelectPowerUpTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    void* itemIcon_ = operator new(0x50);
    void* p4 = itemIcon_;
    if (p4) {
        new (p4) ItemIcon(layout, "L_Icon_00");
        itemIcon_ = p4;
    }
    mItemIcon = (ItemIcon*)itemIcon_;
    void* arrowL = operator new(0x6C);
    void* p6 = arrowL;
    if (p6) {
        new (p6) ArrowButton(layout, "L_ArrowL_00");
        arrowL = p6;
    }
    mArrowL = (ArrowButton*)arrowL;
    ((ArrowButton*)arrowL)->setButtons(0x440000, 0);
    addWidget(mArrowL);
    void* arrowR = operator new(0x6C);
    void* p8 = arrowR;
    if (p8) {
        new (p8) ArrowButton(layout, "L_ArrowR_00");
        arrowR = p8;
    }
    mArrowR = (ArrowButton*)arrowR;
    ((ArrowButton*)arrowR)->setButtons(0x880000, 1);
    addWidget(mArrowR);
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    field<s32>(touchArea_, 0x10) = 2;
    mTouchArea->mPriority = 2;
    addTouchArea(mTouchArea);
    TouchArea* decideArea = new TouchArea();
    mDecideArea = decideArea;
    field<s32>(decideArea, 0x10) = 1;
    mDecideArea->mPriority = 3;
    addTouchArea(mDecideArea);
    mItemNamePane = layout->findPane(sSelectPowerUpItemNamePaneName);
    mAreaPane = layout->findPane(sSelectPowerUpAreaPaneName);
    mClippedOutPane = layout->findPane(sSelectPowerUpClippedOutPaneName);
    nw::lyt::Pane* nameTextR = layout->findPane("T_ItemNameR_00");
    if (nameTextR) {
        s32 typeInfoR = nameTextR->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfoR == (u32)(s32)&sTextBoxTypeInfo) goto L18B;
            typeInfoR = field<s32>(typeInfoR, 0x0);
        } while (typeInfoR != 0);
    }
    nameTextR = NULL;
L18B:;
    mNameTextR = nameTextR;
    nw::lyt::Pane* nameTextL = layout->findPane("T_ItemNameL_00");
    if (nameTextL) {
        s32 typeInfoL = nameTextL->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfoL == (u32)(s32)&sTextBoxTypeInfo) goto L19F;
            typeInfoL = field<s32>(typeInfoL, 0x0);
        } while (typeInfoL != 0);
    }
    nameTextL = NULL;
L19F:;
    mNameTextL = nameTextL;
    cancelMessage.mIndex = -1;
    cancelMessage.mText = NULL;
    cancelMessage.mFile = NULL;
    cancelMessage.mSize = 0;
    sMessageMgr->getMessage(&cancelMessage, sSelectPowerUpLayoutName, sSelectPowerUpCancelLabel);
    mCancelText = cancelMessage.mText;
    s32 v36 = data_006A6150;
    s32 v37 = data_006A6154;
    mNextDelegate.mOwner = this;
    mNextDelegate.mFunction[0] = v36;
    mNextDelegate.mFunction[1] = v37;
    s32 v38 = data_006A6158;
    s32 v39 = data_006A615C;
    mPrevDelegate.mOwner = this;
    mPrevDelegate.mFunction[0] = v38;
    mPrevDelegate.mFunction[1] = v39;
    s32 v40 = data_006A6160;
    s32 v41 = data_006A6164;
    mScrollEndDelegate.mOwner = this;
    mScrollEndDelegate.mFunction[0] = v40;
    mScrollEndDelegate.mFunction[1] = v41;
    mSelector->init(layout, 2, 0, 3, 0);
    ScrollSelector* selector = mSelector;
    selector->mRestAnim = &selector->mPrevAnim;
    mSelector->setStartDelegates(&mNextDelegate, &mPrevDelegate);
    mSelector->setEndDelegates(&mScrollEndDelegate, &mScrollEndDelegate);
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)next + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        field<u8>(widget, 0xE) = 1;
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    addToDrawList(2);
}

void SelectPowerUp::enterWait()
{
    takeInput();
}
