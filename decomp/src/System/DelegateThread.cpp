#include "System/DelegateThread.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006F57E4[];

void sead::DelegateThread::calc(s32 message)
{
    sead::ThreadDelegate* delegate = mDelegate;
    vcall<void>(delegate, 0x0, (s32)this, message, (s32)this);
}

sead::DelegateThread::DelegateThread(const sead::SafeString& name, sead::ThreadDelegate* delegate, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize)
    : sead::Thread(name, heap, priority, blockType, quitMessage, stackSize, messageQueueSize)
{
    unk18 = (s32)data_006F57E4;
    mDelegate = delegate;
}

sead::DelegateThread::~DelegateThread()
{

}
