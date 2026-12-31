#include "Menu/AnimLayout.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileSelectT.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageFileMapNode.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Resource/Path.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern f32 data_006A5E3C;
extern f32 data_006A5E40;
extern f32 data_006A5E44;
extern f32 data_006A5E48;
extern f32 data_006A5E4C;
extern f32 data_006A5E50;
extern f32 data_006A5E54;
extern f32 data_006A5E58;
extern f32 data_006A5E5C;
extern f32 data_006A5E60;
extern f32 data_006A5E64;
extern f32 data_006A5E68;
extern f32 data_006A5E6C;
extern f32 data_006A5E70;
extern f32 data_006A5E74;
extern f32 data_006A5E78;
extern f32 data_006A5E7C;
extern s32 data_006A5E80;
extern f32 data_006A5E84;
extern f32 data_006A5E88;
extern f32 data_006A5E8C;
extern f32 data_006A5E90;
extern f32 data_006A5E94;
extern f32 data_006A5E98;
extern f32 data_006A5E9C;
extern f32 data_006A5EA0;
extern f32 data_006A5EA4;
extern f32 data_006A5EA8;
extern f32 data_006A5EAC;
extern f32 data_006A5EB0;
extern f32 data_006A5EB4;
extern f32 data_006A5EB8;
extern f32 data_006A5EBC;
extern f32 data_006A5EC0;
extern s32 data_006A5EC4;
extern s32 data_006A5EC8;
extern s32 data_006A5ECC;
extern s32 data_006A5ED0;
extern s32 data_006A5ED4;
extern s32 data_006A5ED8;
extern s32 data_006A5EDC;
extern s32 data_006A5EE0;
extern s32 data_006A5EE4;
extern s32 data_006A5EE8;
extern s32 data_006A5EEC;
extern s32 data_006A5EF0;
extern const char16* data_0070D7D8;
extern const char16* data_0070D7DC;

void FileSelectT::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    s8 state = mInOutStateMachine.mState;
    StateMachine<FileSelectT>::Execute* execute = mInOutStateMachine.mExecute;
    FileSelectT* owner = mInOutStateMachine.mOwner;
    (owner->*execute[state])();
    EventPlayer* events2 = mInOutStateMachine.mEvents;
    s32 v8 = (s32)mInOutStateMachine.mTimer + 1;
    mInOutStateMachine.mTimer = v8;
    if (events2) events2->update(true, (f32)(u32)v8);
    mTelopStateMachine.execute();
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (sSaveMgr2->mSaveData.mIsHardModeUnlocked) {
        for (s32 i = 0; i < 3; i++) {
            if (sSaveMgr2->mSaveData.mFiles[i].mPlayerInfo.mIsHardMode) {
                if (0 != 0) break;
                goto L72;
            }
        }
        if ((u8)mTelopStateMachine.mState != 3) return;
        mAttentionAnim.mMode = 0;
        mAttentionAnim.play(1.0f);
        mTelopStateMachine.change(0);
        return;
    }
L72:;
    s8 state2 = mTelopStateMachine.mState;
    if (state2 != 2 && state2 != 3) {
        mAttentionAnim.mMode = 2;
        mAttentionAnim.play(1.0f);
        mTelopStateMachine.change(2);
    }
}

void FileSelectT::startWait()
{
    nw::ut::Rect textRect;
    LayoutWidget::startWait();
    textRect = getTextDrawRect(mAttentionText);
    mAttentionWidth = textRect.mRight - textRect.mLeft + 24.0f;
    placeNextAttention();
}

void FileSelectT::executeInWait()
{

}

void FileSelectT::enterIn()
{
    mInOutAnim.stop();
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 0;
    mInOutAnim.mMode = 0;
    mInOutAnim.play(1.0f);
}

