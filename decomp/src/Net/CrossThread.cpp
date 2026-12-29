#include "Net/CrossMessageParam.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/CecInitialize.hpp"
#include "Library/Crc32.hpp"
#include "Library/DateTime.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Net/BoxName.hpp"
#include "Net/CrossBoxResult.hpp"
#include "Net/CrossIcons.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnPacket.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/CrossTask.hpp"
#include "Net/CrossThread.hpp"
#include "Net/MessageBox.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/SoundLink.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006DA508;
extern u8 data_006DA530[];
extern u8 data_006F709C[];

// Reads back the packet that this file has in the outbox.
void CrossMgr::load()
{
    s32 body;
    s32 bodySize;
    if (mOwnPacket.mState == cCrossOwnState_Registered) return;
    mBox.initialize((nn::fnd::IAllocator*)&mAllocator);
    sead::CriticalSection* criticalSection = &sGameResourceMgr->mCriticalSection;
    criticalSection->lock();
    CrossBoxResult openResult = mBox.open(0xEC3, 0x1B95A30C, false);
    mBoxResult = openResult;
    if (openResult == cCrossBoxResult_Ok) {
        nn::cec::Message message;
        SaveMgr* sSaveMgr2 = sSaveMgr;
        s32 fileNum = sSaveMgr2->mFileNum;
        CrossBoxResult readResult = mBox.readMessage(1, mBox.findMessage(!sSaveMgr2->mFile->mIsInactive ? sSaveMgr2->mSaveData.mFiles[fileNum].mShadowLinkProgress.mFileId : 0), &message);
        mBoxResult = readResult;
        if (readResult != cCrossBoxResult_Ok) goto L3F;
        message.getBody(&body, &bodySize);
        void* bodyData = (void*)body;
        if (bodyData) {
            s32 size = bodySize;
            if (size == 0x3C) memcpy(&mOwnPacket.mPacket, bodyData, size);
        }
        openResult = cCrossBoxResult_Ok;
    } else if (openResult == cCrossBoxResult_Busy || openResult != cCrossBoxResult_NoBox) {
        goto L3F;
    }
    mOwnPacket.mState = (CrossOwnState)openResult;
    goto L40;
L3F:;
    mOwnPacket.mState = cCrossOwnState_Error;
L40:;
    mBox.close();
    criticalSection->unlock();
    mBox.finalize();
}

