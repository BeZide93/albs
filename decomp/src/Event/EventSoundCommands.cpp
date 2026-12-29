#include "Event/EventSoundCommands.hpp"

#include "Library/Applet.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomArchive.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/NewSoundListIsPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundSource.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_00714988[];

EventSoundCommands::EventSoundCommands()
{
    static void (EventSoundCommands::*const cFunctions[])(s32) = {
        &EventSoundCommands::playSE,
        &EventSoundCommands::stopSE,
        &EventSoundCommands::playBgm,
        &EventSoundCommands::stopBgm,
        &EventSoundCommands::prepareBgm,
        &EventSoundCommands::setTalkStartSound,
        &EventSoundCommands::setTalkEndSound,
        &EventSoundCommands::playBgmAfterEvent,
        &EventSoundCommands::playLocationBgm,
        &EventSoundCommands::stopStageBgm,
        &EventSoundCommands::addBgmFlag100,
        &EventSoundCommands::keepBgmVolumeInTalk,
        &EventSoundCommands::runBgmEvent,
        &EventSoundCommands::interruptBgm,
        &EventSoundCommands::prepareInterruptingBgm,
        &EventSoundCommands::disableSwordPutInSound,
        &EventSoundCommands::enableSwordPutInSound,
    };
    for (s32 i = 0; i < 17; ++i) {
        mCommands[i].mObject = (s32)this;
        (void (EventSoundCommands::*&)(s32))mCommands[i].mFunction = cFunctions[i];
    }
}

SoundGroupMgr::SoundGroupMgr()
{
    mGroups.mPtrNum = 0;
    mGroups.mPtrNumMax = 0;
    mGroups.ptrs() = NULL;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    mFree.mStartEnd.mNext = &mFree.mStartEnd;
    mFree.mCount = 0;
    mFree.mStartEnd.mPrev = &mFree.mStartEnd;
    mFree.mOffset = -1;
    mUsed.mStartEnd.mNext = &mUsed.mStartEnd;
    mUsed.mCount = 0;
    mUsed.mStartEnd.mPrev = &mUsed.mStartEnd;
    mUsed.mOffset = -1;
    mNewSounds = new NewSoundList();
    void* p2 = operator new[](0x1600, NULL, 4);
    if (p2) {
        s32 v3 = 0;
        s32 i = 0x1F;
        field<s32>(this, 0xC) = (s32)p2;
        do {
            i--;
            field<s32>(p2, v3 * 4) = (s32)((u8*)p2 + v3 * 4 + 0xAC);
            v3 += 0x2B;
        } while (i != 0);
        field<s32>(p2, 0x14D4) = 0;
        field<s32>(this, 0x10) = (s32)p2;
        ((sead::PtrArrayImpl*)this)->setBuffer(32, (u8*)p2 + 0x1580);
    }
    if (sead::isRoomInPtrArray((sead::PtrArrayImpl*)this, 0, 32)) {
        s32 ptrNum = mGroups.mPtrNum;
        if (ptrNum > 0) {
            SoundGroup** p3 = mGroups.ptrs();
            memmove(&p3[32], p3, ptrNum << 2);
        }
        s32 j = 0;
        do {
            SoundGroup* soundGroup = (SoundGroup*)field<s32>(this, 0xC);
            if (soundGroup) {
                field<s32>(this, 0xC) = (s32)soundGroup->mListNode.mPrev;
                new (soundGroup) SoundGroup();
            }
            s32 v7 = j;
            j++;
            mGroups.ptrs()[v7] = soundGroup;
        } while (j < 32);
        mGroups.mPtrNum += 32;
    }
    mFree.mOffset = 0;
    mUsed.mOffset = 0;
    SoundGroup** p4 = mGroups.ptrs();
    while (p4 != &mGroups.ptrs()[mGroups.mPtrNum]) {
        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)*p4 + mFree.mOffset));
        p4 = &p4[1];
        mFree.mCount++;
    }
}

void nn::fs::initialize()
{
    s32 b10;
    if (sFsUserSession != 0) return;
    s32 v = nn::srv::initialize();
    if (v != 0x8A067F9 && (s32)((u32)v >> 0x1F) != 0) nn::err::throwFatalErr(v, 0x10803C);
    s32 v5 = nn::srv::getServiceHandle(&sFsUserSession, "fs:USER", getStringLength("fs:USER"), 0);
    if ((s32)((u32)v5 >> 0x1F) != 0) nn::err::throwFatalErr(v5, 0x108064);
    nn::fs::initializeSession(sFsUserSession);
    data_00714990 = (s32)data_00714988;
    func_00102120((s32)&data_00714990);
    b10 = (s32)nn::fs::getUserSession();
    s32 v13 = nn::fs::cmdSetPriority(&b10, 0);
    if ((s32)((u32)v13 >> 0x1F) == 0) return;
    nn::err::throwFatalErr(v13, 0x1080AC);
}
