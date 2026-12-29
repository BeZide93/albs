#include "Menu/ItemIconLevels.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerAnimResource.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Projection.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Hud/LifeGauge.hpp"
#include "Hud/NumberWidget.hpp"
#include "Hud/ShadowLinkLifeGauge.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Layout/WindowCursor.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/Crc32.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Crc.hpp"
#include "Math/SinCos.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemIconInfo.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSetting.hpp"
#include "Menu/SRCSettingBottom.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/ShadowLinkItemButton.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Menu/ShadowLinkSettingModel.hpp"
#include "Message/MessageWriter.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Net/ShadowLinkRewardRank.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/AppFramework.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays3.hpp"
#include "Types.hpp"

void func_00231994();
void func_0031BFA0();
void func_003B68CC();
extern s32 sItemIconSortOrder[33];
extern u8 sShadowLinkShieldModelIndices[3];
extern u8 sShadowLinkSwordModelIndices[4];
extern s32 data_006A6C78;
extern s32 data_006A6C7C;
extern s32 data_006A6C80;
extern s32 data_006A6C84;
extern s16 sShadowLinkPoseAnimIndices[4];
extern u8 data_006E1144[];
extern u8 data_006F0D5C[];

void SoundHandle::setFxSendB(s32 frames, f32 send)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setFxSendB(frames, send);
}

void SoundHandle::setFxSendA(s32 frames, f32 send)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setFxSendA(frames, send);
}

void SoundHandle::set(SndObj* sndObj)
{
    SndObj* sndObj2 = mSndObj;
    if (sndObj2) {
        sndObj2->detachHandle(this);
        sndObj2 = NULL;
        mSndObj = sndObj2;
        mStartInfo.mEnableFlags = (s32)sndObj2;
    }
    if (sndObj) {
        mSndObj = sndObj;
        sndObj->attachHandle(this);
        sndObj2 = (SndObj*)mStartInfo.mEnableFlags;
        if (((s32)sndObj2 & 2) != 0) mSndObj->setPlayerId(mStartInfo.mPlayerId);
    }
}

void ShadowLinkPacket::setItems(ShadowLinkItem itemX, ShadowLinkItem itemY)
{
    s32 shadowLinkItemLevel = getShadowLinkItemLevel(itemX);
    mBits = 0x1800 & shadowLinkItemLevel << 0xB | mBits & ~0x1800;
    s32 shadowLinkItemLevel3 = getShadowLinkItemLevel(itemY);
    mBits = ((0x6000 & shadowLinkItemLevel3 << 0xD | mBits & ~0x6000) & ~0xF8000 | 0xF8000 & itemX << 0xF) & ~0x1F00000 | 0x1F00000 & itemY << 0x14;
    mCrc = calcCrc32(this, 0x38, -1);
}

void ShadowLinkItemButton::selectItem(ItemIconKind iconKind)
{
    ItemIcon* itemIcon = mItemIcon;
    if (!itemIcon) return;
    s8 itemNum = mItemNum;
    if (itemNum > 0) {
        if ((u32)iconKind < 32) {
            s32 levels = mItemLevels.mLevels[iconKind];
            if (levels != 0) {
                itemIcon->setIcon(iconKind, levels, 0);
                s8 itemNum2 = mItemNum;
                s32 i = 0;
                if (itemNum2 <= 0) return;
                for (;;) {
                    u8* items = &mItems[safeIndex(i, 32)];
                    if (*items == iconKind) mItemIndex = i;
                    i++;
                    if (itemNum2 <= i) return;
                }
            }
        }
        mItemIndex = itemNum - 1;
        itemIcon->setIcon(cItemIconKind_None, 0, 0);
    }
}

void ItemIcon::setIcon(ItemIconKind iconKind, s32 level, s32 keepsVisibility)
{
    s32 hasLevel;
    s32 picture;
    s32 levelBits = (s32)LayoutWidget::mLayout;
    if (levelBits != 0) {
        levelBits = 1;
        s32 levelBit = lsl(levelBits, level - 1);
        if ((u32)iconKind < 32 && (u32)(level - 1) <= 4) {
            levelBits = ((u8*)&data_00714404)[iconKind * 8];
            if ((levelBits & levelBit) != 0) {
                hasLevel = 1;
                goto L16;
            }
        }
        hasLevel = 0;
    L16:;
        if (keepsVisibility == 0 || (u32)iconKind >= 32) setItemVisible(hasLevel);
        if (hasLevel != 0) {
            if ((u32)iconKind < 32 && level != 0) {
                levelBits = (u8)((s32*)&data_00714404)[iconKind * 2];
                if ((levelBits & levelBit) != 0) {
                    levelBits = sead::BitFlagUtil::countRightOnBit(levelBits, level - 1) - 1;
                    picture = (u8)levelBits;
                    goto L2E;
                }
            }
            picture = 0xFF;
        L2E:;
            if ((u32)iconKind < 32 && picture != 0xFF) {
                ItemIconInfo* entry = &sItemIconInfos[iconKind];
                f32 firstPicture = entry->mFirstPicture;
                levelBits = sead::BitFlagUtil::countOnBit((u8)entry->mLevelMask);
                if (picture <= levelBits) {
                    levelBits = mItemFrame;
                    s32 frame = toInt(firstPicture + (f32)(u32)picture);
                    if (levelBits != frame) {
                        mItemAnim.setFrame((f32)frame);
                        ((LayoutWidget&)*this).updateLayout();
                        mItemFrame = frame;
                    }
                }
            }
        }
    }
}

ItemIconKind getShadowLinkItemIconKind(ShadowLinkItem item)
{
    switch (item) {
    case cShadowLinkItem_Bomb:
        return cItemIconKind_Bomb;
    case cShadowLinkItem_Boomerang:
        return cItemIconKind_Boomerang;
    case cShadowLinkItem_Bow:
        return cItemIconKind_Bow;
    case cShadowLinkItem_Hammer:
        return cItemIconKind_Hammer;
    case cShadowLinkItem_SandRod:
        return cItemIconKind_SandRod;
    case cShadowLinkItem_FireRod:
        return cItemIconKind_FireRod;
    case cShadowLinkItem_IceRod:
        return cItemIconKind_IceRod;
    case cShadowLinkItem_TornadeRod:
        return cItemIconKind_TornadoRod;
    case cShadowLinkItem_HookShot:
        return cItemIconKind_HookShot;
    case cShadowLinkItem_Kandelaar:
        return cItemIconKind_Kandelaar;
    case cShadowLinkItem_InsectNet:
        return cItemIconKind_Net;
    case cShadowLinkItem_HintGlasses:
        return cItemIconKind_HintGlasses;
    case cShadowLinkItem_EmptyBottle:
        return cItemIconKind_Bottle;
    case cShadowLinkItem_PotionRed:
        return cItemIconKind_PotionRed;
    case cShadowLinkItem_PotionBlue:
        return cItemIconKind_PotionBlue;
    case cShadowLinkItem_PotionPurple:
        return cItemIconKind_PotionPurple;
    case cShadowLinkItem_PotionYellow:
        return cItemIconKind_PotionYellow;
    case cShadowLinkItem_Fairy:
        return cItemIconKind_Fairy;
    case cShadowLinkItem_Bee:
        return cItemIconKind_Bee;
    case cShadowLinkItem_GoldenBee:
        return cItemIconKind_GoldenBee;
    case cShadowLinkItem_EscapeFruit:
        return cItemIconKind_EscapeFruit;
    case cShadowLinkItem_StopFruit:
        return cItemIconKind_StopFruit;
    case cShadowLinkItem_Heart:
        return cItemIconKind_Heart;
    case cShadowLinkItem_AppleRed:
        return cItemIconKind_Apple;
    case cShadowLinkItem_AppleGreen:
        return cItemIconKind_GreenApple;
    case cShadowLinkItem_Message:
        return cItemIconKind_Message;
    case cShadowLinkItem_Milk:
        return cItemIconKind_Milk;
    case cShadowLinkItem_MilkMatured:
        return cItemIconKind_MatureMilk;
    case cShadowLinkItem_None: default:
        return cItemIconKind_None;
    }
}

ShadowLinkItem getIconKindShadowLinkItem(ItemIconKind iconKind)
{
    switch (iconKind - 3) {
    case 0:
        return cShadowLinkItem_Bomb;
    case 1:
        return cShadowLinkItem_Boomerang;
    case 2:
        return cShadowLinkItem_Hammer;
    case 3:
        return cShadowLinkItem_HookShot;
    case 4:
        return cShadowLinkItem_Bow;
    case 6:
        return cShadowLinkItem_FireRod;
    case 7:
        return cShadowLinkItem_IceRod;
    case 8:
        return cShadowLinkItem_SandRod;
    case 9:
        return cShadowLinkItem_TornadeRod;
    case 10:
        return cShadowLinkItem_Kandelaar;
    case 11:
        return cShadowLinkItem_InsectNet;
    case 12:
        return cShadowLinkItem_HintGlasses;
    case 13:
        return cShadowLinkItem_EscapeFruit;
    case 14:
        return cShadowLinkItem_StopFruit;
    case 15:
        return cShadowLinkItem_EmptyBottle;
    case 16:
        return cShadowLinkItem_PotionRed;
    case 17:
        return cShadowLinkItem_PotionBlue;
    case 18:
        return cShadowLinkItem_PotionYellow;
    case 19:
        return cShadowLinkItem_PotionPurple;
    case 20:
        return cShadowLinkItem_Fairy;
    case 21:
        return cShadowLinkItem_Bee;
    case 22:
        return cShadowLinkItem_GoldenBee;
    case 23:
        return cShadowLinkItem_Heart;
    case 24:
        return cShadowLinkItem_AppleRed;
    case 25:
        return cShadowLinkItem_AppleGreen;
    case 26:
        return cShadowLinkItem_Milk;
    case 27:
        return cShadowLinkItem_MilkMatured;
    case 28:
        return cShadowLinkItem_Message;
    case 5: default:
        return cShadowLinkItem_None;
    }
}

void ShadowLinkPanel::createShoulderButtons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window, s32 firstPriority)
{
    if ((mCreatedParts & 16) == 0 && num > 0 && layout) {
        void* buttons = operator new[](num * 0x148, NULL, 4);
        if (buttons) __aeabi_vec_ctor_nocookie_nodtor(buttons, (void*)&func_003B68CC, 0x148, num);
        if (buttons) {
            mShoulderButtons = (ShadowLinkItemButton*)buttons;
            mShoulderButtonNum = num;
        }
        s32 shoulderButtonNum = mShoulderButtonNum;
        ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
        for (s32 i = 0; i != shoulderButtonNum; i++) {
            const char* name = ((u32)num > (u32)i ? &names[i] : names)->cstr();
            if (name) {
                shoulderButtons[i].create(layout, ((u32)num <= (u32)i ? names : &names[i])->cstr(), true, (s8)(firstPriority + i));
                window->addWidget(&shoulderButtons[i]);
            }
        }
        mCreatedParts |= 16;
    }
}