void FileSelectT::executeScroll()
{
    f32 nextScroll = mScroll + 1.0f;
    mScroll = nextScroll;
    nw::lyt::Pane* attentionTextPane = mAttentionTextPane;
    attentionTextPane->mTranslate.x = -nextScroll;
    attentionTextPane->mTranslate.y = 0.0f;
    attentionTextPane->mTranslate.z = 0.0f;
    attentionTextPane->mFlags = attentionTextPane->mFlags & 0xEF | 16;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    f32 scroll = mScroll;
    f32 attentionWidth = mAttentionWidth;
    if (scroll >= attentionWidth) mScroll = scroll - (attentionWidth + 32.0f);
}

// Shows what the save file holds: sword, clothes, shield, number, rupees and place.
void FileSelectT::updateFile()
{
    s32 playerData[104];
    MessageInfo messageInfo;
    memcpy(playerData, (u8*)sSaveMgr + (s16)mFile * (s16)0x581 * 4 + 0xA8C, 0x1A0);
    f32 swordLevel = (f32)(u32)field<u8>(playerData, 0x8);
    f32 clothesLevel = (f32)(u32)field<u8>(playerData, 0x27);
    f32 shieldLevel = (f32)(u32)field<u8>(playerData, 0x9);
    if (swordLevel < 2.0f) {
        nw::lyt::Pane* swordPane = mLayout->findPane("P_Sword_00");
        if (swordPane) {
            u8 flags = swordPane->mFlags;
            if ((flags & 1) != 0) swordPane->mFlags = flags & 0xFE;
        }
    } else {
        AnimLayout* layout = mLayout;
        nw::lyt::Pane* swordPane2 = mLayout->findPane("P_Sword_00");
        if (swordPane2) {
            u8 flags2 = swordPane2->mFlags;
            if ((flags2 & 1) == 0) {
                swordPane2->mFlags = flags2 & 0xFE | 1;
                layout->mFlags |= 2;
            }
        }
        if (swordLevel > 5.0f) swordLevel = 5.0f;
        mSwordAnim.setFrame(swordLevel - 2.0f);
    }
    if (clothesLevel < 2.0f) {
        mClothesAnim.setFrame(0.0f);
    } else {
        if (clothesLevel > 4.0f) clothesLevel = 4.0f;
        mClothesAnim.setFrame(clothesLevel - 2.0f);
    }
    if (shieldLevel < 2.0f) {
        nw::lyt::Pane* shieldPane = mLayout->findPane("P_Shield_00");
        if (shieldPane) {
            u8 flags3 = shieldPane->mFlags;
            if ((flags3 & 1) != 0) shieldPane->mFlags = flags3 & 0xFE;
        }
    } else {
        AnimLayout* layout2 = mLayout;
        AnimLayout* layout3 = mLayout;
        if (shieldLevel > 3.0f) shieldLevel = 3.0f;
        nw::lyt::Pane* shieldPane2 = layout3->findPane("P_Shield_00");
        if (shieldPane2) {
            u8 flags4 = shieldPane2->mFlags;
            if ((flags4 & 1) == 0) {
                shieldPane2->mFlags = flags4 & 0xFE | 1;
                layout2->mFlags |= 2;
            }
        }
        mShieldAnim.setFrame(shieldLevel - 2.0f);
    }
    messageInfo.mText = NULL;
    messageInfo.mFile = NULL;
    messageInfo.mSize = 0;
    messageInfo.mIndex = -1;
    if (mFileNumberText) {
        bool message = sMessageMgr->getMessage(&messageInfo, sFileSelectTName, (const char*)field<s32>(field<u8>(sSaveMgr, (s16)mFile * (s16)0x581 * 4 + 0x1742) != 0 ? (void*)&sFileNumberHardLabel : (void*)&sFileNumberLabel, 0x4));
        if (message) {
            mWriter->mNumbers[0] = mFile + 1;
            mWriter->start(&messageInfo);
            MessageWriter* writer = mWriter;
            GameTextBox* fileNumberText = mFileNumberText;
            writer->mDrawnLineNum = 0;
            writer->mDrawnPauseNum = 0;
            MessageWriter* writer2 = mWriter;
            fileNumberText->setString(writer2->mText, 0, writer2->mTextSize >> 1);
        }
    }
    if (mRupeeText && sMessageMgr->getMessage(&messageInfo, sFileSelectTName, sRupeeLabel)) {
        mWriter->mNumbers[0] = field<u16>(sSaveMgr, (s16)mFile * (s16)0x581 * 4 + 0xB5A);
        mWriter->start(&messageInfo);
        MessageWriter* writer3 = mWriter;
        GameTextBox* rupeeText = mRupeeText;
        writer3->mDrawnLineNum = 0;
        writer3->mDrawnPauseNum = 0;
        MessageWriter* writer4 = mWriter;
        rupeeText->setString(writer4->mText, 0, writer4->mTextSize >> 1);
    }
    s32 v22 = (s16)mFile * (s16)0x581;
    SaveData* saveData = &sSaveMgr->mSaveData;
    s32 course = field<s32>(saveData, v22 * 4);
    if (course != 0xA) {
        if (course > 0xA) {
            if (course == 0xB || course == 0xC || course == 0x12 || course == 0x16) goto LF8;
        } else if (course == 0 || course == 2 || course == 4 || course == 9) {
            goto LF8;
        }
        bool isNew = ((SaveFile*)((u8*)saveData + v22 * 4))->isNew();
        if (!isNew) {
            mSavePointAnim.setFrame(1.0f);
            goto L11F;
        }
    }
LF8:;
    mSavePointAnim.setFrame(0.0f);
L11F:;
    const char* locationName = &sSaveMgr->mSaveData.mFiles[0].mLocationName[(s16)mFile * (s16)0x581 * 4];
    if (*locationName == 0) {
        GameTextBox* savePlaceText = mSavePlaceText;
        if (savePlaceText) {
            u8 flags5 = savePlaceText->mFlags;
            if ((flags5 & 1) != 0) savePlaceText->mFlags = flags5 & 0xFE;
        }
    } else {
        bool messageByPath = sMessageMgr->getMessageByPath(&messageInfo, locationName);
        if (messageByPath) {
            sead::WFixedSafeString<32> placeName;
            s32 placeNameLength = messageInfo.copyText(&placeName);
            GameTextBox* savePlaceText2 = mSavePlaceText;
            const char16* p3 = placeName.cstr();
            savePlaceText2->setString(p3, 0, (u16)placeNameLength);
            AnimLayout* layout4 = mLayout;
            GameTextBox* savePlaceText3 = mSavePlaceText;
            if (savePlaceText3) {
                u8 flags6 = savePlaceText3->mFlags;
                if ((flags6 & 1) == 0) {
                    savePlaceText3->mFlags = flags6 & 0xFE | 1;
                    layout4->mFlags |= 2;
                }
            }
        }
    }
}

