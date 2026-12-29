#include "Library/OsConfigDsp.hpp"

#include "Library/DateTime.hpp"
#include "Library/FatalError.hpp"
#include "Library/OsHandleObjects.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_006BDFFC;
extern const char* data_006BE000;
extern s32 data_006BE004;
extern const char* data_006BE008;
extern s32 sCfgInitCount;
extern bool sIsCfgSystemOpen;
extern s32 sCfgSystemCount;
extern u8 data_00725830;

void nn::os::initializeSimpleLock(s32* lock)
{
    s32 v2;
    do {
        s32 v = ldrex((s32)lock);
        v2 = strex(1, (s32)lock);
    } while (v2 != 0);
}

void nn::os::SharedMemoryBlock::attachAndMap(s32 handle, s32 size, bool isReadOnly)
{
    mHandle = handle;
    map((u32)(size + 0xFFF) >> 0xC << 0xC, isReadOnly);
}

s32 nn::os::SharedMemoryBlock::map(s32 size, bool isReadOnly)
{
    s32 v;
    s32 v4;
    if (mAddress != 0) {
        v = 0x8A01BF9;
    } else if (size << 0x14 != 0) {
        v = (s32)(s32)0xE0E01BF2;
    } else {
        s32 v3 = sSharedMemorySpace.allocate(this, size, 0x1000);
        if (v3 == 0) {
            v = (s32)(s32)0xD8601837;
        } else {
            mIsReadOnly = isReadOnly;
            v = ::svc<0x1f, 0xf>(v4, mHandle, v3, isReadOnly ? 1 : 3, 0x10000000);
            if ((s32)((u32)v >> 0x1F) == 0) mIsMapped = true;
        }
    }
    return v;
}

s32 nn::os::SharedMemoryBlock::close()
{
    s32 v2;
    s32 v7;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 address = mAddress;
        if (address != 0) {
            if (!mIsMapped) {
                mAddress = 0;
                mSize = 0;
            } else {
                s32 v = ::svc<0x20, 0x3>(v2, handle, address);
                if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
                sSharedMemorySpace.free(this);
            }
        }
        handle = mHandle;
        if (handle != 0) {
            handle = ::svc<0x23, 0x1>(v7, handle);
            mHandle = 0;
        }
    }
    return handle;
}

s32 nn::os::AddressSpaceManager::allocate(nn::os::SharedMemoryBlock* block, s32 size, s32 gap)
{
    s32 begin;
    mLock.enter();
    nn::os::SharedMemoryBlock* blocks = mBlocks;
    nn::os::SharedMemoryBlock* sharedMemoryBlock = NULL;
    if (blocks) {
        nn::os::SharedMemoryBlock* prev = blocks->mPrev;
        s32 end = mEnd;
        if (!prev) goto L4C;
        for (;;) {
            s32 address = prev->mAddress;
            if ((u32)(size + gap) <= (u32)(end - (prev->mSize + address))) break;
            end = address - gap;
            if (blocks == prev) goto L20;
            prev = prev->mPrev;
            if (!prev) goto L4C;
        }
        sharedMemoryBlock = prev;
    }
L20:;
    if (sharedMemoryBlock) {
        begin = sharedMemoryBlock->mAddress + sharedMemoryBlock->mSize + gap;
        nn::os::SharedMemoryBlock* sharedMemoryBlock2 = blocks ? blocks->mPrev : NULL;
        nn::os::SharedMemoryBlock* sharedMemoryBlock3 = sharedMemoryBlock;
        if (sharedMemoryBlock2 != sharedMemoryBlock) {
            nn::os::SharedMemoryBlock* next = sharedMemoryBlock3->mNext;
            if (next) {
                if (blocks != next) {
                    block->mNext = next;
                    next->mPrev->mNext = block;
                    block->mPrev = next->mPrev;
                    next->mPrev = block;
                    goto L67;
                }
                if (!blocks) {
                    block->mNext = block;
                    block->mPrev = block;
                } else {
                    block->mNext = blocks;
                    blocks->mPrev->mNext = block;
                    block->mPrev = blocks->mPrev;
                    blocks->mPrev = block;
                }
                mBlocks = block;
                goto L67;
            }
        }
        if (!blocks) goto L64;
        block->mNext = blocks;
        blocks->mPrev->mNext = block;
        block->mPrev = blocks->mPrev;
        blocks->mPrev = block;
        goto L67;
    }
L4C:;
    begin = mBegin;
    if (!blocks) {
        if ((u32)mEnd >= (u32)(begin + size)) goto L64;
    } else if ((u32)(begin + size + gap) <= (u32)blocks->mAddress) {
        block->mNext = blocks;
        blocks->mPrev->mNext = block;
        block->mPrev = blocks->mPrev;
        blocks->mPrev = block;
        mBlocks = block;
        goto L67;
    }
    mLock.leave();
    return 0;
L64:;
    block->mNext = block;
    block->mPrev = block;
    mBlocks = block;
L67:;
    block->mAddress = begin;
    block->mSize = size;
    mLock.leave();
    return begin;
}