// Takes the packets out of the inbox; broken ones are thrown away.
void CrossMgr::receive()
{
    s32 body[3];
    s32 bodySize;
    s32 packet[15];
    s32 messageId[2];
    ((ShadowLinkPacket*)packet)->mBits = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x4) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x8) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0xC) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x10) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x14) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x18) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x1C) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x20) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x24) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x28) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x2C) = 0;
    field<s32>(((ShadowLinkPacket*)packet), 0x30) = 0;
    ((ShadowLinkPacket*)packet)->mVersionFlags = 0;
    ((ShadowLinkPacket*)packet)->mCrc = 0;
    mBox.initialize((nn::fnd::IAllocator*)&mAllocator);
    sead::CriticalSection* criticalSection = &sGameResourceMgr->mCriticalSection;
    criticalSection->lock();
    CrossBoxResult openResult = mBox.open(0xEC3, 0x1B95A30C, false);
    mBoxResult = openResult;
    if (openResult == cCrossBoxResult_Ok) {
        nn::cec::Message message;
        s32 messageNum = mBox.mBox.mInboxInfo.mMessageNum;
        s32 receiveNumMax = mReceiveNumMax;
        s32 i = 0;
        if ((u32)messageNum < (u32)receiveNumMax) receiveNumMax = messageNum;
        if (receiveNumMax > 0) {
            do {
                CrossBoxResult readResult = mBox.readMessage(0, i, &message);
                mBoxResult = readResult;
                if (readResult != cCrossBoxResult_Ok) break;
                message.getBody((s32*)body, &bodySize);
                void* bodyData = (void*)field<s32>(body, 0x0);
                if (bodyData) {
                    s32 size = bodySize;
                    if (size == 0x3C) memcpy(((ShadowLinkPacket*)packet), bodyData, size);
                }
                if (checkShadowLinkPacket(((ShadowLinkPacket*)packet), true) == 0) {
                    s32 receivedNum = mReceivedNum;
                    s32 receivedNumMax = mReceivedNumMax;
                    if (receivedNum < receivedNumMax) {
                        mReceivedNum = receivedNum + 1;
                        ShadowLinkPacket* received = mReceived;
                        s32 slot = receivedNum + mFirstReceived;
                        if (slot >= receivedNumMax) slot -= receivedNumMax;
                        f32 x21 = field<f32>(((ShadowLinkPacket*)packet), 0x4);
                        f32 x22 = field<f32>(((ShadowLinkPacket*)packet), 0x8);
                        f32 x23 = field<f32>(((ShadowLinkPacket*)packet), 0xC);
                        f32 x24 = field<f32>(((ShadowLinkPacket*)packet), 0x10);
                        f32 x25 = field<f32>(((ShadowLinkPacket*)packet), 0x14);
                        f32 x26 = field<f32>(((ShadowLinkPacket*)packet), 0x18);
                        f32 x27 = field<f32>(((ShadowLinkPacket*)packet), 0x1C);
                        ShadowLinkPacket* shadowLinkPacket = &received[slot];
                        (f32&)shadowLinkPacket->mBits = flt(((ShadowLinkPacket*)packet)->mBits);
                        field<f32>(shadowLinkPacket, 0x4) = x21;
                        field<f32>(shadowLinkPacket, 0x8) = x22;
                        field<f32>(shadowLinkPacket, 0xC) = x23;
                        field<f32>(shadowLinkPacket, 0x10) = x24;
                        field<f32>(shadowLinkPacket, 0x14) = x25;
                        field<f32>(shadowLinkPacket, 0x18) = x26;
                        field<f32>(shadowLinkPacket, 0x1C) = x27;
                        f32 x28 = field<f32>(((ShadowLinkPacket*)packet), 0x24);
                        f32 x29 = field<f32>(((ShadowLinkPacket*)packet), 0x28);
                        f32 x30 = field<f32>(((ShadowLinkPacket*)packet), 0x2C);
                        f32 x31 = field<f32>(((ShadowLinkPacket*)packet), 0x30);
                        f32 versionFlags = flt(((ShadowLinkPacket*)packet)->mVersionFlags);
                        f32 crc = flt(((ShadowLinkPacket*)packet)->mCrc);
                        field<f32>(shadowLinkPacket, 0x20) = field<f32>(((ShadowLinkPacket*)packet), 0x20);
                        field<f32>(shadowLinkPacket, 0x24) = x28;
                        field<f32>(shadowLinkPacket, 0x28) = x29;
                        field<f32>(shadowLinkPacket, 0x2C) = x30;
                        field<f32>(shadowLinkPacket, 0x30) = x31;
                        (f32&)shadowLinkPacket->mVersionFlags = versionFlags;
                        (f32&)shadowLinkPacket->mCrc = crc;
                    }
                }
                nn::cec::MessageId bodySize2;
                nn::cec::getMessageId(((nn::cec::MessageId*)messageId), &message, &bodySize2);
                mBox.mBox.deleteMessage(0, &bodySize2, false);
                i++;
            } while (i < receiveNumMax);
        }
    }
    mBox.close();
    criticalSection->unlock();
    mBox.finalize();
}