void ShadowLinkPanel::createHearts(AnimLayout* layout, LayoutAnim* oneLineAnim, LayoutAnim* twoLinesAnim, sead::FixedSafeString<32>* paneNames, s32 isGauge, LayoutWindow* window)
{
    s32 arguments[4];
    LayoutAnim* anims[2];
    field<s32>(arguments, 0x8) = (s32)this;
    field<s32>(arguments, 0xC) = (s32)layout;
    anims[0] = oneLineAnim;
    anims[1] = twoLinesAnim;
    if ((mCreatedParts & 1) == 0 && layout) {
        s32 i = 0;
        do {
            s32 anim = (s32)anims[safeIndex(i, 2)];
            LayoutAnim** animSlot = &mHeartLineAnims[safeIndex(i, 2)];
            i++;
            *animSlot = (LayoutAnim*)anim;
        } while (i < 2);
        if (isGauge == 0 || !window) {
            s32 j = 0;
            do {
                nw::lyt::Pane* pane = layout->findPane(paneNames[safeIndex(j, 0x14)].cstr());
                nw::lyt::Pane** paneSlot = &mHeartPanes[safeIndex(j, 0x14)];
                j++;
                *paneSlot = pane;
            } while (j < 0x14);
        } else {
            ShadowLinkLifeGauge* gauge = new ShadowLinkLifeGauge(layout, paneNames);
            mLifeGauge = (LifeGauge*)gauge;
            window->addWidget((Widget*)gauge);
        }
        mCreatedParts |= 1;
    }
}

void ShadowLinkPanel::updateButtons()
{
    s32 i = 0;
    s32 itemButton = i;
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    if (itemButtonNum != 0) {
        do {
            itemButtons[itemButton].updateTouch();
            itemButton++;
        } while (itemButton != itemButtonNum);
    }
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if (shoulderButtonNum != 0) {
        do {
            shoulderButtons[i].updateTouch();
            i++;
        } while (i != shoulderButtonNum);
    }
}

void ShadowLinkPanel::createItemIcons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window)
{
    ItemIcon* itemIcons;
    if ((mCreatedParts & 4) == 0 && num > 0 && layout) {
        void* icons = operator new[](num * 0x50 + 8, NULL, 4);
        if (icons) {
            field<s32>(icons, 0x0) = 0x50;
            field<s32>(icons, 0x4) = num;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)icons + 0x8, (void*)&func_0031BFA0, 0x50, num);
            icons = (u8*)icons + 0x8;
        }
        if (icons) {
            mItemIcons = (ItemIcon*)icons;
            mItemIconNum = num;
        }
        s32 i = 0;
        do {
            const char* name = ((u32)num > (u32)i ? &names[i] : names)->cstr();
            if (name) {
                const char* iconName = ((u32)num <= (u32)i ? names : &names[i])->cstr();
                ((u32)mItemIconNum > (u32)i ? &mItemIcons[i] : mItemIcons)->create(layout, iconName);
                LayoutWidget* itemIconNum = (LayoutWidget*)mItemIconNum;
                if ((u32)(s32)itemIconNum > (u32)i) {
                    itemIconNum = (LayoutWidget*)(void*)mItemIcons;
                    itemIcons = (ItemIcon*)((u8*)itemIconNum + i * 80);
                } else {
                    itemIcons = mItemIcons;
                }
                ItemIcon* itemIcon = itemIcons;
                if (itemIcon) itemIconNum = &((LayoutWidget&)*itemIcons);
                if (!itemIcon) itemIconNum = NULL;
                window->addWidget(itemIconNum);
            }
            i++;
        } while (i < num);
        mCreatedParts |= 4;
    }
}

void ShadowLinkPanel::setUserNameTextBox(AnimLayout* layout, const sead::SafeString& name)
{
    if (!layout) return;
    nw::lyt::Pane* pane = layout->findPane(name.cstr());
    if (pane) {
        s32 typeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L21;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    pane = NULL;
L21:;
    mUserNameText = (GameTextBox*)pane;
}

void ShadowLinkPanel::showPlayerName(const sead::WSafeString& name)
{
    MessageInfo message;
    if (mPlayerNameText) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        sMessageMgr->getMessage(&message, mMessageFile, mPlayerNameText->mTextId);
        if (message.mText) {
            MessageWriter* messageWriter = mMessageWriter;
            messageWriter->mString.mText = name.cstr();
            s32 length = name.calcLength();
            messageWriter->mString.mSize = length << 1;
            mMessageWriter->start(&message);
            MessageWriter* messageWriter2 = mMessageWriter;
            GameTextBox* playerNameText = mPlayerNameText;
            messageWriter2->mDrawnLineNum = 0;
            messageWriter2->mDrawnPauseNum = 0;
            MessageWriter* messageWriter3 = mMessageWriter;
            playerNameText->setString(messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
        }
    }
}

void ShadowLinkPanel::setButtonItem(s32 button, ItemIconKind iconKind)
{
    if (button >= 0) {
        s32 buttonOffset = button * 0x29;
        s32 buttonNum = mItemButtonNum;
        if (buttonNum > button) {
            ShadowLinkItemButton* itemButtons = mItemButtons;
            if ((u32)buttonNum > (u32)button) itemButtons = (ShadowLinkItemButton*)((u8*)itemButtons + buttonOffset * 8);
            itemButtons->selectItem(iconKind);
            ShadowLinkItemButton* itemButtons2 = mItemButtons;
            if ((u32)mItemButtonNum > (u32)button) itemButtons2 = (ShadowLinkItemButton*)((u8*)itemButtons2 + buttonOffset * 8);
            s32 itemButtonNum = mItemButtonNum;
            ShadowLinkItemButton* itemButtons3 = mItemButtons;
            s8 itemIndex = itemButtons2->mItemIndex;
            for (s32 i = 0; i != itemButtonNum; i++) {
                if (i != button) itemButtons3[i].mOtherItemIndex = itemIndex;
            }
        }
    }
}

void ShadowLinkPanel::createItemButtons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window, s32 firstPriority)
{
    ItemIconLevels levels;
    if ((mCreatedParts & 8) == 0 && num > 0 && layout) {
        getItemIconLevels(&levels);
        void* buttons = operator new[](num * 0x148, NULL, 4);
        if (buttons) __aeabi_vec_ctor_nocookie_nodtor(buttons, (void*)&func_003B68CC, 0x148, num);
        if (buttons) {
            mItemButtons = (ShadowLinkItemButton*)buttons;
            mItemButtonNum = num;
        }
        s32 itemButtonNum = mItemButtonNum;
        ShadowLinkItemButton* itemButtons = mItemButtons;
        for (s32 i = 0; i != itemButtonNum; i++) {
            const char* name = ((u32)num > (u32)i ? &names[i] : names)->cstr();
            if (name) {
                itemButtons[i].create(layout, ((u32)num <= (u32)i ? names : &names[i])->cstr(), false, (s8)(firstPriority + i));
                itemButtons[i].setItems(&levels);
                window->addWidget(&itemButtons[i]);
            }
        }
        mCreatedParts |= 8;
    }
}

void ShadowLinkPanel::startRewardCount(s32 reward)
{
    s32 reward2 = mReward;
    s32 i = 0;
    s32 rollMode = i;
    f32 change = (f32)((reward2 - reward ^ reward2 - reward >> 0x1F) - (reward2 - reward >> 0x1F)) * 0.1f;
    do {
        if (change > 0.2f) {
            if (change > 0.5f) {
                mDigitModes[safeIndex(i, 3)] = 2;
            } else {
                mDigitModes[safeIndex(i, 3)] = 1;
            }
        } else {
            mDigitModes[safeIndex(i, 3)] = rollMode;
        }
        s32 quotient = (s32)(((s64)0x66666667 * reward2) >> 32);
        change *= 0.1f;
        s32 nextReward = (quotient >> 2) - (quotient >> 0x1F);
        f32* digits = &mDigits[safeIndex(i, 3)];
        i++;
        s32 digit = reward2 + -nextReward * 0xA;
        reward2 = nextReward;
        *digits = (f32)digit;
    } while (i < 3);
    s32 reward3 = mReward;
    mReward = reward;
    mCountFrames = 0xA;
    mShownReward = (f32)reward3;
    mRewardCounter->setMaxColor(false);
}

void ShadowLinkPanel::setCancelButton(s32 index)
{
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    s32 nextButton = 0;
    if (shoulderButtonNum != 0) {
        do {
            s32 buttonOffset = nextButton * 0x29;
            s32 buttonIndex = nextButton;
            s32 button = (s32)((u8*)shoulderButtons + buttonOffset * 8);
            s32 touchArea = field<s32>(shoulderButtons, buttonOffset * 8 + 0x14);
            nextButton++;
            if (buttonIndex == index) {
                field<s32>(touchArea, 0x10) = 2;
            } else {
                field<s32>(touchArea, 0x10) = 0;
            }
            s32 flags = field<s32>(button, 0x18);
            field<s32>(button, 0x18) = buttonIndex == index ? flags | 64 : flags & ~64;
        } while (nextButton != shoulderButtonNum);
    }
}

void ShadowLinkPanel::setRankAnims(LayoutAnim* anim0, LayoutAnim* anim1, LayoutAnim* anim2, LayoutAnim* anim3)
{
    mRankAnims[0] = anim0;
    mRankAnims[1] = anim1;
    mRankAnims[2] = anim2;
    mRankAnims[3] = anim3;
}