void FileSelectT::enterOut()
{
    mInOutAnim.stop();
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 2;
    mInOutAnim.mMode = 0;
    mInOutAnim.play(1.0f);
}

void FileSelectT::executeOutWait()
{

}

void FileSelectT::enterWait()
{

}

// Puts the copy of the text and its icon behind the end of the first.
void FileSelectT::placeNextAttention()
{
    nw::lyt::Pane* nextAttentionIcon = mNextAttentionIcon;
    f32 iconX = mAttentionWidth + -154.0f;
    nextAttentionIcon->mTranslate.z = 0.0f;
    nextAttentionIcon->mTranslate.x = iconX;
    nextAttentionIcon->mTranslate.y = 107.0f;
    nextAttentionIcon->mFlags = nextAttentionIcon->mFlags & 0xEF | 16;
    nw::lyt::Pane* nextAttentionText = mNextAttentionText;
    f32 textLeft = mAttentionWidth + -186.0f;
    f32 textWidth = nextAttentionText->mSize.x;
    nextAttentionText->mTranslate.z = 0.0f;
    nextAttentionText->mTranslate.x = textLeft + 45.0f + textWidth * 0.5f;
    nextAttentionText->mTranslate.y = 108.0f;
    nextAttentionText->mFlags = nextAttentionText->mFlags & 0xEF | 16;
}

void FileSelectT::executeWait()
{

}

