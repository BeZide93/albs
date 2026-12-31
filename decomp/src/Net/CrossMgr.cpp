#include "Net/CrossOwnPacket.hpp"

#include "Heap/CrossHeapAllocator.hpp"
#include "Heap/ExpHeap.hpp"
#include "Net/CrossBoxResult.hpp"
#include "Net/CrossIcons.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/CrossThread.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

static CrossHeapAllocator createCecAllocator()
{
    CrossHeapAllocator allocator;
    allocator.mHeap = sead::ExpHeap::tryCreate(0x28000, "CecHeap", NULL, 1, false);
    return allocator;
}

CrossMgr::CrossMgr(ShadowLinkList* list, CrossIcons* icons, bool a3)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mIcons(icons), unk14(a3), mAllocator(createCecAllocator())
{
    mReceived = mReceivedPackets;
    mReceivedNumMax = 20;
    mFirstReceived = 0;
    mReceivedNum = 0;
    mRegisterResult = 1;
    mPacketToSend = NULL;
    mReceiveNumMax = 0;
    mBoxResult = cCrossBoxResult_Ok;
    mHeap = sead::ExpHeap::tryCreate(0x5000, "CrossHeap", NULL, 1, false);
    mThread = new (mHeap, 4) CrossThread(mHeap, this);
}

CrossMgr::~CrossMgr()
{
}

CrossOwnPacket::CrossOwnPacket()
{
    mState = cCrossOwnState_None;
    mPacket.mBits = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    field<s32>(this, 0x34) = 0;
    mPacket.mVersionFlags = 0;
    mPacket.mCrc = 0;
}

CrossBox::CrossBox()
    : mBox(1)
{
    mIsInitialized = false;
}
