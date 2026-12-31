#include "System/Thread.hpp"

#include "Actor/ActorProfile.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ThreadParam.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/Heap.hpp"
#include "System/HeapFunctions.hpp"
#include "System/SafeString.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/ThreadMgr.hpp"
#include "System/ThreadTypes.hpp"
#include "Types.hpp"

void func_0049BBCC();
extern u8 data_006F7568[];

// The main thread, which runs already.
sead::Thread::Thread(sead::Heap* a1, nn::os::Thread* a2, sead::IDisposer* a3)
{
    S_0010F228 b20;
    b20.unk0 = (s32)a3;
    mName.mStringTop = "sead::MainThread";
    unk18 = (s32)data_006F7568;
    ((sead::MessageQueue*)((u8*)this + 0x1C))->init();
    mStackSize = 0;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mSelf = NULL;
    unk64 = NULL;
    mCurrentHeap = NULL;
    mBlockType = 1;
    mQuitMessage = 0x7FFFFFFF;
    mId = (s32)a3;
    mState = 1;
    unk7C = a2;
    mStack = NULL;
    s32 v2 = func_0010F228(&b20, a2->mHandle);
    if ((s32)((u32)v2 >> 0x1F) != 0) nn::err::handleFailure(v2);
    mPriority = func_0010F88C(b20.unk0);
    mCore = -2;
    mSelf = this;
    ((sead::MessageQueue*)((u8*)this + 0x1C))->allocate(32, a1);
}

s32 func_0010F228(S_0010F228* a0, s32 a1)
{
    s32 v2;
    s32 v = svc<0xb, 0x2>(v2, a1);
    a0->unk0 = v2;
    return v;
}

s32 func_0010F88C(s32 a0)
{
    s32 v;
    s32 v2;
    if (a0 >= 32) {
        v = a0 - 32;
    } else {
        if (a0 >= 0x18) {
            v2 = 0x5109D500;
            a0 -= 0x18;
        } else {
            v2 = 0x6C8DA500;
        }
        v = a0 + v2;
    }
    return v;
}

void func_0010F8B8(ActorProfile* a0, s32 a1, s32 a2)
{
    ActorProfile* actorProfile = a0;
    while ((u32)(s32)actorProfile != (u32)a1) {
        field<s32>(actorProfile, 0x0) = a2;
        actorProfile = (ActorProfile*)&actorProfile->mCreate;
    }
}

void sead::MessageQueue::allocate(s32 capacity, sead::Heap* heap)
{
    if (capacity <= 0) return;
    void* p = operator new[](capacity << 2, heap, 4);
    unk0 = (s32)p;
    unk4.init((s32*)p, capacity);
}

void sead::MessageQueue::init()
{
    unk0 = 0;
    unk4.mItemSemaphore.mCount = 0;
    unk4.mItemSemaphore.mWaitingNum = 0;
    unk4.mRoomSemaphore.mCount = 0;
    unk4.mRoomSemaphore.mWaitingNum = 0;
    unk4.mLock.mLock = 0;
    unk4.mLock.mOwner = 0;
    unk4.mLock.mLockCount = -1;
    unk4.mWaitingPopNum = 0;
    unk4.mWaitingPushNum = 0;
}

// Puts a message in front of all others.
bool sead::MessageQueue::jam(s32 message, s32 blockType)
{
    if (blockType != 0) return unk4.tryPushFront(message);
    unk4.pushFront(message);
    return true;
}

void sead::MessageQueue::free()
{
    unk4.finalize();
    s32 v2 = unk0;
    if (v2 != 0) {
        deleteArray((void*)v2);
        unk0 = 0;
    }
}

bool sead::Thread::sendMessage(s32 message, s32 blockType)
{
    if (message != 0) {
        s32 state = mState;
        if (state != 3 && state != 4 && mQuitMessage != message) return ((sead::MessageQueue*)((u8*)this + 0x1C))->push(message, blockType);
    }
    return false;
}

bool sead::MessageQueue::push(s32 message, s32 blockType)
{
    if (blockType != 0) return unk4.tryPush(message);
    unk4.push(message);
    return true;
}

sead::MessageQueue* sead::MessageQueue::destroy()
{
    unk4.finalize();
    s32 v2 = unk0;
    if (v2 != 0) {
        deleteArray((void*)v2);
        unk0 = 0;
    }
    unk4.finalize();
    unk4.destruct();
    return this;
}

void sead::Thread::quitAndDestroySingleThread(bool isJam)
{
    quitAndWaitDoneSingleThread(isJam);
}

void sead::Thread::quitAndWaitDoneSingleThread(bool isJam)
{
    quit(isJam);
    waitDone();
}

