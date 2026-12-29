#pragma once

#include "Types.hpp"

class Actor;
class ActorBase;
class ActorTable;
class DoorBase;
struct S_0052FBDC;
struct S_0052FBDC_4;
struct S_0052FC3C__4;
struct S_0052FCA4;
struct S_0052FCA4_0;
struct S_0052FD14_4;
struct S_0052FD14_4_0;
struct S_0052FD7C_4;
struct S_0052FD7C_4_0;
namespace sead { class Heap; }

// 0x10 bytes, as far as is known
struct S_0052FBDC
{
    u8 unk0[0x4];
    S_0052FBDC_4* unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// All actors by number. An actor's id has its place here in the upper 10 bits and a serial number below.
// 0x18 bytes, as far as is known
class ActorTable
{
public:
    ActorTable(sead::Heap* heap, s32 capacity); // 001E5A50
    ~ActorTable(); // 001E5B00
    void forEach(void* func, void* arg); // 0052FD7C
    void add(ActorBase* actor); // 001E5884
    void remove(ActorBase* actor); // 001E5810
    Actor* findById(s32 id); // 0052FBA0
    ActorBase* findByPlacementId(s32 placementId, s32 skipCount); // 0052FBDC
    ActorBase* findByPlacementId(s32 placementId, s32 roomParity, s32 skipCount); // 0052FC3C
    s32 countIf(void* filter); // 0052FD14
    ActorBase** findNextIf(void* filter, ActorBase** start); // 0052FCA4

    s32 mCapacity; // 0
    ActorBase** mActors; // 4
    s32 mFreeIndex; // 8
    ActorBase** mEnd; // C
    s32 mSerial; // 10
    bool mIsSerialReused; // 14
    u8 unk15[0x3];
};

// 0x4 bytes, as far as is known
struct S_0052FBDC_4
{
    DoorBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0052FC3C__4
{
    ActorBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0052FCA4
{
    S_0052FCA4_0* unk0; // 0
};

// 0x2d8 bytes, as far as is known
struct S_0052FCA4_0
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
};

// 0x4 bytes, as far as is known
struct S_0052FD14_4
{
    S_0052FD14_4_0* unk0; // 0
};

// 0x2d8 bytes, as far as is known
struct S_0052FD14_4_0
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
};

// 0x4 bytes, as far as is known
struct S_0052FD7C_4
{
    S_0052FD7C_4_0* unk0; // 0
};

// 0x2d8 bytes, as far as is known
struct S_0052FD7C_4_0
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
};