void CrossMgr::registerPacket()
{
    mBox.initialize((nn::fnd::IAllocator*)&mAllocator);
    sead::CriticalSection* criticalSection = &sGameResourceMgr->mCriticalSection;
    criticalSection->lock();
    CrossBoxResult boxResult = mBox.open(0xEC3, 0x1B95A30C, false);
    mBoxResult = boxResult;
    if (boxResult != cCrossBoxResult_Ok) {
        if (boxResult != cCrossBoxResult_Busy) {
            if (boxResult == cCrossBoxResult_NoBox) {
                if (createBox()) goto L1D;
                boxResult = mBoxResult;
                if (boxResult == cCrossBoxResult_NoBox) {
                    mRegisterResult = 3;
                    mOwnPacket.mState = cCrossOwnState_NoBox;
                    goto L2E;
                }
            }
            if ((u8)boxResult == 6) {
                mRegisterResult = 2;
                goto L2E;
            }
        }
        mRegisterResult = 3;
        goto L2E;
    }
L1D:;
    sendPacket(mPacketToSend, 1);
L2E:;
    mBox.close();
    criticalSection->unlock();
    mBox.finalize();
}

s32 CrossMgr::sendPacket(ShadowLinkPacket* packet, u8 isOutbox)
{
    s32 titleBuffer[32];
    CrossMessageParam param;
    s32 messageText[4];
    s32 title[3];
    field<s32>(title, 0x0) = (s32)data_006F709C;
    field<s32>(messageText, 0xC) = -1;
    field<s32>(title, 0x8) = 64;
    field<s32>(title, 0x4) = (s32)titleBuffer;
    field<u16>(titleBuffer, 0x7E) = 0;
    field<s32>(messageText, 0x0) = 0;
    field<s32>(messageText, 0x4) = 0;
    field<s32>(messageText, 0x8) = 0;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (!sMessageMgr2 || !sMessageMgr2->getMessage((MessageInfo*)messageText, sCrossMessageFileName, sCrossMessageTitleLabel)) {
        ((sead::WBufferedSafeString*)title)->format(L"?");
    } else {
        ((sead::WBufferedSafeString*)title)->format((const char16*)field<s32>(messageText, 0x0));
    }
    param.mBodySize = 0x3C;
    param.mIcon = NULL;
    param.mIconSize = 0;
    param.mTitle = NULL;
    param.mTitleSize = 0;
    param.mUniqueId = 0xEC3;
    param.mBody = packet;
    CrossIcons* icons = mIcons;
    if (icons) icons = (CrossIcons*)icons->mMessageIcon;
    param.mIcon = icons;
    param.mIconSize = 0xC80;
    param.mTitle = (const char16*)titleBuffer;
    param.mTitleSize = 128;
    SaveMgr* sSaveMgr2 = sSaveMgr;
    s32 fileNum = sSaveMgr2->mFileNum;
    CrossBoxResult writeResult = mBox.writeMessage(&param, !sSaveMgr2->mFile->mIsInactive ? sSaveMgr2->mSaveData.mFiles[fileNum].mShadowLinkProgress.mFileId : 0, isOutbox);
    mBoxResult = writeResult;
    if (writeResult != cCrossBoxResult_Ok) {
        mRegisterResult = writeResult == cCrossBoxResult_TooManyBoxes ? 2 : 3;
        return 0;
    }
    memcpy(&mOwnPacket.mPacket, packet, 0x3C);
    mOwnPacket.mState = cCrossOwnState_Registered;
    mRegisterResult = 0;
    return 1;
}

