#pragma once

#include "Library/DateTime.hpp"
#include "Net/CecCommand.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0010BAF0_18;
struct S_0010BAF0_208;
struct S_0010BAF0_228;
struct S_0010BAF0_230;
struct S_0010BAF0_234;
struct S_0010BAF0_23C;
struct S_0010BAF0_248;
struct S_0010BAF0_25C;
struct S_0010BAF0_25C_C;
struct S_0010BAF0_B4;
struct S_003CECD4;
struct S_003CF0F4__0;
struct S_003D029C_0;
struct S_003D0B10;
struct S_003D0B10_0;
struct S_003D0FC8_0;
struct S_003D112C;
struct S_00563D10;
struct S_00564148__;
struct S_005641C4_;
namespace nn { namespace cec { class BoxInfo; } }
namespace nn { namespace cec { class BoxName; } }
namespace nn { namespace cec { class Message; } }
namespace nn { namespace cec { class MessageExHeader; } }
namespace nn { namespace cec { class MessageHeader; } }
namespace nn { namespace cec { class MessageId; } }
namespace nn { namespace fnd { class DateTimeParameters; } }
namespace nn { namespace fnd { class ExpHeap; } }
namespace nn { namespace fnd { class IAllocator; } }
namespace nn { namespace os { class CriticalSection; } }

// 0x30 bytes, as far as is known
struct S_0010BAF0_248
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x1c];
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0010BAF0_18
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_0010BAF0_234
{
    u8 unk0[0x7];
    u8 unk7; // 7
    u8 unk8[0x20];
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_0010BAF0_23C
{
    u16 unk0; // 0
    u8 unk2[0x6];
};

// 0x4 bytes, as far as is known
struct S_0010BAF0_208
{
    u8 unk0[0x4];
};

// 0x1286c bytes, as far as is known
struct S_0010BAF0_25C
{
    u8 unk0[0xc];
    S_0010BAF0_25C_C* unkC; // C
    S_0010BAF0_248* unk10; // 10
    u8 unk14[0x80];
    s32 unk94; // 94
    u8 unk98[0x127d0];
    s32 unk12868; // 12868
};

// 0x4 bytes, as far as is known
struct S_003CECD4
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_003CF0F4__0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x2c bytes, as far as is known
struct S_003D029C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x18];
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_003D0B10
{
    S_003D0B10_0* unk0; // 0
    s32 unk4; // 4
};

// 0x38 bytes, as far as is known
struct S_003D0B10_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
    s32 unk34; // 34
};

// The box's title id in hexadecimal.
// 0x10 bytes, as far as is known
class nn::cec::BoxName
{
public:
    s32 parseTitleId(); // 003D1048

    char mCharacters[16]; // 0
};

// Eight characters that are different for each message.
// 0x8 bytes, as far as is known
class nn::cec::MessageId
{
public:
    MessageId(nn::cec::MessageId* other); // 003D22F4
    MessageId(); // 003D231C
    bool isEmpty(); // 0056427C
    bool equals(s32 other); // 005642B8
    void clear(); // 0058FB28

    s32 mWords[2]; // 0
};

// 0x70 bytes, as far as is known
class nn::cec::MessageHeader
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mMessageSize; // 4
    s32 mHeaderSize; // 8
    s32 mBodySize; // C
    s32 mTitleId; // 10
    s32 mTitleId2; // 14
    s32 mBatchId; // 18
    u8 unk1C[0x4];
    nn::cec::MessageId mMessageId; // 20
    s32 mVersion; // 28
    nn::cec::MessageId mMessageId2; // 2C
    u8 mTypeFlag; // 34
    u8 mSendMode; // 35
    bool mIsUnopened; // 36
    bool mIsNew; // 37
    u8 unk38[0x28];
    nn::cec::DateTime mCreateDate; // 60
    u8 mSendCount; // 6C
    u8 mPropagationCount; // 6D
    u16 mTag; // 6E
};

// 0xc bytes, as far as is known
class nn::cec::MessageExHeader
{
public:
    s32 mType; // 0
    s32 mSize; // 4
    s32 mData; // 8
};

// One StreetPass message: header, up to 16 extra headers and the body.
// 0x168 bytes, as far as is known
class nn::cec::Message
{
public:
    Message(); // 003D2210
    void copyHeaderTo(nn::cec::MessageHeader* outHeader); // 0011638C
    s32 create(s32 titleId, s32 batchId, u8 typeFlag, u8 sendMode, u8 sendCount, u8 propagationCount); // 003D1CE4
    s32 setExHeader(s32 type, s32 size, s32 data); // 003D1D58
    s32 setExHeaderData(s32 type, s32 size, s32 data); // 003D2158
    s32 readFrom(nn::cec::MessageHeader* buffer, s32 size); // 003D1E48
    void clear(); // 003D20D8
    s32 getExHeader(s32 type, s32* outSize, s32* outData); // 00564148
    s32 writeTo(nn::cec::MessageHeader* buffer); // 005641C4
    s32 setBody(s32 body, s32 size); // 003D1FB4
    s32 getBody(s32* outBody, s32* outSize); // 003D213C

