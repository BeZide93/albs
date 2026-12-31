#include "Sound/AudioFxSocket.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxBuffer.hpp"
#include "Sound/AudioFxMgr.hpp"
#include "Sound/AudioFxObject.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F5230[];
extern u8 data_006F525C[];

sead::AudioFxMgr::AudioFxMgr()
{
    unk4 = 0;
    unk8 = 0;
    mSystem = NULL;
    mSocketNum = 2;
    mIsInitialized = false;
    mSockets = NULL;
}

bool sead::AudioFxObject::allocateBuffer()
{
    s32 v;
    if (mBuffer) {
        v = 1;
    } else {
        void* fx = mFx;
        s32 v2 = vcall<s32>(fx, 0x1C);
        void* fx2 = mFx;
        vcall<void>(fx2, 0x8, v2);
        void* p = operator new(0x1C, mHeap, 4);
        if (p) {
            sead::Heap* heap = mHeap;
            new (p) sead::AudioFxBuffer();
            field<s32>(p, 0x18) = (s32)heap;
        }
        mBuffer = p;
        void* fx3 = mFx;
        s32 v8 = vcall<s32>(fx3, 0xC);
        void* buffer = mBuffer;
        if (v8 == 0) v8 = 1;
        s32 v10 = v8;
        s32 v11 = field<s32>(buffer, 0x18);
        if ((u32)v10 <= (u32)vcall<s32>(v11, 0x3C, 32)) {
            sead::Heap* heap2 = (sead::Heap*)field<s32>(buffer, 0x18);
            if (v10 > 0) {
                void* p3 = operator new[](v10, heap2, 32);
                if (p3) {
                    field<s32>(buffer, 0x10) = v10;
                    field<s32>(buffer, 0x14) = (s32)p3;
                }
            }
            void* fx4 = mFx;
            void* buffer2 = mBuffer;
            vcall<void>(fx4, 0x10, field<s32>(buffer2, 0x14), field<s32>(buffer2, 0x10), (s32)fx4);
            return true;
        }
        void* buffer3 = mBuffer;
        if (buffer3) vcall<void>(buffer3, 0x4);
        v = 0;
        mBuffer = NULL;
    }
    return v;
}

void sead::AudioFxObject::freeBuffer()
{
    if (mBuffer) {
        void* fx = mFx;
        vcall<void>(fx, 0x14);
        void* buffer = mBuffer;
        void* p = (void*)field<s32>(buffer, 0x14);
        if (p) {
            deleteArray(p);
            field<s32>(buffer, 0x14) = 0;
            field<s32>(buffer, 0x10) = 0;
        }
        void* buffer2 = mBuffer;
        if (buffer2) vcall<void>(buffer2, 0x4);
        mBuffer = NULL;
    }
}

u32 sead::AudioFxObject::getRequiredMemSize()
{
    void* fx = mFx;
    return vcall<s32>(fx, 0xC);
}

void sead::AudioFxSocket::moveAll(sead::ListImpl* destination, sead::ListImpl* source, bool isBufferFreed)
{
    if (source->mCount == 0) return;
    s32 v = field<s32>(source, 0xC);
    sead::AudioFxObject* audioFxObject = (sead::AudioFxObject*)((u8*)source->mStartEnd.mNext + -v);
    s32 v2 = field<s32>(audioFxObject, v + 0x4);
    while ((u32)(s32)audioFxObject != (u32)(s32)((u8*)source + -field<s32>(source, 0xC))) {
        ((sead::ListNode*)((u8*)audioFxObject + field<s32>(source, 0xC)))->erase();
        source->mCount--;
        if (isBufferFreed) audioFxObject->freeBuffer();
        destination->mStartEnd.insertFront((sead::ListNode*)((u8*)audioFxObject + field<s32>(destination, 0xC)));
        audioFxObject = (sead::AudioFxObject*)(v2 - v);
        destination->mCount++;
        v2 = field<s32>(v2, 0x4);
    }
    source->clear();
}

void sead::AudioFxSocket::attachWaiting()
{
    if (mWaiting.mCount == 0) return;
    s32 waitingOffset = mWaitingOffset;
    sead::AudioFxObject* audioFxObject = (sead::AudioFxObject*)((u8*)mWaiting.mStartEnd.mNext + -waitingOffset);
    s32 v = field<s32>(audioFxObject, waitingOffset + 0x4);
    while ((u32)(s32)audioFxObject != (u32)(s32)((u8*)this + -mWaitingOffset + 0xC)) {
        ((sead::ListNode*)((u8*)audioFxObject + mWaitingOffset))->erase();
        mWaiting.mCount--;
        audioFxObject->freeBuffer();
        if (audioFxObject->allocateBuffer()) {
            sead::AudioRenderer* renderer = mSystem->mRenderer;
            if (vcall<s32>(renderer, 0x24, (s8)mBus, (s32)audioFxObject) == 0) {
                audioFxObject->freeBuffer();
            } else {
                mAttached.mStartEnd.insertFront((sead::ListNode*)((u8*)audioFxObject + mAttachedOffset));
                mAttached.mCount++;
            }
        }
        audioFxObject = (sead::AudioFxObject*)(v - waitingOffset);
        v = field<s32>(v, 0x4);
    }
    mWaiting.clear();
}

