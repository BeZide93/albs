#pragma once

#include "Net/CrossBoxResult.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/MessageBox.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Types.hpp"

class CrossBox;
class CrossBoxParam;
class CrossMessageParam;
class CrossOwnPacket;
namespace nn { namespace cec { class Message; } }
namespace nn { namespace fnd { class IAllocator; } }

// Whether this file has a packet of its own in the outbox, and that packet.
// 0x40 bytes, as far as is known
class CrossOwnPacket
{
public:
    CrossOwnPacket(); // 00328938

    CrossOwnState mState; // 0
    u8 unk1[0x3];
    ShadowLinkPacket mPacket; // 4
};

// The game's StreetPass box, with results of its own instead of the system's.
// 0x8c0 bytes, as far as is known
class CrossBox
{
public:
    CrossBox(); // 004C65A0
    void initialize(nn::fnd::IAllocator* allocator); // 004C5D80
    void finalize(); // 004C6478
    CrossBoxResult open(s32 uniqueId, s32 privateId, bool stopsDaemon); // 004C63C4
    void close(); // 004C6454
    CrossBoxResult create(CrossBoxParam* param, bool stopsDaemon); // 004C6494
    CrossBoxResult writeMessage(CrossMessageParam* param, u16 tag, u8 isOutbox); // 004C5F84
    CrossBoxResult readMessage(s32 isOutbox, s32 index, nn::cec::Message* outMessage); // 004C5DA8
    void deleteMessage(s32 tag); // 004C62C4
    s32 findMessage(s32 tag); // 004C6354
    bool remove(); // 004C6584

    nn::cec::MessageBox mBox; // 0
    bool mIsInitialized; // 8BC
    u8 unk8BD[0x3];
};
