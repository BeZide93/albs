#pragma once

#include "Net/BoxName.hpp"
#include "Net/CecPathType.hpp"
#include "Net/RawMessageId.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class MessageBox; } }

// A game's StreetPass box on the console: what it wants to send and what it has received.
// 0x8bc bytes, as far as is known
class nn::cec::MessageBox
{
public:
    MessageBox(s32 a1); // 003D0ECC
    virtual ~MessageBox(); // 003D0FA4 v00
    virtual s32 openFile(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize); // 00564044 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 readMessageFile(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize); // 003CFFB0 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 writeMessageFile(s32 titleId, u8 isOutbox, nn::cec::MessageId* messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey); // 003D0C84 v20
    virtual s32 deleteFile(s32 titleId, CecPathType pathType, u8 isOutbox, s32 messageId, s32 idSize); // 003D0D14 v24
    virtual s32 setServiceData(s32 titleId, nn::cec::MessageId* data, s32 size, s32 option); // 003D0D98 v28
    virtual s32 getSystemInfo(s32 outInfo, s32 outSize, s32 infoType, s32 param, s32 paramSize); // 005640C4 v2C
    virtual s32 writeFile(s32 buffer, s32 size, s32 titleId, CecPathType pathType, s32 openFlags); // 00563E58 v30
    virtual s32 readFile(s32 buffer, s32 size, s32* outReadSize, s32 titleId, CecPathType pathType, s32 openFlags); // 00563DE0 v34
    s32 readBoxInfo(nn::cec::BoxInfo* outInfo, nn::cec::MessageHeader** outHeaders, s32 a3, s32 isOutbox); // 003CECD4
    s32 writeBoxInfo(s32 isOutbox, nn::cec::BoxInfo* info); // 003CF1FC
    void close(bool isDiscarded); // 003CFDB4
    s32 writeMetaInfo(); // 003D0ACC
    s32 finalize(); // 003D0E10
    s32 readMessage(nn::cec::MessageHeader* buffer, s32 bufferSize, s32 isOutbox, s32 messageId); // 003CF0F4
    s32 readMessage(nn::cec::Message* outMessage, nn::cec::MessageHeader* buffer, s32 bufferSize, s32 isOutbox, s32 messageId); // 003CF1AC
    s32 writeMessage(nn::cec::Message* message, u8 isOutbox, nn::cec::MessageId* outMessageId, bool isInfoWritten); // 003CF2E8
    s32 deleteMessage(u8 isOutbox, nn::cec::MessageId* messageId, bool isInfoWritten); // 003CF8CC
    s32 open(s32 titleId, s32 privateId); // 003CFBC0
    void close(); // 003CFDAC
    s32 readOutboxIndex(); // 003D0040
    s32 create(s32 titleId, s32 privateId, s32 hmacKey, s32 icon, s32 iconSize, s32 title, s32 titleSize, s32 inboxSizeMax, s32 outboxSizeMax, s32 inboxMessageNumMax, s32 outboxMessageNumMax, s32 messageSizeMax); // 003D029C
    s32 remove(); // 003D0710
    s32 getBoxNum(s32 flags); // 003D077C
    s32 setData(CecPathType pathType, u8* data, s32 size); // 003D0874
    s32 readBoxList(); // 003D0988
    s32 writeBoxList(); // 003D0B10
    s32 checkIsAllowed(); // 003D0BA4
    nn::cec::MessageHeader* getMessageHeader(s32 isOutbox, s32 index); // 00563C54
    s32 getMessageSize(s32 isOutbox, s32 index); // 00563D10
    s32 findMessage(s32 isOutbox, nn::cec::MessageId* messageId); // 00563D24
    s32 readMetaInfo(s32 outInfo, s32 titleId); // 00563ED4
    s32 checkEula(); // 00563F64
    bool isOpen(); // 00564034
    s32 getMessageId(nn::cec::MessageId* out, s32 isOutbox, s32 index); // 00563BFC
    s32 writeMessage(nn::cec::Message* message, u8 isOutbox, nn::cec::MessageId* outMessageId); // 003CF2D4
    void deleteMessage(u8 isOutbox, nn::cec::MessageId* messageId); // 003CF8C4

    s32 mTitleId; // 4
    bool mIsInitialized; // 8
    bool mIsEulaCheckSkipped; // 9
    bool mIsInboxInfoCached; // A
    bool mIsOutboxInfoCached; // B
    u8 unkC[0x4];
    u16 mBoxListMagic; // 10
    u8 unk12[0x6];
    s32 mBoxNum; // 18
    nn::cec::BoxName mBoxNames[24]; // 1C
    u16 mMetaInfoMagic; // 19C
    u8 unk19E[0x2];
    s32 mMetaInfoTitleId; // 1A0
    s32 mPrivateId; // 1A4
    u8 mMetaInfoFlags; // 1A8
    u8 unk1A9[0x3];
    u8 mHmacKey[32]; // 1AC
    u8 unk1CC[0x4];
    s32 mLastAccessTime[3]; // 1D0
    u8 unk1DC[0x20];
    nn::cec::BoxInfo mInboxInfo; // 1FC
    nn::cec::MessageHeader* mInboxHeaders[99]; // 21C
    s32 mInboxBuffer; // 3A8
    nn::cec::BoxInfo mOutboxInfo; // 3AC
    nn::cec::MessageHeader* mOutboxHeaders[99]; // 3CC
    s32 mOutboxBuffer; // 558
    u16 mOutboxIndexMagic; // 55C
    u8 unk55E[0x2];
    s32 mOutboxIndexNum; // 560
    nn::cec::RawMessageId mOutboxIndex[99]; // 564
    nn::cec::BoxInfo mCachedInboxInfo; // 87C
    nn::cec::BoxInfo mCachedOutboxInfo; // 89C
};
