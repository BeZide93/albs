#include "Library/ThreadStart.hpp"

#include "Library/Applet.hpp"
#include "Raw.hpp"
#include "System/DelegateThread.hpp"
#include "System/Heap.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006ED7DC[];

void nn::os::AddressSpaceManager::initialize(s32 address, s32 size)
{
    if (this) {
        mBlocks = NULL;
        mLock.mLock = 0;
        mLock.mLockCount = -1;
        mLock.mOwner = 0;
        mEnd = 0;
        mBegin = 0;
    }
    if (mBegin == 0 && mEnd == 0) {
        mLock.initialize();
        mEnd = address + size;
        mBegin = address;
    }
}

void nn::os::copyThreadParameter(s32* in, s32* out)
{
    if (out) *out = *in;
}

void nn::os::invokeThreadFunction(s32 function, s32* parameter)
{
    ((void (*)(s32, s32))function)(*parameter, (s32)parameter);
}

void nn::os::destroyThreadParameter()
{

}

sead::TaskBase* createTaskRoot(sead::TaskConstructArg* arg)
{
    sead::HeapArray* heapArray = arg->mHeapArray;
    void* task = operator new(0x110, heapArray->mHeaps[heapArray->mPrimaryIndex], 4);
    if (task) {
        new (task) TaskRoot(arg, "TaskRoot");
        field<u8>(task, 0x10C) = 0;
    }
    return (sead::TaskBase*)task;
}

s32 nn::svc::createEvent(s32* outHandle, s32 resetType)
{
    s32 v2;
    s32 result = ::svc<0x17, 0x2>(v2, resetType);
    *outHandle = v2;
    return result;
}

s32 nn::svc::createThread(s32* outHandle, s32 entry, s32 arg, s32 stackBottom, s32 priority, s32 processor)
{
    s32 v2;
    s32 result = ::svc<0x8, 0x1f>(v2, priority, entry, arg, stackBottom, processor);
    *outHandle = v2;
    return result;
}

s32 nn::svc::getResourceLimit(s32* outHandle, s32 process)
{
    s32 v2;
    s32 result = ::svc<0x38, 0x2>(v2, process);
    *outHandle = v2;
    return result;
}

s32 getStringLength(const char* text)
{
    s32 v2;
    const char* length = &text[1];
    while (((s32)text & 3) != 0) {
        char text2 = *text;
        text = &text[1];
        if (text2 == 0) return (s32)&text[(s32)length * -1];
    }
    do {
        s32 v = field<s32>(text, 0x0);
        text = &text[4];
        v2 = uqsub8(0x1010101, v);
    } while (v2 == 0);
    const char* p2 = &text[(s32)length * -1];
    if (v2 << 0x18 != 0) return (s32)&p2[-3];
    if (v2 << 16 != 0) return (s32)&p2[-2];
    if (v2 << 8 != 0) p2 = &p2[-1];
    return (s32)p2;
}

void CommandBuffer::construct()
{
    mNum = 0;
    mMax = 0;
    mCommands = NULL;
}