FileSelectT::FileSelectT()
    : LayoutWindow(0)
{
    s32 b5c[5];
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mInOutStateMachine.mOwner = NULL;
    mInOutStateMachine.mEnter = NULL;
    mInOutStateMachine.mExecute = NULL;
    mInOutStateMachine.mExit = NULL;
    mTelopStateMachine.mOwner = NULL;
    mTelopStateMachine.mEnter = NULL;
    mTelopStateMachine.mExecute = NULL;
    mTelopStateMachine.mExit = NULL;
    mInOutAnim.mMode = 0;
    mInOutAnim.mIndex = -1;
    mInOutAnim.mFrame = 0.0f;
    mInOutAnim.mLayout = NULL;
    mSwordAnim.mMode = 0;
    mSwordAnim.mIndex = -1;
    mSwordAnim.mFrame = 0.0f;
    mSwordAnim.mLayout = NULL;
    mClothesAnim.mMode = 0;
    mClothesAnim.mIndex = -1;
    mClothesAnim.mFrame = 0.0f;
    mClothesAnim.mLayout = NULL;
    mShieldAnim.mMode = 0;
    mShieldAnim.mIndex = -1;
    mShieldAnim.mFrame = 0.0f;
    mShieldAnim.mLayout = NULL;
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mSavePointAnim.mMode = 0;
    mSavePointAnim.mIndex = -1;
    mSavePointAnim.mFrame = 0.0f;
    mSavePointAnim.mLayout = NULL;
    mAttentionAnim.mMode = 0;
    mAttentionAnim.mIndex = -1;
    mAttentionAnim.mFrame = 0.0f;
    mAttentionAnim.mLayout = NULL;
    mAttentionTextAnim.mMode = 0;
    mAttentionTextAnim.mIndex = -1;
    mAttentionTextAnim.mFrame = 0.0f;
    mAttentionTextAnim.mLayout = NULL;
    mWriter = new MessageWriter(0x400, NULL, false);
    mFileNumberText = NULL;
    mRupeeText = NULL;
    mSavePlaceText = NULL;
    mAttentionTextPane = NULL;
    mAttentionText = NULL;
    mNextAttentionText = NULL;
    mNextAttentionIcon = NULL;
    mScroll = 0.0f;
    mAttentionWidth = 0.0f;
    mFile = 0;
    init(sFileSelectTName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(9);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "ChangeFile", NULL);
    layout->addTrack(2, "Out", NULL);
    layout->addTrack(3, "SetEquipmentIcon", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Sword_00"))->cstr()));
    layout->addTrack(4, "SetEquipmentIcon", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Clothes_00"))->cstr()));
    layout->addTrack(5, "SetEquipmentIcon", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Shield_00"))->cstr()));
    layout->addTrack(6, "SetSavePointIcon", NULL);
    layout->addTrack(7, "InAttention", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_AttentionBase_00"))->cstr()));
    layout->addTrack(8, "InAttention", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_AttentionText_00"))->cstr()));
    mChangeAnim.mLayout = layout;
    mChangeAnim.mIndex = 1;
    mChangeAnim.mMode = 0;
    mSwordAnim.mLayout = layout;
    mSwordAnim.mIndex = 3;
    mSwordAnim.mMode = 5;
    mClothesAnim.mLayout = layout;
    mClothesAnim.mIndex = 4;
    mClothesAnim.mMode = 5;
    mShieldAnim.mLayout = layout;
    mShieldAnim.mIndex = 5;
    mShieldAnim.mMode = 5;
    mSavePointAnim.mLayout = layout;
    mSavePointAnim.mIndex = 6;
    mSavePointAnim.mMode = 5;
    mAttentionAnim.mLayout = layout;
    mAttentionAnim.mIndex = 7;
    mAttentionAnim.mMode = 0;
    mAttentionTextAnim.mLayout = layout;
    mAttentionTextAnim.mIndex = 8;
    mAttentionTextAnim.mMode = 0;
    nw::lyt::Pane* pane = mLayout->findPane(sFileNumberPaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L143;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L143:;
    mFileNumberText = (GameTextBox*)pane;
    nw::lyt::Pane* pane2 = mLayout->findPane(sRupeePaneName);
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sGameTextBoxTypeInfo) goto L154;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane2 = NULL;
L154:;
    mRupeeText = (GameTextBox*)pane2;
    nw::lyt::Pane* pane3 = mLayout->findPane(sSavePlacePaneName);
    if (pane3) {
        s32 runtimeTypeInfo13 = pane3->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo13 == (u32)(s32)&sGameTextBoxTypeInfo) goto L165;
            runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
        } while (runtimeTypeInfo13 != 0);
    }
    pane3 = NULL;
L165:;
    mSavePlaceText = (GameTextBox*)pane3;
    mAttentionTextPane = mLayout->findPane(sAttentionTextPaneName);
    nw::lyt::Pane* pane4 = mLayout->findPane(sHardModeAttentionPaneName);
    if (pane4) {
        s32 runtimeTypeInfo19 = pane4->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo19 == (u32)(s32)&sGameTextBoxTypeInfo) goto L17A;
            runtimeTypeInfo19 = field<s32>(runtimeTypeInfo19, 0x0);
        } while (runtimeTypeInfo19 != 0);
    }
    pane4 = NULL;
L17A:;
    mAttentionText = (GameTextBox*)pane4;
    mNextAttentionIcon = mLayout->findPane(sNextAttentionIconPaneName);
    mNextAttentionText = mLayout->findPane(sNextAttentionTextPaneName);
    field<u8>(b5c, 0x0) = 3;
    mStateMachine.initialize(this, *(u8*)b5c);
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Wait");
    f32 x85 = data_006A5E3C;
    f32 x86 = data_006A5E40;
    f32 x87 = data_006A5E44;
    f32 x88 = data_006A5E48;
    f32 x89 = data_006A5E4C;
    f32 x90 = data_006A5E50;
    field<u8>(b5c, 0x0) = 0;
    StateMachine<FileSelectT>::Enter* enter = mStateMachine.mEnter;
    field<f32>(enter, 0x0) = x85;
    field<f32>(enter, 0x4) = x86;
    StateMachine<FileSelectT>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x87;
    field<f32>(execute, 0x4) = x88;
    StateMachine<FileSelectT>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x89;
    field<f32>(exit, 0x4) = x90;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_ChangeStart");
    f32 x95 = data_006A5E54;
    f32 x96 = data_006A5E58;
    f32 x97 = data_006A5E5C;
    f32 x98 = data_006A5E60;
    field<u8>(b5c, 0x0) = 1;
    StateMachine<FileSelectT>::Enter* enter2 = mStateMachine.mEnter;
    field<f32>(enter2, 0x8) = x95;
    field<f32>(enter2, 0xC) = x96;
    StateMachine<FileSelectT>::Execute* execute2 = mStateMachine.mExecute;
    field<f32>(execute2, 0x8) = x97;
    field<f32>(execute2, 0xC) = x98;
    StateMachine<FileSelectT>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x89;
    field<f32>(exit2, 0xC) = x90;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_ChangeEnd");
    f32 x103 = data_006A5E64;
    f32 x104 = data_006A5E68;
    f32 x105 = data_006A5E6C;
    f32 x106 = data_006A5E70;
    field<u8>(b5c, 0x0) = 2;
    StateMachine<FileSelectT>::Enter* enter3 = mStateMachine.mEnter;
    field<f32>(enter3, 0x10) = x103;
    field<f32>(enter3, 0x14) = x104;
    StateMachine<FileSelectT>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x105;
    field<f32>(execute3, 0x14) = x106;
    StateMachine<FileSelectT>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x89;
    field<f32>(exit3, 0x14) = x90;
    mStateMachine.change(0);
    field<u8>(b5c, 0x0) = 4;
    mInOutStateMachine.initialize(this, *(u8*)b5c);
    ((StateMachineBase*)&mInOutStateMachine)->setName(0, "cInOutState_OutWait");
    s32 v45 = data_006A5E80;
    f32 x119 = data_006A5E74;
    f32 x120 = data_006A5E78;
    f32 x121 = data_006A5E7C;
    field<u8>(b5c, 0x0) = 0;
    StateMachine<FileSelectT>::Enter* enter4 = mInOutStateMachine.mEnter;
    field<f32>(enter4, 0x0) = x119;
    field<f32>(enter4, 0x4) = x120;
    StateMachine<FileSelectT>::Execute* execute4 = mInOutStateMachine.mExecute;
    field<f32>(execute4, 0x0) = x121;
    field<s32>(execute4, 0x4) = v45;
    StateMachine<FileSelectT>::Exit* exit4 = mInOutStateMachine.mExit;
    field<f32>(exit4, 0x0) = x89;
    field<f32>(exit4, 0x4) = x90;
    ((StateMachineBase*)&mInOutStateMachine)->setName(1, "cInOutState_In");
    f32 x126 = data_006A5E84;
    f32 x127 = data_006A5E88;
    f32 x128 = data_006A5E8C;
    f32 x129 = data_006A5E90;
    field<u8>(b5c, 0x0) = 1;
    StateMachine<FileSelectT>::Enter* enter5 = mInOutStateMachine.mEnter;
    field<f32>(enter5, 0x8) = x126;
    field<f32>(enter5, 0xC) = x127;
    StateMachine<FileSelectT>::Execute* execute5 = mInOutStateMachine.mExecute;
    field<f32>(execute5, 0x8) = x128;
    field<f32>(execute5, 0xC) = x129;
    StateMachine<FileSelectT>::Exit* exit5 = mInOutStateMachine.mExit;
    field<f32>(exit5, 0x8) = x89;
    field<f32>(exit5, 0xC) = x90;
    ((StateMachineBase*)&mInOutStateMachine)->setName(2, "cInOutState_InWait");
    f32 x134 = data_006A5E94;
    f32 x135 = data_006A5E98;
    f32 x136 = data_006A5E9C;
    f32 x137 = data_006A5EA0;
    field<u8>(b5c, 0x0) = 2;
    StateMachine<FileSelectT>::Enter* enter6 = mInOutStateMachine.mEnter;
    field<f32>(enter6, 0x10) = x134;
    field<f32>(enter6, 0x14) = x135;
    StateMachine<FileSelectT>::Execute* execute6 = mInOutStateMachine.mExecute;
    field<f32>(execute6, 0x10) = x136;
    field<f32>(execute6, 0x14) = x137;
    StateMachine<FileSelectT>::Exit* exit6 = mInOutStateMachine.mExit;
    field<f32>(exit6, 0x10) = x89;
    field<f32>(exit6, 0x14) = x90;
    ((StateMachineBase*)&mInOutStateMachine)->setName(3, "cInOutState_Out");
    f32 x142 = data_006A5EA4;
    f32 x143 = data_006A5EA8;
    f32 x144 = data_006A5EAC;
    f32 x145 = data_006A5EB0;
    field<u8>(b5c, 0x0) = 3;
    StateMachine<FileSelectT>::Enter* enter7 = mInOutStateMachine.mEnter;
    field<f32>(enter7, 0x18) = x142;
    field<f32>(enter7, 0x1C) = x143;
    StateMachine<FileSelectT>::Execute* execute7 = mInOutStateMachine.mExecute;
    field<f32>(execute7, 0x18) = x144;
    field<f32>(execute7, 0x1C) = x145;
    StateMachine<FileSelectT>::Exit* exit7 = mInOutStateMachine.mExit;
    field<f32>(exit7, 0x18) = x89;
    field<f32>(exit7, 0x1C) = x90;
    mInOutStateMachine.change(0);
    field<u8>(b5c, 0x0) = 4;
    mTelopStateMachine.initialize(this, *(u8*)b5c);
    ((StateMachineBase*)&mTelopStateMachine)->setName(0, "cTelopState_ScrollWait");
    f32 x158 = data_006A5EB4;
    f32 x159 = data_006A5EB8;
    f32 x160 = data_006A5EBC;
    f32 x161 = data_006A5EC0;
    field<u8>(b5c, 0x0) = 0;
    StateMachine<FileSelectT>::Enter* enter8 = mTelopStateMachine.mEnter;
    field<f32>(enter8, 0x0) = x158;
    field<f32>(enter8, 0x4) = x159;
    StateMachine<FileSelectT>::Execute* execute8 = mTelopStateMachine.mExecute;
    field<f32>(execute8, 0x0) = x160;
    field<f32>(execute8, 0x4) = x161;
    StateMachine<FileSelectT>::Exit* exit8 = mTelopStateMachine.mExit;
    field<f32>(exit8, 0x0) = x89;
    field<f32>(exit8, 0x4) = x90;
    ((StateMachineBase*)&mTelopStateMachine)->setName(1, "cTelopState_Scroll");
    s32 v60 = data_006A5EC4;
    s32 v61 = data_006A5EC8;
    s32 v62 = data_006A5ECC;
    s32 v63 = data_006A5ED0;
    field<u8>(b5c, 0x0) = 1;
    StateMachine<FileSelectT>::Enter* enter9 = mTelopStateMachine.mEnter;
    field<s32>(enter9, 0x8) = v60;
    field<s32>(enter9, 0xC) = v61;
    StateMachine<FileSelectT>::Execute* execute9 = mTelopStateMachine.mExecute;
    field<s32>(execute9, 0x8) = v62;
    field<s32>(execute9, 0xC) = v63;
    StateMachine<FileSelectT>::Exit* exit9 = mTelopStateMachine.mExit;
    field<f32>(exit9, 0x8) = x89;
    field<f32>(exit9, 0xC) = x90;
    ((StateMachineBase*)&mTelopStateMachine)->setName(2, "cTelopState_ScrollOut");
    s32 v66 = data_006A5EE0;
    s32 v67 = data_006A5EDC;
    s32 v68 = data_006A5ED4;
    s32 v69 = data_006A5ED8;
    field<u8>(b5c, 0x0) = 2;
    StateMachine<FileSelectT>::Enter* enter10 = mTelopStateMachine.mEnter;
    field<s32>(enter10, 0x10) = v68;
    field<s32>(enter10, 0x14) = v69;
    StateMachine<FileSelectT>::Execute* execute10 = mTelopStateMachine.mExecute;
    field<s32>(execute10, 0x10) = v67;
    field<s32>(execute10, 0x14) = v66;
    StateMachine<FileSelectT>::Exit* exit10 = mTelopStateMachine.mExit;
    field<f32>(exit10, 0x10) = x89;
    field<f32>(exit10, 0x14) = x90;
    ((StateMachineBase*)&mTelopStateMachine)->setName(3, "cTelopState_ScrollNone");
    s32 v72 = data_006A5EE4;
    s32 v73 = data_006A5EE8;
    s32 v74 = data_006A5EEC;
    s32 v75 = data_006A5EF0;
    field<u8>(b5c, 0x0) = 3;
    StateMachine<FileSelectT>::Enter* enter11 = mTelopStateMachine.mEnter;
    field<s32>(enter11, 0x18) = v72;
    field<s32>(enter11, 0x1C) = v73;
    StateMachine<FileSelectT>::Execute* execute11 = mTelopStateMachine.mExecute;
    field<s32>(execute11, 0x18) = v74;
    field<s32>(execute11, 0x1C) = v75;
    StateMachine<FileSelectT>::Exit* exit11 = mTelopStateMachine.mExit;
    field<f32>(exit11, 0x18) = x89;
    field<f32>(exit11, 0x1C) = x90;
    mTelopStateMachine.change(3);
}

// The path is the file and the label with a slash between them.
bool MessageMgr::getMessageByPath(MessageInfo* out, const sead::SafeString& path)
{
    s32 fileName[3];
    s32 fileNameBuffer[17];
    bool message;
    s32 j;
    s32 isSame;
    s32 pathLength = path.calcLength();
    s32 separatorLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("/"))->calcLength();
    s32 i = 0;
    if (pathLength - separatorLength >= 0) {
        do {
            const char* p = &path.mStringTop[i];
            new (fileName) sead::SafeString(p);
            s32 compareLength = separatorLength;
            ((void (*)(s32, s32))data_006F5990)((s32)fileName, (s32)p);
            const char* p2 = ((sead::SafeString*)fileName)->cstr();
            const char* p3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("/"))->cstr();
            if (p2 != p3) {
                if (compareLength > 0x40000) {
                    compareLength = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (compareLength <= 0) goto L57;
                }
                s32 v6 = field<s32>(fileName, 0x4);
                for (;;) {
                    s8 v7 = field<s8>(v6, j);
                    if (v7 == 0 && p3[j] == 0) goto L57;
                    if (v7 == 0) break;
                    s32 p32 = (s8)p3[j];
                    if (p32 == 0 || v7 != p32) break;
                    j++;
                    if (j >= compareLength) goto L57;
                }
                isSame = 0;
                goto L5A;
            }
        L57:;
            isSame = 1;
        L5A:;
            if (isSame != 0) goto L60;
            i++;
        } while (pathLength - separatorLength >= i);
    }
    i = -1;