void ShadowLinkPanel::showPowerUps(s32 hasBadgeBee, s32 hasBoots, s32 hasGanbariPowerUp)
{
    sead::PtrArrayImpl isShownList;
    s32 isShownBuffer[5];
    s32 showsBadgeBee;
    s32 showsBoots;
    s32 showsGanbari;
    field<s32>(isShownBuffer, 0x10) = (s32)this;
    showsBadgeBee = hasBadgeBee;
    showsBoots = hasBoots;
    showsGanbari = hasGanbariPowerUp;
    isShownList.mPtrNum = 0;
    isShownList.mPtrNumMax = 0;
    isShownList.mPtrs = NULL;
    isShownList.setBuffer(3, isShownBuffer);
    if (isShownList.mPtrNum < isShownList.mPtrNumMax) {
        isShownList.mPtrs[isShownList.mPtrNum] = &showsBadgeBee;
        isShownList.mPtrNum++;
    }
    if (isShownList.mPtrNum < isShownList.mPtrNumMax) {
        isShownList.mPtrs[isShownList.mPtrNum] = &showsBoots;
        isShownList.mPtrNum++;
    }
    if (isShownList.mPtrNum < isShownList.mPtrNumMax) {
        isShownList.mPtrs[isShownList.mPtrNum] = &showsGanbari;
        isShownList.mPtrNum++;
    }
    nw::lyt::Pane** place = mPowerUpPlaces.ptrs();
    void** isShown = isShownList.mPtrs;
    nw::lyt::Pane** placeEnd = &place[mPowerUpPlaces.mPtrNum];
    nw::lyt::Pane** pane = mPowerUpPanes.ptrs();
    nw::lyt::Pane** paneEnd = &pane[mPowerUpPanes.mPtrNum];
    while (pane != paneEnd) {
        nw::lyt::Pane* shownPane = *pane;
        shownPane->mFlags = field<u8>(*isShown, 0x0) | shownPane->mFlags & 0xFE;
        if (field<u8>(*isShown, 0x0) == 1 && place != placeEnd) {
            nw::lyt::Pane* placePane = *place;
            place = &place[1];
            nw::lyt::Pane* movedPane = *pane;
            f32 y = placePane->mTranslate.y;
            f32 z = placePane->mTranslate.z;
            movedPane->mTranslate.x = placePane->mTranslate.x;
            movedPane->mTranslate.y = y;
            movedPane->mTranslate.z = z;
            movedPane->mFlags = movedPane->mFlags & 0xEF | 16;
        }
        pane = &pane[1];
        isShown = &isShown[1];
    }
}

void ShadowLinkPanel::setPowerUpPanes(AnimLayout* layout, sead::PtrArrayImpl* paneNames, sead::PtrArrayImpl* placeNames)
{
    if (!layout) return;
    mPowerUpPanes.mPtrNum = 0;
    void** paneName = paneNames->mPtrs;
    void** paneNameEnd = &paneName[paneNames->mPtrNum];
    while (paneName != paneNameEnd) {
        nw::lyt::Pane* pane = layout->findPane(((sead::SafeString*)*paneName)->cstr());
        if (pane) {
            s32 ptrNum = mPowerUpPanes.mPtrNum;
            if (mPowerUpPanes.mPtrNumMax > ptrNum) {
                mPowerUpPanes.ptrs()[ptrNum] = pane;
                mPowerUpPanes.mPtrNum++;
            }
        }
        paneName = &paneName[1];
    }
    mPowerUpPlaces.mPtrNum = 0;
    void** placeName = placeNames->mPtrs;
    void** placeNameEnd = &placeName[placeNames->mPtrNum];
    while (placeName != placeNameEnd) {
        nw::lyt::Pane* place = layout->findPane(((sead::SafeString*)*placeName)->cstr());
        if (place) {
            s32 ptrNum2 = mPowerUpPlaces.mPtrNum;
            if (mPowerUpPlaces.mPtrNumMax > ptrNum2) {
                mPowerUpPlaces.ptrs()[ptrNum2] = place;
                mPowerUpPlaces.mPtrNum++;
            }
        }
        placeName = &placeName[1];
    }
    showPowerUps(0, 0, 0);
}

void ShadowLinkPanel::refreshButtonItems()
{
    ItemIconLevels levels;
    getItemIconLevels(&levels);
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    for (s32 i = 0; i != itemButtonNum; i++) {
        itemButtons[i].setItems(&levels);
    }
}

void ShadowLinkPanel::selectShoulderButton(s32 button, s32 isSelected)
{
    s32 buttonNum = mShoulderButtonNum;
    if (buttonNum <= button) return;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if ((u32)buttonNum > (u32)button) shoulderButtons = &shoulderButtons[button];
    shoulderButtons->setSelected(isSelected);
}

void ShadowLinkPanel::setButtonItemVisible(s32 button, s32 isVisible)
{
    if (button >= 0) {
        s32 buttonNum = mItemButtonNum;
        if (buttonNum > button) {
            ShadowLinkItemButton* itemButtons = mItemButtons;
            if ((u32)buttonNum > (u32)button) itemButtons = &itemButtons[button];
            itemButtons->setVisible(isVisible);
        }
    }
}

void ShadowLinkPanel::selectItemButton(s32 button, s32 isSelected)
{
    s32 buttonNum = mItemButtonNum;
    if (buttonNum <= button) return;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    if ((u32)buttonNum > (u32)button) itemButtons = &itemButtons[button];
    itemButtons->setSelected(isSelected);
}

bool ShadowLinkPanel::getDecidedItem(u8* outItem)
{
    if (outItem) {
        s32 itemButtonNum = mItemButtonNum;
        ShadowLinkItemButton* itemButtons = mItemButtons;
        s32 i = 0;
        if (itemButtonNum != 0) {
            while (itemButtons[i].mButtonState != 2) {
                i++;
                if (i == itemButtonNum) return false;
            }
            ShadowLinkItemButton* shadowLinkItemButton = &itemButtons[i];
            s8 itemIndex = shadowLinkItemButton->mItemIndex;
            *outItem = itemIndex == -1 ? 32 : shadowLinkItemButton->mItems[safeIndex(itemIndex, 32)];
            return true;
        }
    }
    return false;
}

void ShadowLinkPanel::setItemButtonsEnabled(u8 isEnabled)
{
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    s32 i = 0;
    if (itemButtonNum != 0) {
        do {
            s32 buttonOffset = i * 0x29;
            i++;
            field<u8>(itemButtons, buttonOffset * 8 + 0x145) = isEnabled;
        } while (i != itemButtonNum);
    }
}

void ShadowLinkPanel::updateOtherItems()
{
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    for (s32 button = 0; button != itemButtonNum; button++) {
        ShadowLinkItemButton* itemButtons2 = mItemButtons;
        s8 itemIndex = itemButtons[button].mItemIndex;
        for (s32 otherButton = 0; otherButton != itemButtonNum; otherButton++) {
            if (otherButton != button) itemButtons2[otherButton].mOtherItemIndex = itemIndex;
        }
    }
}

