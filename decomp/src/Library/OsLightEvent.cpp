#include "Library/OsLightEvent.hpp"

#include "Gfx/VramBank.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Library/Applet.hpp"
#include "Library/Config.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/FatalError.hpp"
#include "Library/GxLow.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/VramArea.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundSource.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

SoundGroup::SoundGroup()
    : mVolume(1.0f), mPan(0.0f), mSurroundPan(0.0f), mFxSend(0.0f), mLowPassFilterFrequency(0.0f)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mSounds.mStartEnd.mNext = &mSounds.mStartEnd;
    mSounds.mCount = 0;
    mSounds.mStartEnd.mPrev = &mSounds.mStartEnd;
    mSoundsOffset = -1;
    mFlags = 0;
    mStartedNum = 0;
    mMergedSoundId = -1;
    mPrevStartedNum = 0;
    mSoundId = -1;
    mOverlapFrames = 0;
    unk2E = 0;
    mIsPaused = false;
    mSoundsOffset = 16;
}

void VramHeapSet::createHeapA(VramHeap* parent, s32 size)
{
    s32 v3;
    if (size <= 0) return;
    VramHeap* heapA = mPairs[0].mHeapA;
    s32 position = parent->mPosition;
    s32 v = position < 0 ? (position - 0x7F) / 128 << 7 : (position + 0x7F) / 128 << 7;
    parent->mPosition = v + size;
    heapA->mStart = v;
    if (v != 0) {
        heapA->mSize = size;
        heapA->mPosition = v;
        heapA->mMark = 0;
        if ((u32)heapA->mStart >= 0x1F000000) {
            s32 v2 = nn::gxlow::getVramEndAddress(0x20000);
            if ((u32)v2 >= (u32)(heapA->mStart + heapA->mSize - 1)) {
                v3 = 0;
                goto L31;
            }
        }
        if ((u32)heapA->mStart >= 0x1F300000) {
            s32 v4 = nn::gxlow::getVramEndAddress(0x30000);
            if ((u32)(heapA->mStart + heapA->mSize - 1) <= (u32)v4) {
                v3 = 1;
                goto L31;
            }
        }
    }
    v3 = 2;
L31:;
    heapA->mBank = (VramBank)v3;
}

void VramHeapSet::createHeapB(VramHeap* parent, s32 size)
{
    s32 v3;
    if (size <= 0) return;
    VramHeap* heapB = mPairs[0].mHeapB;
    s32 position = parent->mPosition;
    s32 v = position < 0 ? (position - 0x7F) / 128 << 7 : (position + 0x7F) / 128 << 7;
    parent->mPosition = v + size;
    heapB->mStart = v;
    if (v != 0) {
        heapB->mSize = size;
        heapB->mPosition = v;
        heapB->mMark = 0;
        if ((u32)heapB->mStart >= 0x1F000000) {
            s32 v2 = nn::gxlow::getVramEndAddress(0x20000);
            if ((u32)v2 >= (u32)(heapB->mStart + heapB->mSize - 1)) {
                v3 = 0;
                goto L31;
            }
        }
        if ((u32)heapB->mStart >= 0x1F300000) {
            s32 v4 = nn::gxlow::getVramEndAddress(0x30000);
            if ((u32)(heapB->mStart + heapB->mSize - 1) <= (u32)v4) {
                v3 = 1;
                goto L31;
            }
        }
    }
    v3 = 2;
L31:;
    heapB->mBank = (VramBank)v3;
}

VramHeapPair::VramHeapPair()
{
    mHeapA = NULL;
    unk8 = -1;
    mHeapB = NULL;
    unkC = 0;
    unkD = 0;
    void* p = operator new(0x14);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
    }
    mHeapA = (VramHeap*)p;
    void* p2 = operator new(0x14);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x8) = 0;
        field<s32>(p2, 0xC) = 0;
    }
    mHeapB = (VramHeap*)p2;
}

StateMachineBase::StateMachineBase()
{
    mTimer = 0;
    mState = -1;
    mPrevState = -1;
    mStateNum = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    mEvents = NULL;
}

void nn::os::LightEvent::wait()
{
    s32 v3;
    s32 v4;
    for (;;) {
        nn::os::LightEvent* lightEvent = (nn::os::LightEvent*)unk0;
        if ((s32)lightEvent == -2) {
            nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 1, 0, 0, 0);
            break;
        }
        if ((s32)lightEvent != -1) {
            if (!lightEvent) {
                lightEvent = this;
                do {
                    v3 = ldrex((s32)lightEvent);
                    if (v3 != 0) {
                        clrex();
                        break;
                    }
                    v4 = strex(-1, (s32)lightEvent);
                } while (v4 != 0);
                if (v3 == 0) break;
            } else if ((u32)(s32)lightEvent == (u32)1) {
                break;
            }
        }
        nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 1, 0, 0, 0);
    }
}