L60:;
    s32 separatorIndex = i;
    if (separatorIndex == 0) {
        message = false;
    } else {
        field<s32>(fileName, 0x4) = (s32)fileNameBuffer;
        field<s32>(fileName, 0x8) = 64;
        s32 fileNameLength = i;
        field<u8>(fileNameBuffer, 0x3F) = 0;
        void* p4 = (void*)field<s32>(fileName, 0x4);
        field<u8>(fileNameBuffer, 0x0) = 0;
        field<s32>(fileName, 0x0) = (s32)data_006F5C98;
        if (separatorIndex < 0) fileNameLength = path.calcLength();
        s32 bufferSize = field<s32>(fileName, 0x8);
        if (bufferSize <= fileNameLength) fileNameLength = bufferSize - 1;
        memcpy(p4, (void*)path.cstr(), fileNameLength);
        field<u8>(p4, fileNameLength) = 0;
        s32 labelStart = i + 1;
        const char* stringTop = (const char*)path.calcLength();
        const char* p5 = (const char*)labelStart;
        s32 v15 = 0;
        if ((s32)p5 >= v15) {
            p5 = stringTop;
            v15 = labelStart;
            if ((s32)p5 >= v15) stringTop = path.mStringTop;
        }
        message = getMessage(out, *(sead::SafeString*)fileName, (s32)p5 < v15 ? data_00725978 : &stringTop[labelStart]);
    }
    return message;
}

