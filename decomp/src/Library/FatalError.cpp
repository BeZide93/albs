#include "Library/FatalError.hpp"

#include "Library/Applet.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomArchive.hpp"
#include "Library/Svc.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

s32 func_0010A7BC(void*);
extern s32 data_006A6D08;
extern s32 data_006A6D10;

// Hands the error to the service err:f, which shows it; the program goes no further.
s32 nn::err::sendFatalError(nn::err::FatalErrorInfo* info)
{
    nn::os::LightEvent session2;
    s32 session;
    s32 result;
    s32 v14;
    for (;;) {
        sErrLock.enter();
        if (sErrSession == 0) {
            result = nn::svc::connectToPort(&sErrSession, data_006A6D10);
            if ((result & (s32)0x80000000) < 0) goto L13;
        }
        result = 0;
    L13:;
        if ((result & (s32)0x80000000) >= 0) {
            nn::svc::getProcessId(&info->mProcessId, data_006A6D08);
            session = sErrSession;
            nn::err::cmdThrow(&session, info);
            s32 sErrSession2 = sErrSession;
            if (sErrSession2 == 0) break;
            s32 v13 = ::svc<0x23, 0x1>(v14, sErrSession2);
            sErrSession = data_006A6D0C;
            break;
        }
        if (result != (s32)(s32)0xD0401834 || info->mType != 2) break;
        nn::os::sleepThread(0x4C4B40, 0);
        sErrLock.leave();
    }
    sErrLock.leave();
    s32 type = info->mType;
    if (type != 2 && type != 5) {
        session2.unk0 = 0;
        field<s32>(&session2, 0x4) = 0;
        session2.initialize(true);
        type = func_0010A7BC(&session2);
    }
    return type;
}

nn::fnd::ExpHeapHead* nn::fnd::createExpHeap(nn::fnd::ExpHeapHead* head, s32 address, s32 size, s32 flags)
{
    nn::fnd::ExpHeapHead* expHeapHead;
    void* start_ = (void*)(address + 3 & ~3);
    void* end = (void*)(address + size & ~3);
    if (end < start_ || (u32)(s32)((u8*)end + -(s32)start_) < 0x14) {
        expHeapHead = NULL;
    } else {
        head->initialize(0x45585048, start_, end, flags);
        head->mBlocks.mGroupId = 0;
        head->mBlocks.mAllocMode = 0;
        s32 start = head->mStart;
        s32 v3 = head->mEnd - start;
        field<u16>(start, 0x0) = 0x4652;
        field<u16>(start, 0x2) = 0;
        field<s32>(start, 0x4) = v3 - 16;
        field<s32>(start, 0x8) = 0;
        expHeapHead = head;
        field<s32>(start, 0xC) = 0;
        head->mBlocks.mFirstFree = (nn::fnd::ExpHeapBlock*)start;
        head->mBlocks.mLastFree = (nn::fnd::ExpHeapBlock*)start;
        head->mBlocks.mFirstUsed = NULL;
        head->mBlocks.mLastUsed = NULL;
    }
    return expHeapHead;
}

s32 nn::hid::cmdGetIpcHandles(s32* sharedMemory, s32* padEvent, s32* touchEvent, s32* accelerometerEvent, s32* gyroscopeEvent, s32* debugPadEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xA0000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) {
        *sharedMemory = field<s32>(tls(), 0x8C);
        *padEvent = field<s32>(tls(), 0x90);
        *touchEvent = field<s32>(tls(), 0x94);
        *accelerometerEvent = field<s32>(tls(), 0x98);
        *gyroscopeEvent = field<s32>(tls(), 0x9C);
        *debugPadEvent = field<s32>(tls(), 0xA0);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::ndm::suspendDaemons(s32 mask)
{
    return nn::ndm::cmdSuspendDaemons(mask);
}