void ShadowLinkPanel::updateRewardCount()
{
    s32 finHandle[24];
    s32 countHandle[24];
    f32* setDigit;
    f32 newDigit;
    f32 newShownReward;
    SoundHandle* usedHandle;
    s32 reward = mReward;
    f32 shownReward = mShownReward;
    if ((f32)reward != shownReward) {
        s32 countFrames = mCountFrames;
        s32 isUp = !((f32)reward > shownReward) ? 0 : 1;
        f32 difference = (f32)reward - shownReward;
        if (!(difference > 0.0f)) difference = -difference;
        f32 step = difference / (f32)countFrames;
        if (0.2f > step) step = 0.2f;
        f32 stepSize = step;
        if (!(shownReward < (f32)reward)) {
            if (!(shownReward > (f32)reward)) goto L3B;
            newShownReward = shownReward - stepSize;
            if (!(newShownReward <= (f32)reward) && !(newShownReward > shownReward)) goto L3A;
        } else {
            newShownReward = shownReward + stepSize;
            if (!((f32)reward <= newShownReward) && !(shownReward > newShownReward)) goto L3A;
        }
        mShownReward = (f32)reward;
        goto L3B;
    L3A:;
        mShownReward = newShownReward;
    L3B:;
        mCountFrames = countFrames - 1;
        if (countFrames - 1 > 0) {
            f32 shownReward2 = mShownReward;
            f32 rest = (f32)reward - shownReward2;
            if (!(-0.1f <= rest) || !(rest <= 0.1f)) {
                f32 x6 = shownReward2;
                s32 target = toInt(x6);
                f32 wholeReward = (f32)target;
                if (!((f32)reward > shownReward2)) {
                    if (wholeReward != x6 && !(0.0f <= x6)) target--;
                } else if (wholeReward != x6 && 0.0f <= x6) {
                    target++;
                }
                s32 i = 0;
                do {
                    s32 shownWhole = toInt(shownReward2);
                    s32 v4 = (s32)(((s64)0x66666667 * shownWhole) >> 32);
                    s32 v5 = -((v4 >> 2) - (v4 >> 0x1F));
                    s32 v6 = (s32)(((s64)0x66666667 * target) >> 32);
                    s32 nextTarget = (v6 >> 2) - (v6 >> 0x1F);
                    s32 targetDigit = target + -nextTarget * 0xA;
                    u8* p = &mDigitModes[safeIndex(i, 3)];
                    if (*p == 0) {
                        if (targetDigit == 0) {
                            f32* p2 = &mDigits[safeIndex(i, 3)];
                            if (*p2 > 8.0f) mDigits[safeIndex(i, 3)] = -1.0f;
                        } else if (targetDigit == 9) {
                            f32* p3 = &mDigits[safeIndex(i, 3)];
                            if (*p3 < 2.0f) mDigits[safeIndex(i, 3)] = 10.0f;
                        }
                        f32* rollingDigit = &mDigits[safeIndex(i, 3)];
                        f32 digit = *rollingDigit;
                        if (!(digit < (f32)targetDigit)) {
                            if (!(digit > (f32)targetDigit)) goto LEF;
                            newDigit = digit - 0.2f;
                            if (!(newDigit <= (f32)targetDigit) && !(newDigit > digit)) goto LEE;
                        } else {
                            newDigit = digit + 0.2f;
                            if (!((f32)targetDigit <= newDigit) && !(digit > newDigit)) goto LEE;
                        }
                        *rollingDigit = (f32)targetDigit;
                        goto LEF;
                    LEE:;
                        *rollingDigit = newDigit;
                    LEF:;
                        f32 digitRest = mDigits[safeIndex(i, 3)] - (f32)targetDigit;
                        if (digitRest < -0.1f || digitRest > 0.1f) goto L10D;
                        setDigit = &mDigits[0];
                        if ((u32)i >= 3) goto L100;
                    } else {
                        u8* modes = &mDigitModes[safeIndex(i, 3)];
                        if (*modes == 1) {
                            mDigits[safeIndex(i, 3)] = (f32)(shownWhole + v5 * 0xA) + (shownReward2 - (f32)shownWhole);
                            goto L10D;
                        }
                        setDigit = &mDigits[0];
                        if ((u32)i >= 3) goto L100;
                    }
                    setDigit = &setDigit[i];
                L100:;
                    *setDigit = (f32)targetDigit;
                L10D:;
                    s32 digitIndex = i;
                    f32 digitNow = mDigits[safeIndex(i, 3)];
                    f32* p7 = &mDigits[0];
                    s32 wholeDigit = toInt(digitNow);
                    if ((f32)wholeDigit != digitNow && !(0.0f <= digitNow)) wholeDigit--;
                    s32 v11 = wholeDigit;
                    if ((u32)i < 3) p7 = &p7[i];
                    mRewardCounter->setDigit(digitIndex, wholeDigit, *p7 - (f32)v11);
                    shownReward2 *= 0.1f;
                    i++;
                    target = nextTarget;
                } while (i < 3);
                sead::FixedSafeString<32> soundName;
                soundName.copy(isUp != 0 ? "SE_S_RUPEE_UP" : "SE_S_RUPEE_DOWN");
                if (mDigitModes[0] != 0) {
                    const char* stringTop = soundName.mStringTop;
                    s32 nameLength = soundName.calcLength();
                    s32 nameEnd = nameLength;
                    if (nameEnd < 0) nameEnd = 0;
                    s32 suffixLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->calcLength();
                    s32 spaceLeft = soundName.mBufferSize - nameEnd;
                    if (spaceLeft <= suffixLength) suffixLength = spaceLeft - 1;
                    if (suffixLength > 0) {
                        memcpy((void*)&stringTop[nameEnd], (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_QUICK"))->cstr(), suffixLength);
                        s32 newLength = nameEnd + suffixLength;
                        if (newLength > nameLength) ((char*)stringTop)[newLength] = 0;
                    }
                }
                new (((SoundHandle*)countHandle)) SoundHandle();
                sSoundMgr->holdSE(soundName, ((SoundHandle*)countHandle));
                ((SoundHandle*)countHandle)->setPan(0, 0.3f);
                usedHandle = ((SoundHandle*)countHandle);
                goto L19E;
            }
        }
        mShownReward = (f32)reward;
        mRewardCounter->setNumber(reward);
        new (((SoundHandle*)finHandle)) SoundHandle();
        sSoundMgr->playSE(sead::SafeString(isUp != 0 ? "SE_S_RUPEE_UP_FIN" : "SE_S_RUPEE_DOWN_FIN"), ((SoundHandle*)finHandle));
        ((SoundHandle*)finHandle)->setPan(0, 0.3f);
        usedHandle = ((SoundHandle*)finHandle);
    L19E:;
        usedHandle->SoundHandle::~SoundHandle();
    }
}

// The pane as a text box, or NULL if it is none.
static GameTextBox* toTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

void ShadowLinkPanel::setTextBoxes(AnimLayout* layout, const sead::SafeString& playerName, const sead::SafeString& medalNum)
{
    if (layout == NULL) return;
    mPlayerNameText = toTextBox(layout->findPane(playerName.cstr()));
    if (medalNum.mStringTop[0] != '\0') mMedalNumText = toTextBox(layout->findPane(medalNum.cstr()));
}

void ShadowLinkPanel::showReward(s32 reward, s32 counts)
{
    if (mReward == reward) return;
    s32 rank = getShadowLinkRewardRank(reward);
    if (rank != mRewardRank) {
        s32 newRank = getShadowLinkRewardRank(reward);
        LayoutAnim** rankAnim = &mRankAnims[safeIndex(newRank, 4)];
        mRewardRank = newRank;
        if (*rankAnim) mRankAnims[safeIndex(newRank, 4)]->play(1.0f);
    }
    if (counts != 0) {
        startRewardCount(reward);
        return;
    }
    mReward = reward;
    mShownReward = (f32)reward;
    mRewardCounter->setNumber(reward);
}

void ShadowLinkPanel::createRewardCounter(AnimLayout* layout, const sead::SafeString& name, LayoutWindow* window)
{
    if ((mCreatedParts & 2) == 0) {
        mRewardCounter->initialize(layout, name);
        window->addWidget(mRewardCounter);
        mCreatedParts |= 2;
    }
}

void getItemIconLevels(ItemIconLevels* outLevels)
{
    if (outLevels == NULL) return;
    for (s32 i = 0; i < 45; i++) outLevels->mLevels[i] = 0;
    if (sPlayerMgr == NULL) return;
    for (s32 i = 0; i < 45; i++) {
        ItemIconKind kind = getItemIconKind((ItemId)i);
        if (kind != cItemIconKind_None) outLevels->mLevels[safeIndex(kind, 45)] = sPlayerMgr->getItemLevel(i);
    }
}

void ShadowLinkItemButton::setItems(ItemIconLevels* levels)
{
    ItemIconLevels* itemIconLevels = levels;
    if (!mItemIcon || !mLayout) return;
    memcpy(&mItemLevels, levels, 0xB4);
    mItemNum = 0;
    for (s32 itemId = 0; (u32)itemId < 0x2D; itemId++) {
        ItemIconKind itemIconKind = getItemIconKind((ItemId)itemId);
        if (itemIconKind != cItemIconKind_None) {
            s32 order = sItemIconSortOrder[itemIconKind];
            if (order != -1) {
                s32 level = itemIconLevels->mLevels[safeIndex(itemIconKind, 0x2D)];
                if (level != 6 && level != 0) {
                    s8 itemNum = mItemNum;
                    s32 i = 0;
                    for (;;) {
                        if (i >= itemNum) {
                            mItems[safeIndex(itemNum, 32)] = itemIconKind;
                            mItemNum = (u8)mItemNum + 1;
                            goto L43;
                        }
                        u8* p = &mItems[safeIndex(i, 32)];
                        if (sItemIconSortOrder[*p] > order) break;
                        i++;
                    }
                    memmove(&mItems[safeIndex(i + 1, 32)], &mItems[safeIndex(i, 32)], itemNum - i);
                    mItems[safeIndex(i, 32)] = itemIconKind;
                    mItemNum = (u8)mItemNum + 1;
                }
            }
        }
    L43:;
    }
    s8 itemNum2 = mItemNum;
    mItems[safeIndex(itemNum2, 32)] = 32;
    mItemNum = (u8)mItemNum + 1;
    u8 items = mItems[0];
    if (items == 32) {
        mItemIcon->setIcon(cItemIconKind_None, 0, 0);
        return;
    }
    if (items < 0x2D) itemIconLevels = (ItemIconLevels*)&itemIconLevels->mLevels[items];
    mItemIcon->setIcon((ItemIconKind)items, itemIconLevels->mLevels[0], 0);
}

void ShadowLinkSettingModel::setScale(f32 scale)
{
    ActorModel* model = mPlayerModel;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    mFlags &= ~2;
}

ShadowLinkSettingModel::ShadowLinkSettingModel(s32 isTop)
{
    s32 modelArg2[23];
    s32 modelArg[15];
    s32 setVisibleFunc;
    s32 setVisibleAdjust;
    void* blinkAnimator;
    Animator* animator;
    unk0 = (s32)data_006F0D5C;
    if (isTop != 0) {
        setVisibleFunc = data_006A6C78;
        setVisibleAdjust = data_006A6C7C;
    } else {
        setVisibleFunc = data_006A6C80;
        setVisibleAdjust = data_006A6C84;
    }
    mSetScreenVisibleAdjust = setVisibleAdjust;
    mPlayerModel = NULL;
    mSetScreenVisibleFunc = setVisibleFunc;
    mShieldModels.mPtrNum = 0;
    mShieldModels.mPtrNumMax = 0;
    mShieldModels.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mShieldModels)->setBuffer(3, (void*)mShieldModelBuffer);
    mShieldModel = NULL;
    mSwordModels.mPtrNum = 0;
    mSwordModels.mPtrNumMax = 0;
    mSwordModels.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mSwordModels)->setBuffer(4, (void*)mSwordModelBuffer);
    mSwordModel = NULL;
    mPoseAnimators.mPtrNum = 0;
    mPoseAnimators.mPtrNumMax = 0;
    mPoseAnimators.mPtrs = NULL;
    mPoseAnimators.setBuffer(2, (void*)mPoseAnimatorBuffer);
    mClothesAnimator = new Animator(1, "animator", 1);
    mBootsAnimator = new Animator(1, "animator", 1);
    mBraceletAnimator = new Animator(1, "animator", 1);
    mSheathAnimator = new Animator(1, "animator", 1);
    if (isTop == 0) {
        blinkAnimator = NULL;
    } else {
        blinkAnimator = new Animator(1, "animator", 1);
    }
    mBlinkAnimator = (Animator*)blinkAnimator;
    mLeftHandJoint = -1;
    mRightHandJoint = -1;
    mAngle = 0;
    mPose = 0;
    mFlags = 0;
    if (isTop != 0) mFlags = 4;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    H3dModel* models = modelResources->mModels[0];
    new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)modelArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelKind = 0;
    ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelArg)->unk2C = 0;
    ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk1D = 1;
    ((ModelCreateArg*)modelArg)->mFlags = 1;
    ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk28 = 0;
    ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelArg));
    mPlayerModel = actorModel;
    actorModel->mFlags |= 1;
    mPlayerModel->setOnBottomScreen(0, -1);
    mPlayerModel->setVisible(false);
    LightSlot* slots = sLightMgr->mCommonTransition.mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    mPlayerModel->setLightSet((u16)(s32)slots, false, false);
    mLeftHandJoint = mPlayerModel->findJoint(sShadowLinkSettingModelLeftHandJointName);
    mRightHandJoint = mPlayerModel->findJoint(sShadowLinkSettingModelRightHandJointName);
    for (s32 i = 0; i < 3; i++) {
        u8 sShadowLinkShieldModelIndices2 = sShadowLinkShieldModelIndices[i];
        if (sShadowLinkShieldModelIndices2 == 32) {
            mShieldModels.pushBack(NULL);
        } else {
            H3dModel* models2 = modelResources->mModels[sShadowLinkShieldModelIndices2];
            new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mSource = NULL;
            ((ModelCreateArg*)modelArg)->mModelData = (ModelData*)models2;
            ((ModelCreateArg*)modelArg)->mFlags = 0;
            new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
            ((ModelCreateArg*)modelArg)->mModelKind = 0;
            ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
            ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
            ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
            ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
            ((ModelCreateArg*)modelArg)->unk2C = 0;
            ((ModelCreateArg*)modelArg)->unk28 = 0;
            ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
            ((ModelCreateArg*)modelArg)->unk1D = 1;
            ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)modelArg));
            actorModel2->mFlags |= 1;
            actorModel2->setOnBottomScreen(0, -1);
            actorModel2->setVisible(false);
            LightSlot* slots2 = sLightMgr->mCommonTransition.mSlots[0];
            if (slots2) slots2 = (LightSlot*)slots2->mIndex;
            actorModel2->setLightSet((u16)(s32)slots2, false, false);
            mShieldModels.pushBack(actorModel2);
        }
    }
    s32 sword = 0;
    s32 zero_ = sword;
    do {
        H3dModel* p6 = modelResources->mModels[sShadowLinkSwordModelIndices[sword]];
        new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)modelArg)->mModelData = (ModelData*)p6;
        ((ModelCreateArg*)modelArg)->mSource = (ActorModel*)zero_;
        ((ModelCreateArg*)modelArg)->mFlags = zero_;
        new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
        ((ModelCreateArg*)modelArg)->mModelKind = zero_;
        ((ModelCreateArg*)modelArg)->mCommandHeap = (sead::Heap*)zero_;
        ((ModelCreateArg*)modelArg)->mSkeletonState = (H3dSkeletonState*)zero_;
        ((ModelCreateArg*)modelArg)->mMaterialStates = (H3dMaterialStates*)zero_;
        ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
        ((ModelCreateArg*)modelArg)->mMaterialHeap = (sead::Heap*)zero_;
        ((ModelCreateArg*)modelArg)->unk2C = zero_;
        ((ModelCreateArg*)modelArg)->unk28 = zero_;
        ((ModelCreateArg*)modelArg)->unk1D = 1;
        ActorModel* actorModel3 = createActorModel(((ModelCreateArg*)modelArg));
        actorModel3->mFlags |= 1;
        actorModel3->setOnBottomScreen(0, -1);
        actorModel3->setVisible(false);
        LightSlot* slots3 = sLightMgr->mCommonTransition.mSlots[0];
        if (slots3) slots3 = (LightSlot*)slots3->mIndex;
        actorModel3->setLightSet((u16)(s32)slots3, false, false);
        mSwordModels.pushBack(actorModel3);
        sword++;
    } while (sword < 4);
    mSwordModel = mSwordModels.at(0);
    for (s32 k = 0; k < 2; k++) {
        void* poseAnimator = new Animator(2, "animator", 1);
        s16* animIndices = &sShadowLinkPoseAnimIndices[k * 2];
        for (s32 m = 0; m < 2; m++) {
            ((Animator*)poseAnimator)->setResource(m, modelResources->mAnims[animIndices[m]]);
        }
        ((Animator*)poseAnimator)->createBuffers(-1, -1, mPlayerModel);
        s32 ptrNum4 = mPoseAnimators.mPtrNum;
        if (ptrNum4 < mPoseAnimators.mPtrNumMax) {
            mPoseAnimators.mPtrs[ptrNum4] = poseAnimator;
            mPoseAnimators.mPtrNum++;
        }
    }
    AnimRequest request(0, 0xA, false);
    u8 pose = mPose;
    ((u32)mPoseAnimators.mPtrNum > pose ? (Animator*)mPoseAnimators.mPtrs[pose] : NULL)->play(&request);
    ModelResource* playerAnimResource = getPlayerAnimResource();
    mClothesAnimator->loadResource(0, "Link_Change", playerAnimResource);
    mClothesAnimator->createBuffers(-1, -1, mPlayerModel);
    AnimRequest request2(0, 0xA, false);
    mClothesAnimator->play(&request2);
    mClothesAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mClothesAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mClothesAnimator->update();
    ModelResource* playerAnimResource3 = getPlayerAnimResource();
    mBootsAnimator->loadResource(0, "Link_BootsChange", playerAnimResource3);
    mBootsAnimator->createBuffers(-1, -1, mPlayerModel);
    AnimRequest request3(0, 0xA, false);
    mBootsAnimator->play(&request3);
    mBootsAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks2 = mBootsAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mBootsAnimator->update();
    ModelResource* playerAnimResource5 = getPlayerAnimResource();
    mBraceletAnimator->loadResource(0, "Link_BraceletChange", playerAnimResource5);
    mBraceletAnimator->createBuffers(-1, -1, mPlayerModel);
    AnimRequest request4(0, 0xA, false);
    mBraceletAnimator->play(&request4);
    mBraceletAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks3 = mBraceletAnimator->mTracks;
    if (tracks3->mFrame != 1.0f) {
        tracks3->mFrame = 1.0f;
        tracks3->mIsFrameSet = true;
    }
    mBraceletAnimator->update();
    ModelResource* playerAnimResource7 = getPlayerAnimResource();
    mSheathAnimator->loadResource(0, "Link_SheathChange", playerAnimResource7);
    mSheathAnimator->createBuffers(-1, -1, mPlayerModel);
    AnimRequest request5(0, 0xA, false);
    mSheathAnimator->play(&request5);
    mSheathAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks4 = mSheathAnimator->mTracks;
    if (tracks4->mFrame != 0.0f) {
        tracks4->mFrame = 0.0f;
        tracks4->mIsFrameSet = true;
    }
    mSheathAnimator->update();
    if (mBlinkAnimator) {
        ModelResource* playerAnimResource9 = getPlayerAnimResource();
        mBlinkAnimator->loadResource(0, "Link_Blink", playerAnimResource9);
        mBlinkAnimator->createBuffers(-1, -1, mPlayerModel);
        new (modelArg2) AnimRequest(0, 0xA, false);
        mBlinkAnimator->play((AnimRequest*)modelArg2);
        mBlinkAnimator->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks5 = mBlinkAnimator->mTracks;
        if (tracks5->mFrame != 0.0f) {
            tracks5->mFrame = 0.0f;
            tracks5->mIsFrameSet = true;
        }
    }
}