void nn::cfg::finalizeSystemService(s32 a0, const char* a1, s32 a2)
{
    s32 sCfgSystemCount2 = sCfgSystemCount;
    if (sCfgSystemCount2 > 0) {
        sCfgSystemCount2--;
        sCfgSystemCount = sCfgSystemCount2;
    }
    if (sCfgSystemCount2 != 0) return;
    if (!sIsCfgSystemOpen) return;
    sIsCfgSystemOpen = false;
    if ((nn::cfg::closeSession(&sCfgSystemSession, 0, a2) & (s32)0x80000000) >= 0) sCfgSession = data_006BE004;
}

void nn::cfg::finalizeInitService(s32 a0, const char* a1, s32 a2)
{
    s32 sCfgInitCount2 = sCfgInitCount;
    if (sCfgInitCount2 > 0) {
        sCfgInitCount2--;
        sCfgInitCount = sCfgInitCount2;
    }
    if (sCfgInitCount2 != 0) return;
    if ((nn::cfg::closeSession(&sCfgInitSession, sCfgInitCount2, a2) & (s32)0x80000000) >= 0) {
        s32 v2 = data_006BDFFC;
        sCfgSession = v2;
        sCfgSystemSession = v2;
    }
}

s32 nn::cfg::initializeSystemService()
{
    s32 v;
    if (sCfgSystemCount == 0) {
        v = nn::cfg::openSession(&sCfgSystemSession, data_006BE008);
        if ((v & (s32)0x80000000) < 0) {
            if (v == (s32)(s32)0xD92103FB) return v;
        } else {
            sIsCfgSystemOpen = true;
            sCfgSession = sCfgSystemSession;
        }
    }
    sCfgSystemCount++;
    v = 0;
    return v;
}

s32 nn::cfg::initializeInitService()
{
    s32 v;
    if (sCfgInitCount == 0) {
        v = nn::cfg::openSession(&sCfgInitSession, data_006BE000);
        if ((v & (s32)0x80000000) < 0) {
            if (v == (s32)(s32)0xD92103FB) return v;
        } else {
            s32 sCfgInitSession2 = sCfgInitSession;
            sCfgSystemSession = sCfgInitSession2;
            sCfgSession = sCfgInitSession2;
        }
    }
    sCfgInitCount++;
    v = 0;
    return v;
}

s32 nn::cfg::getConfig(void* out, s32 size, s32 block)
{
    return nn::cfg::cmdGetConfig(out, size, block);
}