// With isJam the thread quits before it handles the messages that already wait.
void sead::Thread::quit(bool isJam)
{
    s32 state = mState;
    if (state == 3 || state == 4) return;
    if (state == 1) mState = 2;
    s32 quitMessage = mQuitMessage;
    if (!isJam) {
        ((sead::MessageQueue*)((u8*)this + 0x1C))->push(quitMessage, 0);
        return;
    }
    ((sead::MessageQueue*)((u8*)this + 0x1C))->jam(quitMessage, 0);
}

bool sead::Thread::start()
{
    u32 b40;
    s32 b2c[3];
    s32 b20[5];
    if (mState == 0) {
        nn::os::Thread* thread = unk7C;
        field<s32>(b2c, 0x0) = (s32)this;
        f32 priority = flt(mPriority);
        f32 core = flt(mCore);
        field<s32>(b20, 0x0) = 4;
        field<s32>(b20, 0x4) = (s32)&nn::os::copyThreadParamPointer;
        field<s32>(b20, 0x8) = (s32)&nn::os::destroyThreadParam;
        field<s32>(b20, 0xC) = (s32)&nn::os::callThreadFunction;
        s32 v = nn::os::startThread((s32)thread, (s32)b20, (s32)&func_0049BBCC, (s32)b2c, (s32)((u8*)mStack + mStackSize), bits(priority), bits(core), 0);
        if ((v & 0x7E00000) != 0x600000 && (s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
        if ((v & (s32)0x80000000) >= 0) {
            s32 v5 = nn::svc::getThreadId(&b40, unk7C->mHandle);
            if ((s32)((u32)v5 >> 0x1F) != 0) nn::err::handleFailure(v5);
            s32 state = mState;
            mId = b40;
            if (state == 0) mState = 1;
            return true;
        }
    }
    return false;
}

void sead::Thread::waitDone()
{
    s32 v2;
    s32 state = mState;
    if (state != 0 && state != 4) {
        nn::os::Thread* thread = unk7C;
        s32 v = svc<0x24, 0xd>(v2, thread->mHandle, -1, -1);
        if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
        thread->mIsJoined = true;
        mState = 4;
        state = mState;
    }
}

// Only before the thread starts.
void sead::Thread::setCore(s32 core)
{
    if (mState == 0) mCore = core;
}

sead::Thread::Thread(const sead::SafeString& a1, sead::Heap* a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)
{
    mName.mStringTop = a1.mStringTop;
    unk18 = (s32)data_006F7568;
    ((sead::MessageQueue*)((u8*)this + 0x1C))->init();
    mStackSize = a6;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    unk64 = NULL;
    mCurrentHeap = NULL;
    mBlockType = a4;
    mQuitMessage = a5;
    mId = 0;
    mState = 0;
    unk7C = NULL;
    mCore = -2;
    mPriority = a3;
    mStack = NULL;
    mSelf = this;
    ((sead::MessageQueue*)((u8*)this + 0x1C))->allocate(a7, a2);
    mStack = operator new[](a6, a2, 4);
    void* p = operator new(8, a2, 4);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<u8>(p, 0x4) = 1;
    }
    unk7C = (nn::os::Thread*)p;
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        S_C_006F751C_64* s_C_006F751C_64 = unk64;
        if (s_C_006F751C_64) {
            unk64 = NULL;
            mListNode.erase();
            s_C_006F751C_64->unk8--;
        }
        unk64 = (S_C_006F751C_64*)&sThreadMgr2->mThreads;
        sThreadMgr2->mThreads.mStartEnd.insertFront(&mListNode);
        sThreadMgr2->mThreads.mCount++;
    }
}

sead::Thread::~Thread()
{
    s32 v5;
    s32 v11;
    s32 v15;
    unk18 = (s32)data_006F7568;
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        if (sThreadMgr2->mMainThread != this) {
            if (unk64) {
                unk64 = NULL;
                mListNode.erase();
                sThreadMgr2->mThreads.mCount--;
            }
            s32 state = mState;
            if (state == 1) {
                quitAndWaitDoneSingleThread(false);
            } else if ((state == 2 || state == 3) && state != 0 && state != 4) {
                nn::os::Thread* thread = unk7C;
                s32 v4 = svc<0x24, 0xd>(v5, thread->mHandle, -1, -1);
                if ((s32)((u32)v4 >> 0x1F) != 0) nn::err::handleFailure(v4);
                thread->mIsJoined = true;
                mState = 4;
            }
            nn::os::Thread* thread2 = unk7C;
            thread2->join();
            s32 handle = thread2->mHandle;
            if (handle != 0) {
                s32 v10 = svc<0x23, 0x1>(v11, handle);
                thread2->mHandle = 0;
            }
            nn::os::Thread* thread3 = unk7C;
            if (thread3) {
                thread3->join();
                s32 handle2 = thread3->mHandle;
                if (handle2 != 0) {
                    s32 v14 = svc<0x23, 0x1>(v15, handle2);
                    thread3->mHandle = 0;
                }
                deleteObject(thread3);
            }
            deleteArray(mStack);
        }
        ((sead::MessageQueue*)((u8*)this + 0x1C))->free();
    }
    ((sead::MessageQueue*)((u8*)this + 0x1C))->destroy();
}