void SRCSettingTop::updateWait()
{
    s32 step;
    s32 stepHigh;
    EventPlayer* eventPlayer = (EventPlayer*)sMenuMgr->mShadowLinkMenu->isSettingBottomShown();
    s32 v2 = 0;
    if ((u32)(s32)eventPlayer != (u32)v2) {
        mPanel->updateRewardCount();
        (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
        EventPlayer* events = mStateMachine.mEvents;
        s32 timer = (s32)mStateMachine.mTimer + 1;
        eventPlayer = events;
        v2 = 0;
        mStateMachine.mTimer = timer;
        if ((u32)(s32)eventPlayer != (u32)v2) events->update(true, (f32)(u32)timer);
    }
    u8 padIndex = mPadIndex;
    u32 buttons = sPadMgr->mPads[padIndex].mBase.mPadHold;
    if ((s32)(0x6000 & ~buttons) != 0) {
        if ((s32)(buttons & 0x2000) == 0) {
            if ((s32)(buttons & 0x4000) != 0) {
                s32 newAngle = mModelAngle + 0x2000000;
                mModelAngle = newAngle;
                ShadowLinkSettingModel* model2 = mModel;
                model2->mAngle = newAngle;
                model2->mFlags |= 3;
                return;
            }
        } else {
            s32 newAngle2 = mModelAngle + (s32)(s32)0xFE000000;
            mModelAngle = newAngle2;
            ShadowLinkSettingModel* model3 = mModel;
            model3->mAngle = newAngle2;
            model3->mFlags |= 3;
        }
        return;
    }
    s32 modelAngle = mModelAngle;
    if ((u32)modelAngle < (u32)(s32)(s32)0x80000000) {
        step = (s32)(s32)0xFC000000;
        stepHigh = -1;
    } else {
        step = 0x4000000;
        stepHigh = 0;
    }
    s32 nextAngle = modelAngle + step;
    if (-stepHigh - ((0 >= (u32)step) ^ 1) >= 0) {
        if (stepHigh >= 0) goto L53;
        if ((u32)modelAngle > (u32)nextAngle && nextAngle != 0) goto L52;
    } else if ((u32)nextAngle > (u32)modelAngle && modelAngle != 0) {
        goto L52;
    }
    mModelAngle = 0;
    goto L53;
L52:;
    mModelAngle = nextAngle;
L53:;
    ShadowLinkSettingModel* model = mModel;
    model->mAngle = mModelAngle;
    model->mFlags |= 3;
}

void SRCSettingTop::startWait()
{
    LayoutWidget::startWait();
    TaskRender* sTaskRender2 = sTaskRender;
    if (sTaskRender2) sTaskRender2->setWorldHidden(true, true);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) sStageMgr2->mUpdatesActors = false;
    bool isClearing = sSceneMgr->isClearing();
    mWasClearing = isClearing;
    if (!isClearing) sSceneMgr->setClearing(true);
    mStateMachine.change(cState_Idle);
    mModel->show();
    ShadowLinkSettingModel* model = mModel;
    model->mAngle = mModelAngle;
    model->mFlags |= 3;
    mModel->setScale(1.0f);
    mModel->playPose(0, 0);
}

void SRCSettingTop::startIn()
{
    s32 itemLevel;
    u8 cursorPosition;
    s32 i;
    s32 selectedColumn;
    s32 isSelected;
    s32 selectedShoulder;
    s32 j;
    s32 isShoulderSelected;
L0_0:;
    InOutWidget::startIn();
    sLayoutMgr->mViewIndex = 1;
    mLoopAnim.play(1.0f);
    mHasPouch = false;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) goto L18;
L13:;
    itemLevel = sPlayerMgr2->getItemLevel(0x27);
    if (itemLevel != 0) goto L16_1;
    goto L17;
L16_1:;
    itemLevel = 1;
L17:;
    mHasPouch = itemLevel;
L18:;
    showSetting(1);
    mCursorPosition = 4;
    if (!mPanel->areButtonsReady()) goto L44;
L22:;
    cursorPosition = mCursorPosition;
    i = 0;
    if ((s32)(cursorPosition >> 6) == 0) goto L25_1;
    goto L26_1;
L25_1:;
    selectedColumn = cursorPosition & 3;
    goto L28;
L26_1:;
    selectedColumn = 4;
L2B:;
    isSelected = 0;
L2C:;
    mPanel->selectItemButton(i, isSelected);
    i++;
    if (i < 2) goto L28;
    goto L32;
L28:;
    if (i == selectedColumn) goto L29_1;
    goto L2B;
L29_1:;
    isSelected = 1;
    goto L2C;
L32:;
    if ((s32)(cursorPosition >> 6) != 1) goto L33_1;
    goto L36;
L33_1:;
    selectedShoulder = 4;
    j = 0;
    goto L3D;