    nn::cec::MessageHeader mHeader; // 0
    nn::cec::MessageExHeader mExHeaders[16]; // 70
    s8 mExHeaderNum; // 130
    bool mIsReceived; // 131
    u8 unk132[0x2];
    s32 mBodySize; // 134
    s32 mBody; // 138
    s32 mHmac; // 13C
    s32 mHmacSize; // 140
    u8 unk144[0x24];
};

// 0x8 bytes, as far as is known
struct S_003D0FC8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00564148__
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::fnd::DateTimeParameters
{
public:
    s32 mYear; // 0
    s8 mMonth; // 4
    s8 mDay; // 5
    s8 mWeekday; // 6
    s8 mHour; // 7
    s8 mMinute; // 8
    s8 mSecond; // 9
    s16 mMilliSecond; // A
};

// 0x7c bytes, as far as is known
struct S_005641C4_
{
    u8 unk0[0x70];
    nn::fnd::DateTimeParameters unk70; // 70
};

// 0x4 bytes, as far as is known
struct S_0010BAF0_230
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0010BAF0_228
{
    u16 unk0; // 0
    u8 unk2[0x6];
};

// 0x20 bytes, as far as is known
struct S_0010BAF0_25C_C
{
    u8 unk0[0x6];
    u8 unk6; // 6
    u8 unk7[0x11];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0010BAF0_B4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class nn::fnd::IAllocator
{
public:
    virtual void* allocate(u32 size, s32 alignment) = 0; // v00
    virtual void free(void* memory) = 0; // v04

};

// 0x8 bytes, as far as is known
struct S_00563D10
{
    u8 unk0[0x4];
    S_00563D10* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003D112C
{
    s32 unk0; // 0
};

// The head of an inbox or outbox file; the headers of its messages follow.
// 0x20 bytes, as far as is known
class nn::cec::BoxInfo
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mInfoSize; // 4
    s32 mBoxSizeMax; // 8
    s32 mBoxSize; // C
    s32 mMessageNumMax; // 10
    s32 mMessageNum; // 14
    s32 mBatchNumMax; // 18
    s32 mMessageSizeMax; // 1C
};

namespace nn { namespace ndm { s32 cmdSuspendDaemons(s32 mask); } } // 0010478C
s32* copyTwoWordsTo(s32* in, s32* out); // 0010BAF0
void copyTwoWords(s32* out, s32* in); // 0010BB00
namespace nn { namespace svc { s32 closeHandle(s32 handle); } } // 00115ED4
namespace nn { namespace fs { bool isInitialized(); } } // 003C7B94
namespace nn { namespace cec { s32 stopDaemon(bool isForced, bool isAsync); } } // 003CE91C
namespace nn { namespace cec { bool isInitialized(); } } // 003CEACC
namespace nn { namespace cec { s32 startDaemon(bool isFilterReset); } } // 003CEAF8
namespace nn { namespace cec { s32 makeTitleId(s32 uniqueId, s32 variation); } } // 003CEBD8
namespace nn { namespace cec { s32 suspendDaemon(); } } // 003CEBE4
namespace nn { namespace cec { s32 finalize(); } } // 003CEC70
namespace nn { namespace cec { void setAllocator(nn::fnd::IAllocator* allocator); } } // 003D0FC8
s32 func_003D0FD8(); // 003D0FD8
namespace nn { namespace cec { void finalizeHeap(s32 a0, u8 a1); } } // 003D0FE8
namespace nn { namespace cec { s32 ipcReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize); } } // 003D10C4
namespace nn { namespace cec { s32 ipcGetState(s32* outState); } } // 003D112C
namespace nn { namespace cec { s32 ipcOpenAndRead(s32 buffer, s32 bufferSize, s32 outReadSize, s32 titleId, s32 pathType, s32 openFlags); } } // 003D1168
namespace nn { namespace cec { s32 ipcOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags); } } // 003D11D0
namespace nn { namespace cec { s32 disconnect(); } } // 003D121C
namespace nn { namespace cec { s32 waitForConnection(); } } // 003D1240
namespace nn { namespace cec { s32 connect(); } } // 003D127C
namespace nn { namespace cec { s32 ipcWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey); } } // 003D12B8
namespace nn { namespace cec { s32 ipcGetChangeStateEvent(s32* outEvent); } } // 003D1320
namespace nn { namespace cec { s32 cmdReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize); } } // 003D135C
namespace nn { namespace cec { s32 cmdGetState(s32* outState); } } // 003D13DC
namespace nn { namespace cec { s32 cmdOpenAndRead(s32 buffer, s32 bufferSize, s32* outReadSize, s32 titleId, s32 pathType, s32 openFlags); } } // 003D1418
namespace nn { namespace cec { s32 cmdOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags); } } // 003D1488
namespace nn { namespace cec { s32 cmdWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey); } } // 003D14E0
namespace nn { namespace cec { s32 cmdGetChangeStateEvent(s32* outEvent); } } // 003D1560
namespace nn { namespace cec { s32 cmdOpen(s32 titleId, s32 pathType, s32 openFlags, s32* outSize); } } // 003D159C
namespace nn { namespace cec { s32 cmdStop(CecCommand command); } } // 003D15EC
namespace nn { namespace cec { s32 cmdStart(CecCommand command); } } // 003D1624
namespace nn { namespace cec { s32 cmdDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize); } } // 003D165C
namespace nn { namespace cec { s32 cmdSetData(s32 titleId, s32 data, s32 size, s32 option); } } // 003D16B8
namespace nn { namespace cec { s32 cmdReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize); } } // 003D1700
namespace nn { namespace cec { s32 ipcOpen(s32 titleId, s32 pathType, s32 openFlags, s32 outSize); } } // 003D175C
namespace nn { namespace cec { s32 ipcStop(CecCommand command); } } // 003D1798
namespace nn { namespace cec { s32 ipcStart(CecCommand command); } } // 003D17D4
namespace nn { namespace cec { s32 cmdSystemReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize); } } // 003D1810
namespace nn { namespace cec { s32 cmdSystemGetState(s32* outState); } } // 003D1890
namespace nn { namespace cec { s32 cmdSystemOpenAndRead(s32 buffer, s32 bufferSize, s32* outReadSize, s32 titleId, s32 pathType, s32 openFlags); } } // 003D18CC
namespace nn { namespace cec { s32 cmdSystemOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags); } } // 003D193C
namespace nn { namespace cec { s32 cmdSystemWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey); } } // 003D1994
namespace nn { namespace cec { s32 cmdSystemGetChangeStateEvent(s32* outEvent); } } // 003D1A14
namespace nn { namespace cec { s32 cmdSystemOpen(s32 titleId, s32 pathType, s32 openFlags, s32* outSize); } } // 003D1A50
namespace nn { namespace cec { s32 cmdSystemStop(CecCommand command); } } // 003D1AA0
namespace nn { namespace cec { s32 cmdSystemStart(CecCommand command); } } // 003D1AD8
namespace nn { namespace cec { s32 cmdSystemDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize); } } // 003D1B10
namespace nn { namespace cec { s32 cmdSystemSetData(s32 titleId, s32 data, s32 size, s32 option); } } // 003D1B6C
namespace nn { namespace cec { s32 cmdSystemReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize); } } // 003D1BB4
namespace nn { namespace cec { s32 ipcDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize); } } // 003D1C10
namespace nn { namespace cec { s32 ipcSetData(s32 titleId, s32 data, s32 size, s32 option); } } // 003D1C5C
namespace nn { namespace cec { s32 ipcReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize); } } // 003D1C98
namespace nn { namespace cec { void free(s32 buffer); } } // 003D225C
namespace nn { namespace cec { void* allocate(s32 size, s32 alignment); } } // 003D2330
namespace nn { namespace ndm { s32 cmdResumeDaemons(s32 mask); } } // 003D56B8
namespace nn { namespace ndm { s32 resume(s32 daemon); } } // 003D56F0
namespace nn { namespace ndm { s32 suspend(s32 daemon); } } // 003D5710
namespace nn { namespace ndm { s32 finalize(); } } // 003D5730

extern bool sIsCecInitialized;
extern bool sIsCecNdmInitialized;
extern s32 sFsUserSession;
extern s32 sNdmUserCount;
extern s32 sCecSession;
extern s32 sCecSystemSession;
extern s32 sNdmSession;
extern nn::os::CriticalSection sCecDaemonLock;
extern nn::os::CriticalSection sCecBoxLock;
extern nn::os::CriticalSection sCecBufferLock;
extern nn::fnd::ExpHeap sCecHeap;
extern s32 data_007A0338;