void sead::AudioFxMgr::initialize(sead::AudioSystem* system, sead::Heap* heap)
{
    if (!mIsInitialized) {
        mSystem = system;
        mSockets = (sead::AudioFxSocket**)operator new[](mSocketNum << 2, heap, 4);
        for (s32 i = 0; mSocketNum > i; i++) {
            void* p = operator new(64, heap, 4);
            if (p) {
                field<s32>(p, 0x4) = (s32)system;
                field<s32>(p, 0x0) = (s32)data_006F525C;
                field<u8>(p, 0x8) = i;
                field<s32>(p, 0x10) = (s32)((u8*)p + 0xC);
                field<s32>(p, 0x14) = 0;
                field<s32>(p, 0xC) = (s32)((u8*)p + 0xC);
                field<s32>(p, 0x20) = (s32)((u8*)p + 0x1C);
                field<s32>(p, 0x24) = 0;
                field<s32>(p, 0x1C) = (s32)((u8*)p + 0x1C);
                field<s32>(p, 0x30) = (s32)((u8*)p + 0x2C);
                field<s32>(p, 0x34) = 0;
                field<s32>(p, 0x2C) = (s32)((u8*)p + 0x2C);
                field<u8>(p, 0x3C) = 0;
                field<s32>(p, 0x18) = 16;
                field<s32>(p, 0x28) = 16;
                field<s32>(p, 0x38) = 16;
            }
            mSockets[i] = (sead::AudioFxSocket*)p;
        }
        mIsInitialized = true;
    }
}

void sead::AudioFxMgr::calc()
{
    if (mSockets) {
        s32 socketNum = mSocketNum;
        for (s32 i = 0; socketNum > i; i++) {
            sead::AudioFxSocket* sockets = mSockets[i];
            if (sockets->mReleasing.mCount != 0) {
                sead::AudioRenderer* renderer = sockets->mSystem->mRenderer;
                if (renderer->isFxCleared((s8)sockets->mBus)) {
                    sead::ListNode* next = sockets->mReleasing.mStartEnd.mNext;
                    s32 releasingOffset = sockets->mReleasingOffset;
                    for (;;) {
                        sead::AudioFxObject* audioFxObject = (sead::AudioFxObject*)((u8*)next + -releasingOffset);
                        if ((u32)(s32)audioFxObject == (u32)(s32)((u8*)sockets + -sockets->mReleasingOffset + 0x2C)) break;
                        audioFxObject->freeBuffer();
                        next = (sead::ListNode*)field<s32>(audioFxObject, releasingOffset + 0x4);
                    }
                    sockets->mReleasing.clear();
                }
            }
            socketNum = mSocketNum;
        }
        s32 j = 0;
        if (socketNum > 0) {
            do {
                sead::AudioFxSocket* sockets2 = mSockets[j];
                if (sockets2->mReleasing.mCount == 0) {
                    sead::AudioRenderer* renderer2 = sockets2->mSystem->mRenderer;
                    if (renderer2->isFxCleared((s8)sockets2->mBus) && !sockets2->mIsSuspended) sockets2->attachWaiting();
                }
                j++;
            } while (mSocketNum > j);
        }
    }
}

void SoundMgr::attachFx(s32 bus, sead::AudioFxObject* fx, sead::Heap* heap)
{
    mFxMgr->attach(bus, fx, heap);
}

bool sead::AudioFxMgr::attach(s32 bus, sead::AudioFxObject* fx, sead::Heap* heap)
{
    s32 isAttached;
    s32 v7;
    if (!fx->mHeap) fx->mHeap = heap;
    sead::AudioFxSocket* sockets = mSockets[bus];
    if (sockets->mReleasing.mCount == 0 && !sockets->mIsSuspended) {
        isAttached = 0;
        if (!fx->allocateBuffer()) goto L20;
        sead::AudioRenderer* renderer = sockets->mSystem->mRenderer;
        if (vcall<s32>(renderer, 0x24, (s8)sockets->mBus, (s32)fx) == 0) {
            fx->freeBuffer();
            goto L23;
        }
        sockets->mAttached.mStartEnd.insertFront((sead::ListNode*)((u8*)fx + sockets->mAttachedOffset));
        sockets->mAttached.mCount++;
    } else {
        sead::ListNode* listNode = (sead::ListNode*)((u8*)fx + sockets->mReleasingOffset);
        if (listNode->mNext || listNode->mPrev) {
            listNode->erase();
            sockets->mReleasing.mCount--;
        }
        sockets->mWaiting.mStartEnd.insertFront((sead::ListNode*)((u8*)fx + sockets->mWaitingOffset));
        sockets->mWaiting.mCount++;
    }
    isAttached = 1;
L20:;
    if (isAttached != 0) {
        v7 = 1;
        return v7;
    }
L23:;
    v7 = 0;
    return v7;
}

void sead::AudioFxMgr::resume()
{
    s32 i = 0;
    if (mSocketNum > 0) {
        do {
            sead::AudioFxSocket* sockets = mSockets[i];
            i++;
            sockets->mIsSuspended = false;
        } while (mSocketNum > i);
    }
}

// Takes all effects off and keeps them waiting until resume.
void sead::AudioFxMgr::suspend(s32 fadeFrames)
{
    for (s32 i = 0; mSocketNum > i; i++) {
        sead::AudioFxSocket* sockets = mSockets[i];
        if (sockets->mAttached.mCount != 0) {
            sead::AudioRenderer* renderer = sockets->mSystem->mRenderer;
            renderer->clearFx((s8)sockets->mBus, fadeFrames);
            sockets->moveAll(&sockets->mWaiting, &sockets->mAttached, false);
        }
        sockets->mIsSuspended = true;
    }
}

void sead::AudioFxMgr::finalize()
{
    if (mIsInitialized) {
        for (s32 i = 0; mSocketNum > i; i++) {
            sead::AudioFxSocket* sockets = mSockets[i];
            if (sockets->mAttached.mCount != 0) {
                sead::AudioRenderer* renderer = sockets->mSystem->mRenderer;
                renderer->clearFx((s8)sockets->mBus, 0);
            }
            sockets->mWaiting.clear();
            sockets->mAttached.clear();
            sockets->mReleasing.clear();
        }
        mIsInitialized = false;
    }
}