L36:;
    j = 0;
    selectedShoulder = (u32)(mCursorPosition << 0x1C) >> 0x1E;
L3A:;
    if (j == selectedShoulder) goto L3B_1;
    goto L3D;
L3B_1:;
    isShoulderSelected = 1;
    goto L3E;
L3D:;
    isShoulderSelected = 0;
L3E:;
    mPanel->selectShoulderButton(j, isShoulderSelected);
    j++;
    if (j < 2) goto L3A;
L44:;
    s32 cursorPosition2 = mCursorPosition;
    WindowCursor* cursor = mCursor;
    s32 row = (u32)cursorPosition2 >> 6;
    if (row != 0) goto L47_1;
    goto L48;
L47_1:;
    cursorPosition2 = (u32)cursorPosition2 >> 2;
L48:;
    cursor->mColumn = cursorPosition2 & 3;
    cursor->mRow = row;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
L51:;
    s32 widget = (s32)((u8*)next + -widgetsOffset);
    if (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) goto L4E;
    goto L57;
L4E:;
    field<u8>(widget, 0xE) = 1;
    next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    goto L51;
L57:;
    takeInput();
    mFlags &= ~128;
    StereoRenderCamera* cameras = sWorldRenderer->mCameras[2];
L6E:;
    StereoRenderCamera* stereoRenderCamera = sead::DynamicCast<StereoRenderCamera>(cameras);
L78:;
    sead::LookAtCamera camera(&sSRCSettingTCameraPosition, &sSRCSettingTCameraAt, &sSRCSettingTCameraUp);
    camera.doUpdateMatrix(&camera.mMatrix);
    copyMatrix(&stereoRenderCamera->mLookAtCamera.mMatrix, &camera.mMatrix);
    stereoRenderCamera->mLookAtCamera.mPosition = camera.mPosition;
    stereoRenderCamera->mLookAtCamera.mAt = camera.mAt;
    stereoRenderCamera->mLookAtCamera.mUp = camera.mUp;
    stereoRenderCamera->mFlags &= ~1;
    stereoRenderCamera->mStereoParam.mLevelDistance = 5.5f;
    stereoRenderCamera->mStereoParam.mFactor = 0.5f;
    sead::Projection* projection = stereoRenderCamera->getCenterProjection();
LB5:;
    sead::PerspectiveProjection* perspectiveProjection = sead::DynamicCast<sead::PerspectiveProjection>(projection);
LBF:;
    perspectiveProjection->setFovy(0.43633232f);
    mModelAngle = 0;
}

void SRCSettingTop::open(SRCSetting* setting)
{
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mSetting = setting;
        mNextState = 1;
        MenuMgr* sMenuMgr2 = sMenuMgr;
        if (sMenuMgr2) sMenuMgr2->mShadowLinkMenu->openSettingBottom();
    }
}

void SRCSettingTop::startOut()
{
    InOutWidget::startOut();
    TaskRender* sTaskRender2 = sTaskRender;
    if (sTaskRender2) sTaskRender2->setWorldHidden(false, true);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) sStageMgr2->mUpdatesActors = true;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        LayoutWidget* layoutWidget = (LayoutWidget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)layoutWidget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        layoutWidget->requestOut();
        next = (sead::ListNode*)field<s32>(layoutWidget, widgetsOffset + 0x4);
    }
    mFlags &= ~128;
    mModel->hide();
}

void SRCSettingTop::enterIdle()
{
    mFlags |= 128;
}

void SRCSettingTop::executeWaitFrame()
{
    mStateMachine.change(cState_ChangeWait);
}

void SRCSettingTop::executeChangeWait()
{
    bool isReady = mPanel->areButtonsReady();
    if (isReady) {
        s32 decidedButton = mPanel->getDecidedButton();
        if (decidedButton < 0) {
            if (mButtonAnim.mLayout && mButtonAnim.mIndex >= 0) {
                isReady = mButtonAnim.isPlaying();
                if (isReady) return;
                mButtonAnim.stop();
            }
            mStateMachine.change(cState_Idle);
            return;
        }
        if (decidedButton < 2) {
            isReady = mButtonAnim.isPlaying();
            if (!isReady) {
                mPanel->getDecidedItem(&mSelectedItem);
                mButtonAnim.stop();
                mStateMachine.change(cState_ItemSelect);
            }
        } else {
            if (decidedButton == 2) {
                mSetting->mResult = 1;
                sMenuMgr->mShadowLinkMenu->closeSettingBottom();
                mSetting = NULL;
                requestOut();
                return;
            }
            mStateMachine.change(cState_DecidePause);
        }
    }
}

void SRCSettingTop::executeItemSelect()
{
    s32 decidedItem[2];
    if (!mPanel->isAnyButtonChanged()) {
        field<u8>(decidedItem, 0x0) = 32;
        if (mPanel->getDecidedItem((u8*)decidedItem)) {
            u8 newItem = field<u8>(decidedItem, 0x0);
            if (mSelectedItem != newItem) {
                mSelectedItem = newItem;
                mStateMachine.change(cState_ItemRefresh);
            }
        }
    } else {
        mButtonAnim.mLayout = mLayout;
        mButtonAnim.mIndex = 6;
        mButtonAnim.mMode = 0;
        mButtonAnim.play(1.0f);
        ShadowLinkItem itemY = getIconKindShadowLinkItem(mPanel->getButtonItem(0));
        ShadowLinkItem itemX = getIconKindShadowLinkItem(mPanel->getButtonItem(1));
        mSetting->mPacket.setItems(itemX, itemY);
        s32 changesRank = mPanel->changesRewardRank(mSetting->mPacket.getReward());
        s32 reward6 = mSetting->mPacket.getReward();
        mPanel->showReward(reward6, 1);
        mPanel->updateOtherItems();
        if (changesRank == 0) {
            mStateMachine.change(cState_ChangeWait);
            return;
        }
        mChangeAnim.play(1.0f);
        mStateMachine.change(cState_BoardChange);
    }
}

void SRCSettingTop::executeBoardChange()
{
    if (!mButtonAnim.isPlaying() && !mChangeAnim.isPlaying()) {
        mButtonAnim.stop();
        mStateMachine.change(cState_Idle);
    }
}

void SRCSettingTop::executeDecidePause()
{
    if (mModel->isPoseEnd()) {
        mSetting->mResult = 2;
        sMenuMgr->mShadowLinkMenu->closeSettingBottom();
        mSetting = NULL;
        requestOut();
    }
    if (mModel->isPoseFramePassed(12.0f)) {
        SoundHandle soundHandle;
        s32 swingSoundId = sSoundMgr->getSoundId("SE_PL_Sword_SWING");
        s32 swordLevel = sPlayerMgr->getSwordLevel();
        sSoundMgr->playSE(swordLevel + swingSoundId, &soundHandle);
        if (soundHandle.isAttached()) {
            soundHandle.setPan(0, -0.2f);
            soundHandle.setFxSendA(0, 0.3f);
            soundHandle.setFxSendB(0, 0.3f);
        }
    }
}

void SRCSettingTop::executeItemRefresh()
{
    if (!mChangeAnim.isPlaying()) {
        ShadowLinkPanel* panel = mPanel;
        if ((f32)panel->mReward == panel->mShownReward) {
            panel->setItemButtonsEnabled(1);
            mStateMachine.change(cState_ItemSelect);
        }
    }
}

void SRCSettingTop::resetTouchAreas()
{

}

void SRCSettingTop::enterChangeWait()
{
    mFlags &= ~128;
    mPanel->updateButtons();
    if ((u32)mPanel->getDecidedButton() >= 2) return;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 7;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
}

void SRCSettingTop::enterItemRefresh()
{
    ShadowLinkItem itemY = getIconKindShadowLinkItem(mPanel->getButtonItem(0));
    ShadowLinkItem itemX = getIconKindShadowLinkItem(mPanel->getButtonItem(1));
    mSetting->mPacket.setItems(itemX, itemY);
    if (!mPanel->changesRewardRank(mSetting->mPacket.getReward())) {
        mChangeAnim.finish();
    } else {
        mChangeAnim.play(1.0f);
    }
    s32 reward6 = mSetting->mPacket.getReward();
    mPanel->showReward(reward6, 1);
    mPanel->setItemButtonsEnabled(0);
}

void SRCSettingTop::leave()
{
    giveUpInput();
    removeFromDrawList();
    mModel->hide();
}

void SRCSettingTop::showSetting(s32 showsAll)
{
    s32 playerName[3];
    ItemIconKind itemXIcon;
    SRCSetting* setting = mSetting;
    if (!setting) return;
    if (!mHasPouch) setting->mPacket.setItems(cShadowLinkItem_None, (ShadowLinkItem)(setting->mPacket.mBits << 7 >> 0x1B));
    mPanel->refreshButtonItems();
    mPanel->setButtonItemVisible(1, mHasPouch);
    ShadowLinkPacket* packet = &mSetting->mPacket;
    if (showsAll != 0) {
        ((sead::WSafeString*)playerName)->mStringTop = &packet->mPlayerName[0];
        field<s32>(((sead::WSafeString*)playerName), 0x0) = (s32)data_006F599C;
        mPanel->showPlayerName((*(sead::WSafeString*)playerName));
        mPanel->showMedalNum(packet->mBits >> 0x1A);
        mPanel->showUserName(&packet->mUserName[0]);
        mPanel->showHearts(packet->mBits & 0x1F);
        mPanel->showItem(0, cItemIconKind_Sword, (s32)(packet->mBits << 0x19 >> 0x1E) + 2);
        u32 bits = packet->mBits;
        mPanel->showItem(1, (ItemIconKind)((s32)(bits & 0x180) == 0 ? 32 : 1), (s32)(bits << 0x17 >> 0x1E) + 1);
        mPanel->showItem(2, cItemIconKind_Clothes, (s32)(packet->mBits << 0x15 >> 0x1E) + 2);
    }
    s32 reward = packet->getReward();
    mPanel->showReward(reward, 0);
    if (!mHasPouch) {
        itemXIcon = cItemIconKind_None;
    } else {
        itemXIcon = getShadowLinkItemIconKind((ShadowLinkItem)(packet->mBits << 0xC >> 0x1B));
    }
    mPanel->setButtonItem(1, itemXIcon);
    ItemIconKind itemYIcon = getShadowLinkItemIconKind((ShadowLinkItem)(packet->mBits << 7 >> 0x1B));
    mPanel->setButtonItem(0, itemYIcon);
    s32 versionFlags = packet->mVersionFlags;
    mPanel->showPowerUps((u32)versionFlags >> 0x1F, (packet->mBits & 0x2000000) >> 0x19, (u32)(versionFlags & 0x40000000) >> 0x1E);
    nw::lyt::Pane* powerUpSwordPane = mPowerUpSwordPane;
    if (powerUpSwordPane) {
        u8 flags = powerUpSwordPane->mFlags;
        AnimLayout* layout = mLayout;
        s32 isVisible = flags & 1;
        s32 hasPowerUpSword = (u32)(packet->mVersionFlags & 0x20000000) >> 0x1D;
        if (isVisible != 0) isVisible = 1;
        if (isVisible != hasPowerUpSword) {
            powerUpSwordPane->mFlags = flags & 0xFE | hasPowerUpSword;
            if (hasPowerUpSword != 0) layout->mFlags |= 2;
        }
    }
    mModel->setClothes(packet->mBits << 0x15 >> 0x1E);
    mModel->setShield(packet->mBits << 0x17 >> 0x1E);
    mModel->setSword(packet->mBits << 0x19 >> 0x1E);
    mModel->setBoots((packet->mBits & 0x2000000) >> 0x19);
}

