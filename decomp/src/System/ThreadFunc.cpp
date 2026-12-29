#include "System/ThreadFunc.hpp"

#include "Heap/Arena.hpp"
#include "Library/OsLightEvent.hpp"
#include "System/HeapFunctions.hpp"
#include "System/Thread.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

// What the thread starts with: sets itself as the current thread, runs until the quit message and is then terminated.
s32 sead::Thread::threadFunc(s32 a1, s32 a2, s32 a3)
{
    u32 b10;
    b10 = a3;
    sThreadMgr->mCurrentThread.setValue((s32)this);
    s32 v2 = nn::svc::getThreadId(&b10, sCurrentThreadHandle);
    if ((s32)((u32)v2 >> 0x1F) != 0) nn::err::handleFailure(v2);
    mId = b10;
    mState = 1;
    run();
    mState = 3;
    return mState;
}