bool nn::os::LightEvent::tryWait()
{
    s32 v3;
    s32 v;
    s32 v2;
    if (unk0 != 1) {
        do {
            v = ldrex((s32)this);
            if (v != 0) {
                clrex();
                break;
            }
            v2 = strex(-1, (s32)this);
        } while (v2 != 0);
        if (v != 0) {
            v3 = 0;
            return v3;
        }
    }
    v3 = 1;
    return v3;
}

void nn::os::LightEvent::clearSignal()
{
    s32 v4;
    s32 v8;
    if (unk0 == 1) {
        nn::os::lockSimpleLock((s32*)((u8*)this + 0x4));
        do {
            s32 v3 = ldrex((s32)this);
            v4 = strex(-2, (s32)this);
        } while (v4 != 0);
        nn::os::unlockSimpleLock((s32*)((u8*)this + 0x4));
        return;
    }
    s32 v7 = unk0;
    if (v7 == 0) {
        do {
            v7 = ldrex((s32)this);
            v8 = strex(-1, (s32)this);
        } while (v8 != 0);
    }
}

void nn::os::unlockSimpleLock(s32* lock)
{
    s32 v;
    s32 v2;
    do {
        v = ldrex((s32)lock);
        v2 = strex(-v, (s32)lock);
    } while (v2 != 0);
    if (-v > 1) nn::svc::arbitrateAddress(sAddressArbiter, (s32)lock, 0, 1, 0, 0);
}

// On a developer's console, results that only tell a status are let through.
// A failure that nobody handles. The error screen gets the address that this returns to.
void nn::err::handleFailure(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7, cLevel_Fatal = -1 };
    s32 level = result >> 27;
    if (((*(const u8*)0x1FF80014 & 1) | (s8)data_00716118) == 0) {
        if (level == cLevel_Fatal) nn::err::throwFatalError(result, 0, (s32)__builtin_return_address(0));
        nndbgPanic();
    } else if (level != cLevel_Status && level != cLevel_Info) {
        nn::err::throwFatalError(result, 0, (s32)__builtin_return_address(0));
    }
}

s32 nn::cfg::closeSession(s32* session, s32 a1, s32 a2)
{
    s32 v;
    s32 v3;
    s32 session2 = *session;
    if (session2 == 0) {
        v = (s32)(s32)0xD8A103F7;
    } else {
        s32 v2 = ::svc<0x23, 0x1>(v3, session2);
        v = v2;
        if ((s32)((u32)v2 >> 0x1F) != 0) nndbgPanic();
        *session = data_006B4778;
    }
    return v;
}

s32 nn::cfg::openSession(s32* session, const char* service)
{
    s32 v5;
    s32 v = nn::srv::initialize();
    if ((s32)((u32)v >> 0x1F) != 0) nndbgPanic();
    if (*session != 0) {
        v5 = (s32)(s32)0xD8A103F9;
    } else {
        v5 = nn::srv::getServiceHandle(session, service, getStringLength(service), 0);
        if ((v5 & (s32)0x80000000) < 0) v5 = (s32)(s32)0xD92103FB;
    }
    return v5;
}

bool nn::dsp::isComponentLoaded()
{
    return sIsDspComponentLoaded;
}

s32 nn::dsp::cmdLoadComponent(s32* session, void* component, s32 size, u16 programMask, s32 dataMask, bool* outIsLoaded)
{
    s32 args[] = { dataMask, (s32)outIsLoaded };
    s32 v3;
    s32 v = field<s32>(args, 0x4);
    field<s32>(tls(), 0x80) = 0x1100C2;
    field<s32>(tls(), 0x84) = size;
    field<u16>(tls(), 0x88) = programMask;
    field<u16>(tls(), 0x8C) = field<u16>(args, 0x0);
    field<s32>(tls(), 0x94) = (s32)component;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    s32 v2 = ::svc<0x32, 0x1>(v3, *session);
    if ((v2 & (s32)0x80000000) >= 0) {
        field<u8>(v, 0x0) = field<u8>(tls(), 0x88);
        v2 = field<s32>(tls(), 0x84);
    }
    return v2;
}

void nn::dsp::sleep()
{
    if ((sIsDspComponentLoaded & ~sIsDspSleeping) != 0) {
        for (s32 i = 0; i < 8; i++) {
            s32 v = ((s32*)&sDspSleepCallbacks)[i];
            if (v != 0) ((void (*)())v)();
        }
        if (sIsDspComponentLoaded) {
            nn::dsp::cmdUnloadComponent((s32*)sDspSession);
            sIsDspComponentLoaded = false;
        }
        sIsDspSleeping = true;
    }
}