s32 nn::cfg::cmdGetConfig(void* out, s32 size, s32 block)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10082;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = block;
    field<s32>(tls(), 0x90) = (s32)out;
    field<s32>(tls(), 0x8C) = 0xC | size << 4;
    s32 v = ::svc<0x32, 0x1>(v2, sCfgSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void nn::dsp::wakeUpIfPending()
{
    s32 v;
    if (sIsDspWakeUpPending) {
        sIsDspWakeUpPending = false;
        if (sIsDspSleeping) {
            s32 sDspSession2 = sDspSession;
            s32 sDspComponent2 = sDspComponent;
            s32 sDspComponentSize2 = sDspComponentSize;
            u16 sDspProgramMask2 = sDspProgramMask;
            u16 sDspDataMask2 = sDspDataMask;
            if (sDspSession2 != 0 && !sIsDspComponentLoaded) {
                v = nn::dsp::cmdLoadComponent((s32*)sDspSession2, (void*)sDspComponent2, sDspComponentSize2, sDspProgramMask2, sDspDataMask2, &sIsDspComponentLoaded);
            } else {
                v = (s32)(s32)0xC8A0A7FC;
            }
            if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwUnlessStatus(v, 0x1086E0);
            for (s32 i = 0; i < 8; i++) {
                s32 v5 = ((s32*)&sDspWakeUpCallbacks)[i];
                if (v5 != 0) ((void (*)())v5)();
            }
            sIsDspSleeping = false;
        }
    }
}

s32 nn::err::throwUnlessStatus(s32 result, s32 address)
{
    s32 v = (u32)result >> 0x1B;
    if ((result & (s32)0x80000000) != 0) v -= 32;
    if (v == 1 || v == -7) return result;
    sFatalErrorInfo.mRevisionHigh = 0;
    sFatalErrorInfo.mRevisionLow = 0xCACA;
    sFatalErrorInfo.mType = 0;
    sFatalErrorInfo.mResult = result;
    sFatalErrorInfo.mAddress = address;
    return nn::err::sendFatalError(&sFatalErrorInfo);
}

s32 nn::err::cmdThrow(s32* session, nn::err::FatalErrorInfo* info)
{
    s32 v3;
    field<s32>(tls(), 0x80) = 0x10800;
    memcpy((void*)(tls() + 0x84), info, 128);
    s32 v2 = ::svc<0x32, 0x1>(v3, *session);
    if ((v2 & (s32)0x80000000) >= 0) v2 = field<s32>(tls(), 0x84);
    return v2;
}

// The heap goes into the list of the heap that it lies in, or into the list of all heaps.
void nn::fnd::ExpHeapHead::initialize(s32 signature, void* start, void* end, s32 options)
{
    mSignature = signature;
    mFlags = (u8)options;
    mStart = (s32)start;
    mEnd = (s32)end;
    mChildren.initialize(4);
    if (data_00725830 == 0) {
        sRootHeaps.initialize(4);
        data_00725830 = 1;
    }
    nn::fnd::List* list = &sRootHeaps;
    s32 v = 0;
    nn::fnd::List* list2 = list;
    for (;;) {
        v = nn::fnd::getNextListObject(list2, v);
        if (v != 0) {
            if ((u32)field<s32>(v, 0x18) > (u32)(s32)this || (u32)(s32)this >= (u32)field<s32>(v, 0x1C)) continue;
            break;
        }
    L29:;
        list->append(this);
        return;
    }
    nn::fnd::ExpHeapHead* expHeapHead = ((nn::fnd::List*)(v + 0xC))->findContainingHeap(this);
    if (!expHeapHead) expHeapHead = (nn::fnd::ExpHeapHead*)v;
    list = &expHeapHead->mChildren;
    goto L29;
}

s32 nn::srv::cmdGetServiceHandle(s32* outHandle, const char* name, s32 nameLength, s32 flags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50100;
    copyTwoWords((s32*)(tls() + 0x84), (s32*)name);
    field<s32>(tls(), 0x8C) = nameLength;
    field<s32>(tls(), 0x90) = flags;
    s32 v = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outHandle = field<s32>(tls(), 0x8C);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}