bool CrossMgr::createBox()
{
    s32 titleBuffer[32];
    CrossBoxParam param;
    s32 messageText[4];
    s32 title[3];
    s32 isCreated;
    field<s32>(title, 0x0) = (s32)data_006F709C;
    field<s32>(messageText, 0xC) = -1;
    field<s32>(title, 0x4) = (s32)titleBuffer;
    field<s32>(title, 0x8) = 64;
    field<u16>(titleBuffer, 0x7E) = 0;
    field<s32>(messageText, 0x0) = 0;
    field<s32>(messageText, 0x4) = 0;
    field<s32>(messageText, 0x8) = 0;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (!sMessageMgr2 || !sMessageMgr2->getMessage((MessageInfo*)messageText, sCrossMessageFileName, sCrossBoxTitleLabel)) {
        ((sead::WBufferedSafeString*)title)->format(L"?");
    } else {
        ((sead::WBufferedSafeString*)title)->format((const char16*)field<s32>(messageText, 0x0));
    }
    param.mIcon = NULL;
    param.mIconSize = 0;
    param.mTitle = NULL;
    param.mTitleSize = 0;
    param.mUniqueId = 0xEC3;
    param.mPrivateId = 0x1B95A30C;
    param.mHmacKey = "kldjlasfjoawe020390ejofa93o3jf3";
    CrossIcons* icons = mIcons;
    if (icons) icons = (CrossIcons*)icons->mBoxIcon;
    param.mIcon = icons;
    param.mIconSize = 0x1200;
    param.mTitle = (const char16*)titleBuffer;
    param.mTitleSize = 128;
    CrossBoxResult createResult = mBox.create(&param, false);
    mBoxResult = createResult;
    if (createResult != cCrossBoxResult_Ok) {
        isCreated = 0;
    } else {
        isCreated = 1;
        mOwnPacket.mState = (CrossOwnState)isCreated;
        mOwnPacket.mPacket.mBits = 0;
        field<s32>(this, 0x8E8) = 0;
        field<s32>(this, 0x8EC) = 0;
        field<s32>(this, 0x8F0) = 0;
        field<s32>(this, 0x8F4) = 0;
        field<s32>(this, 0x8F8) = 0;
        field<s32>(this, 0x8FC) = 0;
        field<s32>(this, 0x900) = 0;
        field<s32>(this, 0x904) = 0;
        field<s32>(this, 0x908) = 0;
        field<s32>(this, 0x90C) = 0;
        field<s32>(this, 0x910) = 0;
        field<s32>(this, 0x914) = 0;
        mOwnPacket.mPacket.mVersionFlags = 0;
        mOwnPacket.mPacket.mCrc = 0;
    }
    return isCreated;
}

void CrossThread::calc(s32 message)
{
    SleepMgr* sSleepMgr2 = sSleepMgr;
    if (sSleepMgr2->mState != cSleepState_None) return;
    sSleepMgr2->addBusyThread(this);
    CrossTask task = mTask;
    if (task == cCrossTask_Load) {
        mMgr->load();
    } else if (task == cCrossTask_Receive) {
        mMgr->receive();
    } else if (task == cCrossTask_Register) {
        mMgr->registerPacket();
    }
    sSleepMgr->removeBusyThread(this);
    quit(false);
}

CrossThread::CrossThread(sead::Heap* heap, CrossMgr* mgr)
    : sead::Thread("Cross", heap, 0xB, 1, 0x7FFFFFFF, 0x1000, 32)
{
    mMgr = mgr;
    mTask = cCrossTask_Load;
    unk18 = (s32)data_006DA530;
}

CrossThread::~CrossThread()
{
    s32 state = mState;
    unk18 = (s32)data_006DA530;
    if (state != 0) {
        if (state == 3 || state == 4) {
            sead::Thread::waitDone();
        } else {
            ((void (*)(s32, s32))data_006DA508)((s32)this, 1);
        }
    }
}

void nn::cec::initialize(nn::fnd::IAllocator* allocator)
{
    nn::cec::setAllocator(allocator);
    nn::cec::initialize();
}

s32 nn::cec::Message::setBody(s32 body, s32 size)
{
    nn::cec::Message* self = this;
    s32 id2[2];
    s32 messageId2[2];
    s32 messageId[2];
    if (body == 0) return (s32)(s32)0xE0E10BFD;
    nn::cec::Message* message = self;
    if ((size & 3) != 0) self = (nn::cec::Message*)(s32)0xC8A10BF2;
    if ((size & 3) == 0) {
        self = (nn::cec::Message*)(s32)0xC8E10BE9;
        if ((u32)(size + 0x70) <= 0x19000 && size != 0 && (u32)size <= 0x18000) {
            nn::cec::MessageId id;
            nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), &message->mHeader.mMessageId);
            copyTwoWords((s32*)id2, (s32*)((nn::cec::MessageId*)messageId));
            nn::cec::copyMessageId(((nn::cec::MessageId*)messageId2), &message->mHeader.mMessageId);
            if (message->mIsReceived || !((nn::cec::MessageId*)id2)->isEmpty()) return (s32)(s32)0xC8810BEA;
            s32 headerSize = 0x70;
            message->mBodySize = size;
            message->mBody = body;
            message->mHeader.mBodySize = size;
            s32 exHeaderNum = message->mExHeaderNum;
            if (exHeaderNum != 0) {
                s32 i = 0;
                do {
                    exHeaderNum--;
                    s32 exHeaderSize = message->mExHeaders[i].mSize;
                    i++;
                    headerSize = headerSize + (exHeaderSize + 3 & ~3) + 8;
                } while (exHeaderNum != 0);
            }
            message->mHeader.mMessageSize = message->mBodySize + headerSize + 32;
            message->mHeader.mHeaderSize = headerSize;
            self = NULL;
        }
    }
    return (s32)self;
}