void nn::dsp::wakeUp()
{
    s32 v;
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
        if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwUnlessStatus(v, 0x10ABC8);
        for (s32 i = 0; i < 8; i++) {
            s32 v5 = ((s32*)&sDspWakeUpCallbacks)[i];
            if (v5 != 0) ((void (*)())v5)();
        }
        sIsDspSleeping = false;
    }
}

s32 nn::err::throwFatalErr(s32 result, s32 address)
{
    sFatalErrorInfo.mRevisionHigh = 0;
    sFatalErrorInfo.mRevisionLow = 0xCACA;
    sFatalErrorInfo.mType = 0;
    sFatalErrorInfo.mAddress = address;
    sFatalErrorInfo.mResult = result;
    return nn::err::sendFatalError(&sFatalErrorInfo);
}

void* nn::fnd::ExpHeap::allocate(s32 size, s32 alignment, u16 group, s32 mode, bool isReused)
{
    nn::fnd::setExpHeapGroupId(&mHead, group);
    nn::fnd::setExpHeapAllocMode(&mHead, mode);
    nn::fnd::useMarginOfAlignment(&mHead, isReused);
    s32 v5 = nn::fnd::allocFromExpHeap(&mHead, size, alignment);
    if (v5 != 0) mAllocationNum++;
    return (void*)v5;
}

nn::fnd::ExpHeapHead* nn::fnd::List::findContainingHeap(void* address)
{
    nn::fnd::ExpHeapHead* expHeapHead2;
    nn::fnd::ExpHeapHead* expHeapHead = NULL;
    for (;;) {
        expHeapHead2 = (nn::fnd::ExpHeapHead*)nn::fnd::getNextListObject(this, (s32)expHeapHead);
        expHeapHead = expHeapHead2;
        if (expHeapHead) {
            if ((u32)expHeapHead->mStart > (u32)(s32)address || (u32)(s32)address >= (u32)expHeapHead->mEnd) continue;
            break;
        }
        return expHeapHead2;
    }
    expHeapHead2 = expHeapHead->mChildren.findContainingHeap(address);
    if (expHeapHead2) return expHeapHead2;
    expHeapHead2 = expHeapHead;
    return expHeapHead2;
}

void nn::fnd::List::append(void* item)
{
    s32 v = (s32)((u8*)item + mOffset);
    if (mHead == 0) {
        field<s32>(v, 0x4) = 0;
        field<s32>(v, 0x0) = 0;
        mHead = (s32)item;
        mTail = (s32)item;
        mCount++;
        return;
    }
    s32 tail = mTail;
    field<s32>(v, 0x4) = 0;
    field<s32>(v, 0x0) = tail;
    field<s32>(mTail, mOffset + 0x4) = (s32)item;
    mTail = (s32)item;
    mCount++;
}

void nn::fnd::List::initialize(u16 nodeOffset)
{
    mOffset = nodeOffset;
    mHead = 0;
    mTail = 0;
    mCount = 0;
}