void SRCSettingTop::update()
{
    s32 widgetsOffset = mWidgetsOffset;
    Widget* widget = (Widget*)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while ((u32)(s32)widget != (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        if (widget->isActive()) widget->update();
        widget = (Widget*)(field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset);
    }
    Widget::update();
    mModel->update();
}

void SRCSettingTop::onHidden()
{
    InOutWidget::onHidden();
    s32 widgetsOffset = mWidgetsOffset;
    s32 widget = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        field<u8>(widget, 0xE) = 0;
        widget = field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset;
    }
    mLoopAnim.stop();
    giveUpInput();
    if (!mWasClearing) sSceneMgr->setClearing(false);
    sLayoutMgr->mViewIndex = 0;
}

void SRCSettingTop::executeIdle()
{
    WindowCursor* cursor = mCursor;
    s32 row = (u8)cursor->mRow;
    s32 column = (u8)cursor->mColumn;
    bool isDecided = mPanel->isAnyButtonDecided();
    if (!isDecided || (mHasPouch != 1 && row != 1 && column != 0)) {
        u8 cursorPosition = mCursorPosition;
        if (row == (s32)(cursorPosition >> 6)) {
            s32 savedColumn = row != 0 ? (s32)((u32)(cursorPosition << 0x1C) >> 0x1E) : cursorPosition & 3;
            if (savedColumn != column) {
                if ((mHasPouch | row) == 0) {
                    WindowCursor* cursor2 = mCursor;
                    cursor2->mColumn = 0;
                    cursor2->mRow = row;
                    return;
                }
                if (row == 0) {
                    mCursorPosition = cursorPosition & ~3 | column & 3;
                    goto L41;
                }
                mCursorPosition = cursorPosition & ~0xC | (column & 3) << 2;
                goto L41;
            }
            bool isChanged = mPanel->isAnyButtonChanged();
            if (isChanged) goto L41;
        } else {
            s32 newPosition = (u8)(cursorPosition & ~0xC0 | row << 6);
            mCursorPosition = newPosition;
            if (row != 0) newPosition = (u32)newPosition >> 2;
            s32 rowColumn = newPosition & 3;
            if (column == rowColumn) goto L41;
            WindowCursor* cursor3 = mCursor;
            cursor3->mColumn = rowColumn;
            cursor3->mRow = row;
            mStateMachine.change(cState_WaitFrame);
        }
        return;
    }
L41:;
    mStateMachine.change(cState_ChangeWait);
}

SRCSettingTop::SRCSettingTop()
    : LayoutWindow(1)
{
    s32 stack[452];
    sead::BufferedSafeString* bufferedSafeString;
    void* rankAnims;
    s32 k;
    mStateMachine.mOwner = NULL;
    mModel = new ShadowLinkSettingModel(1);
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
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mRankAnimNum = 0;
    mRankAnims = NULL;
    mPanel = new ShadowLinkPanel(sSRCSettingTLayoutName);
    mSetting = NULL;
    mPowerUpSwordPane = NULL;
    mCursorPosition = 4;
    mModelAngle = 0;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &SRCSettingTop::enterIdle, &SRCSettingTop::executeIdle, NULL);
    mStateMachine.registerState(cState_ChangeWait, "cState_ChangeWait", &SRCSettingTop::enterChangeWait, &SRCSettingTop::executeChangeWait, NULL);
    mStateMachine.registerState(cState_WaitFrame, "cState_WaitFrame", NULL, &SRCSettingTop::executeWaitFrame, NULL);
    mStateMachine.registerState(cState_ItemSelect, "cState_ItemSelect", NULL, &SRCSettingTop::executeItemSelect, NULL);
    mStateMachine.registerState(cState_BoardChange, "cState_BoardChange", &SRCSettingTop::enterBoardChange, &SRCSettingTop::executeBoardChange, NULL);
    mStateMachine.registerState(cState_ItemRefresh, "cState_ItemRefresh", &SRCSettingTop::enterItemRefresh, &SRCSettingTop::executeItemRefresh, NULL);
    mStateMachine.registerState(cState_DecidePause, "cState_DecidePause", &SRCSettingTop::enterDecidePause, &SRCSettingTop::executeDecidePause, NULL);
    sAreTextCommandsDynamic = true;
    init(sSRCSettingTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xC);
    for (s32 i = 0; i < 8; i++) {
        layout->addTrack(i, sSRCSettingTAnimNames[i].cstr(), NULL);
    }
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 0;
    mLoopAnim.mMode = 0;
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mHeartOneLineAnim.mLayout = layout;
    mHeartOneLineAnim.mIndex = 3;
    mHeartOneLineAnim.mMode = 0;
    mHeartTwoLinesAnim.mLayout = layout;
    mHeartTwoLinesAnim.mIndex = 4;
    mHeartTwoLinesAnim.mMode = 0;
    mChangeAnim.mLayout = layout;
    mChangeAnim.mIndex = 5;
    mChangeAnim.mMode = 4;
    new ((void*)((s32)stack + 16)) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)stack + 16), (void*)&func_00688F10, 0x2C, 0x14);
    s32 j = 0;
L184:;
    for (;;) {
        bufferedSafeString = (sead::BufferedSafeString*)((s32)stack + j * 0x2C + 16);
        for (;;) {
            bufferedSafeString->format("P_Heart_%02d", j);
            j++;
            s32 heartNum = j;
            if (heartNum >= 0x14) break;
            if ((u32)heartNum < 0x14) goto L184;
            bufferedSafeString = (sead::BufferedSafeString*)((s32)stack + 16);
        }
        field<s32>(stack, 0x0) = (s32)&func_00491188;
        field<s32>(stack, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)stack + 0x380), (void*)((s32)stack + 16), 0x2C, 0x14, (void*)field<s32>(stack, 0x0));
        field<s32>(stack, 0x4) = 0;
        field<s32>(stack, 0x8) = 0;
        mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(stack, 0x0), field<s32>(stack, 0x4), (LayoutWindow*)field<s32>(stack, 0x8));
        __aeabi_vec_dtor((void*)((s32)stack + 0x380), (void*)&func_00491254, 0x2C, 0x14);
        __aeabi_vec_dtor((void*)((s32)stack + 16), (void*)&func_00491254, 0x2C, 0x14);
        mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
        field<s32>(stack, 0x0) = (s32)this;
        mPanel->createItemIcons(layout, 3, &sSRCSettingTPartsNames[0], (LayoutWindow*)field<s32>(stack, 0x0));
        field<s32>(stack, 0x0) = (s32)this;
        field<s32>(stack, 0x4) = 0;
        mPanel->createItemButtons(layout, 2, &sSRCSettingTItemButtonNames[0], (LayoutWindow*)field<s32>(stack, 0x0), field<s32>(stack, 0x4));
        field<s32>(stack, 0x4) = 2;
        field<s32>(stack, 0x0) = (s32)this;
        mPanel->createShoulderButtons(layout, 2, &sSRCSettingTShoulderButtonNames[0], (LayoutWindow*)field<s32>(stack, 0x0), field<s32>(stack, 0x4));
        mPanel->setCancelButton(0);
        rankAnims = operator new[](0x30, NULL, 4);
        if (rankAnims) {
        L1CC:;
            __aeabi_vec_ctor_nocookie_nodtor(rankAnims, (void*)&func_00231994, 0xC, 4);
            if (rankAnims) {
                mRankAnims = (LayoutAnim*)rankAnims;
                mRankAnimNum = 4;
            }
        }
        k = 0;
    L1D6:;
        do {
            layout->addTrack(k + 8, sSRCSettingTLevelAnimNames[k], NULL);
            LayoutAnim* layoutAnim = (u32)mRankAnimNum > (u32)k ? &mRankAnims[k] : mRankAnims;
            s32 animSlot = (s32)stack + (safeIndex(k, 4) << 2) + 0x18;
            layoutAnim->mMode = 0;
            layoutAnim->mLayout = layout;
            layoutAnim->mIndex = k + 8;
            s32 rankAnimNum = mRankAnimNum;
            s32* p8 = &mRankAnimNum;
            s32 v36 = rankAnimNum;
            s32 v37 = k;
            if ((u32)v36 > (u32)v37) {
                rankAnimNum = p8[1];
                p8 = (s32*)(k * 3);
            }
            k++;
            field<s32>(animSlot, 0x0) = (u32)v36 > (u32)v37 ? rankAnimNum + ((s32)p8 << 2) : p8[1];
        } while (k < 4);
        field<s32>(stack, 0x0) = field<s32>(stack, 0x24);
        mPanel->setRankAnims((LayoutAnim*)field<s32>(stack, 0x18), (LayoutAnim*)field<s32>(stack, 0x1C), (LayoutAnim*)field<s32>(stack, 0x20), (LayoutAnim*)field<s32>(stack, 0x0));
        field<s32>(stack, 0x10) = 0;
        field<s32>(stack, 0x14) = 0;
        field<s32>(stack, 0x18) = 0;
        ((sead::PtrArrayImpl*)((s32)stack + 16))->setBuffer(3, (void*)((s32)stack + 0x1C));
        if (field<s32>(stack, 0x14) > field<s32>(stack, 0x10)) {
            field<s32>(field<s32>(stack, 0x18), field<s32>(stack, 0x10) * 4) = (s32)sSRCSettingTPowerUpPaneNames;
            field<s32>(stack, 0x10)++;
        }
        if (field<s32>(stack, 0x10) < field<s32>(stack, 0x14)) {
            field<s32>(field<s32>(stack, 0x18), field<s32>(stack, 0x10) * 4) = (s32)data_007137D8;
            field<s32>(stack, 0x10)++;
        }
        if (field<s32>(stack, 0x10) < field<s32>(stack, 0x14)) {
            field<s32>(field<s32>(stack, 0x18), field<s32>(stack, 0x10) * 4) = (s32)data_007137E0;
            field<s32>(stack, 0x10)++;
        }
        field<s32>(stack, 0x28) = 0;
        field<s32>(stack, 0x2C) = 0;
        field<s32>(stack, 0x30) = 0;
        ((sead::PtrArrayImpl*)((s32)stack + 0x28))->setBuffer(3, (void*)((s32)stack + 0x34));
        if (field<s32>(stack, 0x28) < field<s32>(stack, 0x2C)) {
            field<s32>(field<s32>(stack, 0x30), field<s32>(stack, 0x28) * 4) = (s32)sSRCSettingTPowerUpPlaceNames;
            field<s32>(stack, 0x28)++;
        }
        if (field<s32>(stack, 0x28) < field<s32>(stack, 0x2C)) {
            field<s32>(field<s32>(stack, 0x30), field<s32>(stack, 0x28) * 4) = (s32)data_007137F0;
            field<s32>(stack, 0x28)++;
        }
        if (field<s32>(stack, 0x28) < field<s32>(stack, 0x2C)) {
            field<s32>(field<s32>(stack, 0x30), field<s32>(stack, 0x28) * 4) = (s32)data_007137F8;
            field<s32>(stack, 0x28)++;
        }
        mPanel->setPowerUpPanes(layout, (sead::PtrArrayImpl*)((s32)stack + 16), (sead::PtrArrayImpl*)((s32)stack + 0x28));
        mPowerUpSwordPane = layout->findPane("P_PowerUpSword_00");
        mFlags &= ~0x100;
        mCursorPosition = 4;
        field<s32>(stack, 0x0) = 0;
        createCursor(2, 2, 0, field<s32>(stack, 0x0));
        sAreTextCommandsDynamic = false;
        return;
    }
    field<s32>(stack, 0x0) = (s32)&func_00491188;
    field<s32>(stack, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)stack + 0x380), (void*)((s32)stack + 16), 0x2C, 0x14, (void*)field<s32>(stack, 0x0));
    field<s32>(stack, 0x4) = 0;
    field<s32>(stack, 0x8) = 0;
    mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(stack, 0x0), field<s32>(stack, 0x4), (LayoutWindow*)field<s32>(stack, 0x8));
    __aeabi_vec_dtor((void*)((s32)stack + 0x380), (void*)&func_00491254, 0x2C, 0x14);
    __aeabi_vec_dtor((void*)((s32)stack + 16), (void*)&func_00491254, 0x2C, 0x14);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    field<s32>(stack, 0x0) = (s32)this;
    mPanel->createItemIcons(layout, 3, &sSRCSettingTPartsNames[0], (LayoutWindow*)field<s32>(stack, 0x0));
    field<s32>(stack, 0x0) = (s32)this;
    field<s32>(stack, 0x4) = 0;
    mPanel->createItemButtons(layout, 2, &sSRCSettingTItemButtonNames[0], (LayoutWindow*)field<s32>(stack, 0x0), field<s32>(stack, 0x4));
    field<s32>(stack, 0x4) = 2;
    field<s32>(stack, 0x0) = (s32)this;
    mPanel->createShoulderButtons(layout, 2, &sSRCSettingTShoulderButtonNames[0], (LayoutWindow*)field<s32>(stack, 0x0), field<s32>(stack, 0x4));
    mPanel->setCancelButton(0);
    rankAnims = operator new[](0x30, NULL, 4);
    if (rankAnims) goto L1CC;
    k = 0;
    goto L1D6;
}