s32 nn::cec::Message::getBody(s32* outBody, s32* outSize)
{
    *outSize = mBodySize;
    if (outBody) *outBody = mBody;
    return mBody;
}

nn::cec::Message::Message()
{
    mExHeaderNum = 0;
    mBody = 0;
    field<s32>(this, 0x144) = 0;
    field<s32>(this, 0x148) = 0;
    field<s32>(this, 0x14C) = 0;
    field<s32>(this, 0x150) = 0;
    field<s32>(this, 0x154) = 0;
    field<s32>(this, 0x158) = 0;
    field<s32>(this, 0x15C) = 0;
    field<s32>(this, 0x160) = 0;
    mHmac = 0;
    mHmacSize = 0;
    clear();
}

void nn::cec::getMessageId(nn::cec::MessageId* out, nn::cec::Message* message, nn::cec::MessageId* out2)
{
    s32 messageId[2];
    if (out2) {
        nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), &message->mHeader.mMessageId);
        copyTwoWords(&out2->mWords[0], (s32*)((nn::cec::MessageId*)messageId));
    }
    nn::cec::copyMessageId(out, &message->mHeader.mMessageId);
}

nn::cec::MessageId* nn::cec::copyMessageId(nn::cec::MessageId* out, nn::cec::MessageId* in)
{
    if (!in) {
        out->clear();
    } else {
        copyTwoWords(&out->mWords[0], &in->mWords[0]);
    }
    return out;
}

void CrossBox::initialize(nn::fnd::IAllocator* allocator)
{
    if (!mIsInitialized) {
        nn::cec::initialize(allocator);
        mIsInitialized = true;
    }
}

CrossBoxResult CrossBox::readMessage(s32 isOutbox, s32 index, nn::cec::Message* outMessage)
{
    s32 buffer[2558];
    s32 messageId[16];
    s32 result;
    s32 messageNum = isOutbox == 0 ? mBox.mInboxInfo.mMessageNum : mBox.mOutboxInfo.mMessageNum;
    if ((u32)messageNum > (u32)index) {
        ((nn::cec::MessageBox*)this)->getMessageSize(isOutbox, index);
        new ((void*)((s32)messageId + 8)) nn::cec::MessageId();
        ((nn::cec::MessageBox*)this)->getMessageId((nn::cec::MessageId*)((s32)messageId + 8), isOutbox, index);
        s32 readResult = ((nn::cec::MessageBox*)this)->readMessage(outMessage, (nn::cec::MessageHeader*)buffer, 0x2800, isOutbox, (s32)messageId + 8);
        if ((readResult & (s32)0x80000000) >= 0) {
            result = 0;
            return (CrossBoxResult)result;
        }
        if (readResult == (s32)(s32)0xC8A10BF0) {
            result = 1;
            return (CrossBoxResult)result;
        }
        if (readResult != (s32)(s32)0xC8810BEA && readResult != (s32)(s32)0xE0E10BFD && readResult != (s32)(s32)0xE0A10BF9 && readResult != (s32)(s32)0xE0A1086C && readResult != (s32)(s32)0xE0A1086D && readResult != (s32)(s32)0xE0810BF8 && readResult != (s32)(s32)0xE0210BEB && readResult != (s32)(s32)0xE0A10BEE && readResult != (s32)(s32)0xE0E10BEE && readResult != (s32)(s32)0xC8610BF3 && readResult != (s32)(s32)0xC8810BEF && readResult != (s32)(s32)0xC8E10BE9 && readResult != (s32)(s32)0xC8E10865 && readResult != (s32)(s32)0xC8E10866 && readResult != (s32)(s32)0xC8E10867 && readResult != (s32)(s32)0xC8E10868 && readResult != (s32)(s32)0xC8E10869 && readResult != (s32)((s32)0xC8E10869 | (u32)(s32)(s32)0xC8E10869 >> 0x1E) && readResult != (s32)(s32)0xC8E1086A && readResult != (s32)(s32)0xE0E10BF6 && readResult != (s32)(s32)0xC8A10BF2 && readResult != (s32)(s32)0xD0A1086E && !nn::fs::isNotFound(readResult)) nn::fs::isMediaNotFound(readResult);
    }
    result = 8;
    return (CrossBoxResult)result;
}