bool MessageMgr::getMessage(MessageInfo* out, const sead::SafeString& file, const sead::SafeString& label)
{
    if (label.mStringTop[0] == '\0' || file.mStringTop[0] == '\0' || out == NULL) return false;

    // The course's own files come first.
    sead::StrTreeMapNode* node = NULL;
    if (mCourseMessageFiles.mWork != NULL) node = mCourseMessageFiles.find(mCourseMessageFiles.mRoot, file);
    if (node == NULL) node = mMessageFiles.find(mMessageFiles.mRoot, file);
    MessageFile* messageFile = node != NULL ? ((MessageFileMapNode*)node)->mFile : NULL;

    if (messageFile == NULL) {
        sead::WSafeString text(data_0070D7DC); // "The file named wasn't found."
        out->mText = text.mStringTop;
        out->mSize = text.calcLength() * sizeof(char16);
        return false;
    }

    s32 index = messageFile->getTextIndex(label);
    if (index < 0) {
        sead::WSafeString text(data_0070D7D8); // "The label named wasn't found."
        out->mText = text.mStringTop;
        out->mSize = text.calcLength() * sizeof(char16);
        return false;
    }

    s32 size = messageFile->getTextSize(index);
    out->mText = (const char16*)messageFile->getText(index);
    out->mFile = messageFile;
    out->mSize = size;
    out->mIndex = index;
    return true;
}

const char* MessageFile::getText(s32 index)
{
    if (mData && index >= 0) {
        u32 v = mSet.mTextNum;
        if ((s32)v > index && v > (u32)index) return LMS_GetText(mSet.mMessage, index);
    }
    return NULL;
}

s32 MessageFile::getTextSize(s32 index)
{
    if (index < 0 || (s32)mSet.mTextNum <= index) return 0;
    return mSet.getTextSize(index);
}