void LayoutWindow::createCursor(u8 columnNum, u8 rowNum, u16 column, u16 row)
{
    void* cursor = operator new(0xE);
    if (cursor) {
        field<u8>(cursor, 0x1) = 0;
        field<u8>(cursor, 0x3) = 0;
        field<u16>(cursor, 0x4) = column;
        field<u16>(cursor, 0x6) = row;
        field<u8>(cursor, 0xC) = 0;
        field<u16>(cursor, 0x8) = column;
        field<u16>(cursor, 0xA) = row;
        field<u8>(cursor, 0x0) = columnNum;
        field<u8>(cursor, 0x2) = rowNum;
    }
    mCursor = (WindowCursor*)cursor;
}

bool FaderMgr::isFading()
{
    s32 isAnyFading;
    s32 i = 0;
    for (;;) {
        if (mFaders[i]->mFadeState == 0) {
            i++;
            if ((u32)i < 0xF) continue;
            break;
        }
    LD:;
        isAnyFading = 1;
        return isAnyFading;
    }
    if (mColorFades.mCount > 0) goto LD;
    isAnyFading = 0;
    return isAnyFading;
}

bool SceneMgr::isClearing()
{
    s32 clearBit = mFramework->mClearMask & 1;
    if (clearBit != 0) clearBit = 1;
    return clearBit;
}

bool ShadowLinkMenu::isSettingBottomShown()
{
    s32 isShown;
    SRCSettingBottom* settingBottom = mSettingBottom;
    if (settingBottom && (u8)settingBottom->mState == 3 && (u8)settingBottom->mNextState == 3 && !sFaderMgr->isFading()) {
        isShown = 1;
    } else {
        isShown = 0;
    }
    return isShown;
}

bool ShadowLinkPanel::isAnyButtonChanged()
{
    s32 isAnyChanged = 0;
    s32 shoulderButton = isAnyChanged;
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    s32 itemButton = shoulderButton;
    if (itemButtonNum != 0) {
        do {
            bool isItemChanged = itemButtons[itemButton].isChanged();
            itemButton++;
            isAnyChanged |= isItemChanged;
        } while (itemButton != itemButtonNum);
    }
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if (shoulderButtonNum != 0) {
        do {
            bool isShoulderChanged = shoulderButtons[shoulderButton].isChanged();
            shoulderButton++;
            isAnyChanged |= isShoulderChanged;
        } while (shoulderButton != shoulderButtonNum);
    }
    return isAnyChanged;
}

bool ShadowLinkPanel::changesRewardRank(s32 reward)
{
    s32 shadowLinkRewardRank = getShadowLinkRewardRank(reward);
    return shadowLinkRewardRank != mRewardRank ? 1 : 0;
}

bool ShadowLinkPanel::areButtonsReady()
{
    bool isButtonReady;
    s32 i = 0;
    s32 itemButtonNum = mItemButtonNum;
    s32 itemButton = i;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    if (itemButtonNum != 0) {
        do {
            ShadowLinkItemButton* shadowLinkItemButton = &itemButtons[itemButton];
            isButtonReady = shadowLinkItemButton->isReady();
            if (!isButtonReady) return isButtonReady;
            itemButton++;
        } while (itemButton != itemButtonNum);
    }
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if (shoulderButtonNum != 0) {
        do {
            ShadowLinkItemButton* shadowLinkItemButton2 = &shoulderButtons[i];
            isButtonReady = shadowLinkItemButton2->isReady();
            if (!isButtonReady) return isButtonReady;
            i++;
        } while (i != shoulderButtonNum);
    }
    isButtonReady = true;
    return isButtonReady;
}

ItemIconKind ShadowLinkPanel::getButtonItem(s32 button)
{
    if (button >= 0) {
        s32 buttonNum = mItemButtonNum;
        if (buttonNum > button) {
            ShadowLinkItemButton* shadowLinkItemButton = (u32)buttonNum <= (u32)button ? mItemButtons : &mItemButtons[button];
            s8 itemIndex = shadowLinkItemButton->mItemIndex;
            if (itemIndex != -1) return (ItemIconKind)shadowLinkItemButton->mItems[safeIndex(itemIndex, 32)];
        }
    }
    return cItemIconKind_None;
}

bool ShadowLinkPanel::isAnyButtonDecided()
{
    s32 i = 0;
    s32 itemButtonNum = mItemButtonNum;
    s32 itemButton = i;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    if (itemButtonNum != 0) {
        do {
            ShadowLinkItemButton* shadowLinkItemButton = &itemButtons[itemButton];
            if (shadowLinkItemButton->isPressed()) return true;
            itemButton++;
        } while (itemButton != itemButtonNum);
    }
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if (shoulderButtonNum != 0) {
        do {
            ShadowLinkItemButton* shadowLinkItemButton2 = &shoulderButtons[i];
            if (shadowLinkItemButton2->isPressed()) return true;
            i++;
        } while (i != shoulderButtonNum);
    }
    return false;
}

bool ShadowLinkSettingModel::isPoseEnd()
{
    u8 pose = mPose;
    s32 track = field<s32>((u32)mPoseAnimators.mPtrNum > pose ? mPoseAnimators.mPtrs[pose] : NULL, 0x14);
    if (field<u8>(track, 0x1C) == 0) {
        if (!(field<f32>(track, 0x10) >= 0.0f)) {
            if (!(field<f32>(track, 0x8) <= 0.0f)) return false;
        } else if (field<f32>(track, 0x8) != field<f32>(track, 0x14)) {
            return false;
        }
        return true;
    }
    return false;
}

bool ShadowLinkSettingModel::isPoseFramePassed(f32 frame)
{
    u8 pose = mPose;
    s32 frames = field<s32>((u32)mPoseAnimators.mPtrNum > pose ? mPoseAnimators.mPtrs[pose] : NULL, 0x14) + 8;
    f32 frameNow = field<f32>(frames, 0x0);
    f32 prevFrame = field<f32>(frames, 0x4);
    f32 endFrame = field<f32>(frames, 0xC);
    if (!(prevFrame <= frameNow)) {
        if (!(endFrame <= prevFrame)) {
            if ((frame > prevFrame && frame <= endFrame) || (frame >= 0.0f && frame <= frameNow)) return true;
        } else if (frame >= 0.0f && frame <= frameNow) {
            return true;
        }
    } else if (prevFrame < frame && frameNow >= frame) {
        return true;
    }
    return false;
}

bool SoundMgr::playSE(s32 soundId, SoundHandle* handle)
{
    s32 isPlayed = (s32)mSEPlayer->play(soundId);
    SndObj* sndObj = (SndObj*)isPlayed;
    if (sndObj) {
        if (handle) handle->set(sndObj);
        isPlayed = 1;
    }
    return isPlayed;
}