// Replaces the message that has the same tag; when the box is full and there is none, the oldest message makes room.
CrossBoxResult CrossBox::writeMessage(CrossMessageParam* param, u16 tag, u8 isOutbox)
{
    s32 stack[280];
    s32 result;
    s32 messageNum;
    s32 messageNumMax;
    new ((void*)((s32)stack + 0x168)) nn::cec::Message();
    s32 titleId = nn::cec::makeTitleId(param->mUniqueId, 0);
    field<s32>(stack, 0x0) = 3;
    field<s32>(stack, 0x4) = 0xFF;
    field<s32>(stack, 0x8) = 1;
    s32 createResult = ((nn::cec::Message*)((s32)stack + 0x168))->create(titleId, 1, 3, field<s32>(stack, 0x0), field<s32>(stack, 0x4), field<s32>(stack, 0x8));
    if ((createResult & (s32)0x80000000) >= 0 && (((nn::cec::Message*)((s32)stack + 0x168))->setBody((s32)param->mBody, param->mBodySize) & (s32)0x80000000) >= 0 && (((nn::cec::Message*)((s32)stack + 0x168))->setExHeader(2, param->mIconSize, (s32)param->mIcon) & (s32)0x80000000) >= 0 && (((nn::cec::Message*)((s32)stack + 0x168))->setExHeader(4, param->mTitleSize, (s32)param->mTitle) & (s32)0x80000000) >= 0) {
        field<u16>(stack, 0x1D6) = tag;
        s32 bodySize = param->mBodySize;
        if ((bodySize & 3) != 0) param->mBodySize = bodySize + 3 & ~3;
        if (isOutbox == 0) {
            messageNum = mBox.mInboxInfo.mMessageNum;
            messageNumMax = mBox.mInboxInfo.mMessageNumMax;
        } else {
            messageNum = mBox.mOutboxInfo.mMessageNum;
            messageNumMax = mBox.mOutboxInfo.mMessageNumMax;
        }
        s32 isReplaced = 0;
        s32 isFull = (u32)messageNumMax > (u32)messageNum ? isReplaced : 1;
        s32 v7 = messageNum;
        s32 v8 = 0;
        s32 i = 0;
        if ((u32)v7 > (u32)v8) {
            for (;;) {
                new (stack) nn::cec::Message();
                CrossBoxResult readResult = readMessage(isOutbox, i, (nn::cec::Message*)stack);
                if (readResult == cCrossBoxResult_Ok && field<u16>(stack, 0x6E) == tag) break;
                i++;
                v7 = i;
                v8 = messageNum;
                if ((u32)v7 >= (u32)v8) goto L5D;
            }
            new ((void*)((s32)stack + 0x2D0)) nn::cec::MessageId();
            nn::cec::getMessageId((nn::cec::MessageId*)((s32)stack + 0x2D8), (nn::cec::Message*)stack, (nn::cec::MessageId*)((s32)stack + 0x2D0));
            ((nn::cec::MessageBox*)this)->deleteMessage(isOutbox, (nn::cec::MessageId*)((s32)stack + 0x2D0));
            isReplaced = 1;
        }
    L5D:;
        if ((isFull & ~isReplaced) != 0) {
            new ((void*)((s32)stack + 0x2D0)) nn::cec::Message();
            s32 messageNum2 = isOutbox == 0 ? mBox.mInboxInfo.mMessageNum : mBox.mOutboxInfo.mMessageNum;
            s32 oldestTimeLow = (s32&)sDateTime2189;
            s32 oldestTimeHigh = data_00714984;
            s32 oldest = 0;
            s32 j = oldest;
            if (messageNum2 != 0) {
                do {
                    new (stack) nn::cec::Message();
                    CrossBoxResult readResult2 = readMessage(isOutbox, j, (nn::cec::Message*)stack);
                    if (readResult2 == cCrossBoxResult_Ok) {
                        copy<3>((void*)((s32)stack + 0x448), (void*)((s32)stack + 0x60));
                        nn::cec::toTime((s64*)((s32)stack + 0x438), (nn::cec::DateTime*)((s32)stack + 0x448));
                        s32 timeLow = field<s32>(stack, 0x438);
                        s32 timeHigh = field<s32>(stack, 0x43C);
                        if (timeHigh - oldestTimeHigh - (((u32)timeLow >= (u32)oldestTimeLow) ^ 1) < 0) {
                            oldest = j;
                            oldestTimeLow = timeLow;
                            oldestTimeHigh = timeHigh;
                        }
                    }
                    j++;
                } while ((u32)j < (u32)messageNum2);
            }
            CrossBoxResult oldestReadResult = readMessage(isOutbox, oldest, (nn::cec::Message*)((s32)stack + 0x2D0));
            if (oldestReadResult == cCrossBoxResult_Ok) {
                new (stack) nn::cec::MessageId();
                nn::cec::getMessageId((nn::cec::MessageId*)((s32)stack + 8), (nn::cec::Message*)((s32)stack + 0x2D0), (nn::cec::MessageId*)stack);
                ((nn::cec::MessageBox*)this)->deleteMessage(isOutbox, (nn::cec::MessageId*)stack);
            }
        }
        new ((void*)((s32)stack + 0x440)) nn::cec::MessageId();
        s32 writeResult = ((nn::cec::MessageBox*)this)->writeMessage((nn::cec::Message*)((s32)stack + 0x168), isOutbox, (nn::cec::MessageId*)((s32)stack + 0x440));
        if ((writeResult & (s32)0x80000000) >= 0) {
            result = 0;
            return (CrossBoxResult)result;
        }
        if (writeResult == (s32)(s32)0xE0A1086C) {
            result = 9;
            return (CrossBoxResult)result;
        }
        if (writeResult == (s32)(s32)0xE0A1086D) {
            result = 0xA;
            return (CrossBoxResult)result;
        }
        if (writeResult != (s32)(s32)0xC8810BEA) {
            if (writeResult == (s32)(s32)0xC8E10865 || writeResult == (s32)(s32)0xC8E10866) {
                result = 0xB;
                return (CrossBoxResult)result;
            }
            if (writeResult == (s32)(s32)0xC8A10BF0) {
                result = 1;
                return (CrossBoxResult)result;
            }
            if (writeResult != (s32)(s32)0xC8E10869 && writeResult != (s32)(s32)0xC8810BEF) {
            }
        }
    }
    result = 0xC;
    return (CrossBoxResult)result;
}

