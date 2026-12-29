#pragma once

#include "Heap/CrossHeapAllocator.hpp"
#include "Net/CrossBoxResult.hpp"
#include "Net/CrossOwnPacket.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class CrossIcons;
class CrossThread;
class ShadowLinkList;
namespace sead { class Heap; }

// Sends and receives the StreetPass messages in a thread of its own.
// 0xdf8 bytes
class CrossMgr : public sead::IDisposer
{
public:
    CrossMgr(ShadowLinkList* list, CrossIcons* icons, bool a3); // 00152B6C
    ~CrossMgr(); // 00152CB4
    void requestRegister(ShadowLinkPacket* packet); // 001522C0
    void requestReceive(s32 maxNum); // 0015212C
    void requestLoad(); // 00152360
    bool isIdle(); // 005215DC
    bool isRegistered(); // 00521610
    void load(); // 00152444
    void receive(); // 001525B8
    void registerPacket(); // 00152798
    bool createBox(); // 00152A08
    void deletePacket(s32 fileId); // 001520CC
    void removeBox(); // 00152220
    s32 sendPacket(ShadowLinkPacket* packet, u8 isOutbox); // 0015287C

    CrossIcons* mIcons; // 10
    u8 unk14; // 14
    u8 unk15[0x3];
    CrossHeapAllocator mAllocator; // 18
    CrossBox mBox; // 20
    CrossOwnPacket mOwnPacket; // 8E0
    ShadowLinkPacket* mReceived; // 920
    s32 mReceivedNumMax; // 924
    s32 mFirstReceived; // 928
    s32 mReceivedNum; // 92C
    ShadowLinkPacket mReceivedPackets[20]; // 930
    u8 mRegisterResult; // DE0
    u8 unkDE1[0x3];
    ShadowLinkPacket* mPacketToSend; // DE4
    s32 mReceiveNumMax; // DE8
    CrossBoxResult mBoxResult; // DEC
    u8 unkDED[0x3];
    sead::Heap* mHeap; // DF0
    CrossThread* mThread; // DF4
};