bool sead::BlockingQueue::tryPush(s32 item)
{
    mLock.enter();
    s32 num = mNum;
    s32 capacity = mCapacity;
    if ((u32)capacity <= (u32)num) {
        mLock.leave();
        return false;
    }
    mBuffer[(u32)(num + mFirst) % (u32)capacity] = item;
    mNum++;
    if (mWaitingPopNum > 0) mItemSemaphore.release(1);
    mLock.leave();
    return true;
}

void sead::BlockingQueue::pushFront(s32 item)
{
    s32 v15;
    s32 v2;
    do {
        s32 v = ldrex((s32)&mWaitingPushNum);
        v2 = strex(v + 1, (s32)&mWaitingPushNum);
    } while (v2 != 0);
    for (;;) {
        mLock.enter();
        if ((u32)mCapacity > (u32)mNum) break;
        mLock.leave();
        mRoomSemaphore.acquire();
    }
    s32 capacity = mCapacity;
    s32 v9 = (u32)(mFirst + capacity - 1) % (u32)capacity;
    mFirst = v9;
    mBuffer[v9] = item;
    mNum++;
    if (mWaitingPopNum > 0) mItemSemaphore.release(1);
    mLock.leave();
    do {
        s32 v14 = ldrex((s32)&mWaitingPushNum);
        v15 = strex(v14 - 1, (s32)&mWaitingPushNum);
    } while (v15 != 0);
}

bool sead::BlockingQueue::tryPushFront(s32 item)
{
    mLock.enter();
    s32 capacity = mCapacity;
    if ((u32)capacity <= (u32)mNum) {
        mLock.leave();
        return false;
    }
    s32 v5 = (u32)(mFirst + capacity - 1) % (u32)capacity;
    mFirst = v5;
    mBuffer[v5] = item;
    mNum++;
    if (mWaitingPopNum > 0) mItemSemaphore.release(1);
    mLock.leave();
    return true;
}

s32 sead::MessageQueue::pop(s32 blockType)
{
    s32 b8;
    if (blockType == 0) return unk4.pop();
    s32 v2 = unk4.tryPop(&b8);
    if (v2 != 0) v2 = b8;
    return v2;
}

s32 sead::BlockingQueue::pop()
{
    s32 v2;
    s32 v14;
    do {
        s32 v = ldrex((s32)&mWaitingPopNum);
        v2 = strex(v + 1, (s32)&mWaitingPopNum);
    } while (v2 != 0);
    for (;;) {
        mLock.enter();
        if (mNum > 0) break;
        mLock.leave();
        mItemSemaphore.acquire();
    }
    s32 first = mFirst;
    s32 buffer = mBuffer[first];
    mFirst = (u32)(first + 1) % (u32)mCapacity;
    mNum--;
    if (mWaitingPushNum > 0) mRoomSemaphore.release(1);
    mLock.leave();
    do {
        s32 v13 = ldrex((s32)&mWaitingPopNum);
        v14 = strex(v13 - 1, (s32)&mWaitingPopNum);
    } while (v14 != 0);
    return buffer;
}

void sead::BlockingQueue::push(s32 item)
{
    s32 num;
    s32 v14;
    s32 v2;
    do {
        s32 v = ldrex((s32)&mWaitingPushNum);
        v2 = strex(v + 1, (s32)&mWaitingPushNum);
    } while (v2 != 0);
    for (;;) {
        mLock.enter();
        num = mNum;
        if ((u32)mCapacity > (u32)num) break;
        mLock.leave();
        mRoomSemaphore.acquire();
    }
    mBuffer[(u32)(mFirst + num) % (u32)mCapacity] = item;
    mNum++;
    if (mWaitingPopNum > 0) mItemSemaphore.release(1);
    mLock.leave();
    do {
        s32 v13 = ldrex((s32)&mWaitingPushNum);
        v14 = strex(v13 - 1, (s32)&mWaitingPushNum);
    } while (v14 != 0);
}