void CrossBox::deleteMessage(s32 tag)
{
    s32 messageIdCopy[3];
    s32 messageNum = mBox.mOutboxInfo.mMessageNum;
    for (s32 i = 0; (u32)i < (u32)messageNum; i++) {
        nn::cec::Message message;
        if (readMessage(1, i, &message) == cCrossBoxResult_Ok && message.mHeader.mTag == tag) {
            nn::cec::MessageId messageId;
            nn::cec::getMessageId(((nn::cec::MessageId*)messageIdCopy), &message, &messageId);
            ((nn::cec::MessageBox*)this)->deleteMessage(1, &messageId);
            break;
        }
    }
}

// The place of the outgoing message with this tag, or -1.
s32 CrossBox::findMessage(s32 tag)
{
    s32 messageNum = mBox.mOutboxInfo.mMessageNum;
    s32 i = 0;
    if (messageNum != 0) {
        for (;;) {
            nn::cec::Message message;
            if (readMessage(1, i, &message) == cCrossBoxResult_Ok && message.mHeader.mTag == tag) break;
            i++;
            if ((u32)i >= (u32)messageNum) return -1;
        }
        return i;
    }
    return -1;
}

CrossBoxResult CrossBox::open(s32 uniqueId, s32 privateId, bool stopsDaemon)
{
    if (stopsDaemon) nn::cec::stopDaemon(false, false);
    s32 openResult = ((nn::cec::MessageBox*)this)->open(nn::cec::makeTitleId(uniqueId, 0), privateId);
    return (CrossBoxResult)((openResult & (s32)0x80000000) >= 0 ? 0 : (openResult == (s32)(s32)0xC8810BEF ? 2 : (openResult == (s32)(s32)0xC8810BEA ? 3 : (openResult == (s32)(s32)0xC8A10BF0 ? 1 : 4))));
}