void nn::gxlow::CommandQueue::finalize()
{
    s32 v2;
    do {
        s32 address = mAddress;
        s32 v = ldrex(address);
        if ((u8)v >= 0xF) v = v & ~0xFF | 0;
        v2 = strex(((v & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0 & 0xFF0000) & 0xFFFFFF | 0, address);
    } while (v2 != 0);
    mAddress = 0;
}

bool nn::gxlow::isInitialized()
{
    return sIsGspInitialized;
}

void nn::gxlow::InterruptQueue::setVBlankSkipped(bool isSkipped)
{
    s32 v2;
    if (mAddress != 0) {
        do {
            s32 address = mAddress;
            s32 v = ldrex(address);
            v2 = strex(v & 0xFFFFFF | (isSkipped ? (s32)((u32)v >> 0x18 | 1) : (s32)((u32)v >> 0x18 & ~1)) << 0x18, address);
        } while (v2 != 0);
    }
}

s32 nn::gxlow::cmdAcquireRight(s32* session, s32 process, bool a2)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x160042;
    field<u8>(tls(), 0x84) = a2;
    field<s32>(tls(), 0x8C) = process;
    field<s32>(tls(), 0x88) = 0;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdReleaseRight(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x170000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdRestoreVramSysArea(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1A0000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdUnregisterInterruptRelayQueue(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x140000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

bool nn::gxlow::isVramShared()
{
    return sIsVramShared;
}

nn::gxlow::InterruptMgr* nn::gxlow::getInterruptMgr()
{
    return sInterruptMgr;
}

s32* nn::gxlow::getSession()
{
    return &sGxSession;
}

s32 nn::applet::getWakeUpCommand()
{
    return sWakeUpCommand;
}

void nn::applet::clearParameterEvent()
{
    sAppletParameterEvent.clearSignal();
}

void nn::applet::waitForParameterEvent()
{
    sAppletParameterEvent.wait();
}

s32 nn::applet::stopNotificationThread()
{
    s32 v2;
    s32 v12;
    s32 p2;
    s32 v13;
    s32 v6;
    sIsNotificationThreadEnding = true;
    s32 v = ::svc<0x18, 0x1>(v2, sAppletEvents[0]);
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
    s32 v5 = ::svc<0x24, 0xd>(v6, sAppletNotificationThread.mHandle, -1, -1);
    if ((s32)((u32)v5 >> 0x1F) != 0) nn::err::handleFailure(v5);
    sAppletNotificationThread.mIsJoined = true;
    sAppletNotificationThread.join();
    s32 handle = sAppletNotificationThread.mHandle;
    if (handle != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, handle);
        sAppletNotificationThread.mHandle = 0;
    }
    for (s32 i = 0; i < 3; i++) {
        s32* p = &sAppletEvents[i];
        p2 = *p;
        if (p2 != 0) {
            p2 = ::svc<0x23, 0x1>(v13, p2);
            *p = 0;
        }
    }
    return p2;
}

bool nn::applet::tryWaitForParameterEvent()
{
    return sAppletParameterEvent.tryWait();
}

s32 nn::applet::cmdAppletUtility(s32 id, s32 in, s32 inSize, s32 out, s32 outSize, s32 outResult)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0x4B00C2;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = inSize;
    field<s32>(tls(), 0x8C) = outSize;
    field<s32>(tls(), 0x90) = 0x400 | inSize << 0xE | 2;
    field<s32>(tls(), 0x94) = in;
    s32 v = field<s32>(tls(), 0x180);
    s32 v2 = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | outSize << 0xE | 2;
    field<s32>(tls(), 0x184) = out;
    s32 v3 = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = v;
    field<s32>(tls(), 0x184) = v2;
    if ((v3 & (s32)0x80000000) >= 0) {
        field<s32>(outResult, 0x0) = field<s32>(tls(), 0x88);
        v3 = field<s32>(tls(), 0x84);
    }
    return v3;
}

s32 nn::applet::cmdSendParameter(s32 sender, s32 receiver, s32 command, s32 parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0104;
    field<s32>(tls(), 0x84) = sender;
    field<s32>(tls(), 0x88) = receiver;
    field<s32>(tls(), 0x8C) = command;
    field<s32>(tls(), 0x90) = parameterSize;
    field<s32>(tls(), 0x94) = 0;
    field<s32>(tls(), 0x98) = handle;
    field<s32>(tls(), 0x9C) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0xA0) = parameter;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::applet::cmdCancelParameter(u8 isSenderChecked, s32 sender, u8 isReceiverChecked, s32 receiver, u8* outIsCanceled)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xF0100;
    field<u8>(tls(), 0x84) = isSenderChecked;
    field<s32>(tls(), 0x88) = sender;
    field<u8>(tls(), 0x8C) = isReceiverChecked;
    field<s32>(tls(), 0x90) = receiver;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outIsCanceled = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::cmdGlanceParameter(s32* outSender, s32 id, s32* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0xE0080;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = bufferSize;
    s32 v = field<s32>(tls(), 0x180);
    s32 v2 = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | bufferSize << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)buffer;
    s32 v3 = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = v;
    field<s32>(tls(), 0x184) = v2;
    if ((v3 & (s32)0x80000000) >= 0) {
        *outSender = field<s32>(tls(), 0x88);
        *outCommand = field<s32>(tls(), 0x8C);
        *outReadSize = field<s32>(tls(), 0x90);
        *outHandle = field<s32>(tls(), 0x98);
        v3 = field<s32>(tls(), 0x84);
    }
    return v3;
}

s32 nn::applet::cmdReceiveParameter(s32* outSender, s32 id, s32* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0xD0080;
    field<s32>(tls(), 0x84) = id;
    field<s32>(tls(), 0x88) = bufferSize;
    s32 v = field<s32>(tls(), 0x180);
    s32 v2 = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | bufferSize << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)buffer;
    s32 v3 = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = v;
    field<s32>(tls(), 0x184) = v2;
    if ((v3 & (s32)0x80000000) >= 0) {
        *outSender = field<s32>(tls(), 0x88);
        *outCommand = field<s32>(tls(), 0x8C);
        *outReadSize = field<s32>(tls(), 0x90);
        *outHandle = field<s32>(tls(), 0x98);
        v3 = field<s32>(tls(), 0x84);
    }
    return v3;
}

s32 nn::applet::cmdReplySleepNotificationComplete(s32 id)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x3F0040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}