void CrossBox::close()
{
    if (!((nn::cec::MessageBox*)this)->isOpen()) return;
    ((nn::cec::MessageBox*)this)->close();
}

void CrossBox::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    nn::cec::finalize();
}

CrossBoxResult CrossBox::create(CrossBoxParam* param, bool stopsDaemon)
{
    s32 result;
    if (stopsDaemon) nn::cec::stopDaemon(false, false);
    s32 titleId = nn::cec::makeTitleId(param->mUniqueId, 0);
    s32 createResult = ((nn::cec::MessageBox*)this)->create(titleId, param->mPrivateId, (s32)param->mHmacKey, (s32)param->mIcon, param->mIconSize, (s32)param->mTitle, param->mTitleSize, 0xFC400, 0x3C00, 0x14, 3, 0x19000);
    if ((createResult & (s32)0x80000000) >= 0) {
        result = 0;
    } else if (createResult == (s32)(s32)0xC8E10868) {
        result = 5;
    } else if (createResult == (s32)(s32)0xC8E10867) {
        result = 6;
    } else if (createResult == (s32)(s32)0xC8A10BF0) {
        result = 1;
    } else {
        if (createResult != (s32)(s32)0xE0E10BFD && createResult != (s32)(s32)0xC8E10BE9) {
        }
        result = 7;
    }
    return (CrossBoxResult)result;
}

s32 checkShadowLinkPacket(ShadowLinkPacket* packet, bool checksNames)
{
    if ((u16)packet->mVersionFlags == 3) {
        s32 crc = calcCrc32(packet, 0x38, -1);
        if (crc == packet->mCrc) return checkShadowLinkProfile((ShadowLinkSaveData*)packet, checksNames);
    }
    return 1;
}

s32 nn::cec::MessageBox::getMessageId(nn::cec::MessageId* out, s32 isOutbox, s32 index)
{
    s32 messageId[2];
    s32 result;
    nn::cec::MessageHeader* messageHeader = getMessageHeader(isOutbox, index);
    if (!messageHeader || (s32)messageHeader == -0x20) {
        result = (s32)(s32)0xC8810BEF;
    } else {
        if (out) {
            nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), &messageHeader->mMessageId);
            copyTwoWords(&out->mWords[0], (s32*)((nn::cec::MessageId*)messageId));
        }
        result = 0;
    }
    return result;
}

bool nn::fs::isNotFound(s32 result)
{
    return (s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) >= 0x64 && (result & 0x3FF) <= 0xB3 ? 1 : 0;
}

bool nn::fs::isMediaNotFound(s32 result)
{
    return (s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) >= 0x82 && (result & 0x3FF) <= 0xB3 ? 1 : 0;
}
