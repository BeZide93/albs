#include "Net/BoxName.hpp"

#include "Library/ApplicationIcon.hpp"
#include "Library/CecInitialize.hpp"
#include "Library/DateTimeParameters.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Net/CecCommand.hpp"
#include "Net/CecPathType.hpp"
#include "Net/CrossMessageParam.hpp"
#include "Net/MessageBox.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern bool sIsCecDaemonSuspended;
extern bool sIsCecBoxOpen;
extern bool sIsCecDaemonStopped;
extern bool sIsCecEulaChecked;
extern bool sIsCecInboxAllocated;
extern bool sIsCecOutboxAllocated;
extern bool sIsCecHeapInitialized;
extern nn::fnd::IAllocator* sCecAllocator;
extern s8 data_0071589C;
extern u8 data_007A033C;
extern u8 data_007A033D;
extern u8 data_007A033E;

s32 nn::ndm::cmdSuspendDaemons(s32 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x60040;
    field<s32>(tls(), 0x84) = mask;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32* copyTwoWordsTo(s32* in, s32* out)
{
    copyTwoWords(out, in);
    return out;
}

void copyTwoWords(s32* out, s32* in)
{
    s32 in2 = in[1];
    *out = *in;
    out[1] = in2;
}

s32 nn::svc::closeHandle(s32 handle)
{
    s32 v2;
    s32 result = ::svc<0x23, 0x1>(v2, handle);
    return result;
}

void nn::cec::Message::copyHeaderTo(nn::cec::MessageHeader* outHeader)
{
    memcpy(outHeader, this, 0x70);
}

bool nn::fs::isInitialized()
{
    s32 sFsUserSession2 = sFsUserSession;
    if (sFsUserSession2 != 0) sFsUserSession2 = 1;
    return sFsUserSession2;
}

// The background service holds the files while it runs; without isAsync this waits until it has stopped.
s32 nn::cec::stopDaemon(bool isForced, bool isAsync)
{
    s32 event;
    s32 state;
    s32 result;
    s32 v14;
    s32 closeResult;
    s32 v23;
    if (!sIsCecInitialized && func_003D0FD8() == 0) {
        result = (s32)(s32)0xC8A10BF0;
    } else {
        sCecDaemonLock.enter();
        if (!sIsCecNdmInitialized) {
            sCecDaemonLock.leave();
            return (s32)(s32)0xC8A10BF0;
        }
        if (!sIsCecDaemonSuspended) {
            s32 suspendResult = nn::ndm::suspend(0);
            if ((suspendResult & (s32)0x80000000) < 0) {
                sCecDaemonLock.leave();
                return suspendResult;
            }
            nn::os::sleepThread(0xF42400, 0);
            sIsCecDaemonSuspended = true;
        }
        if (!isAsync) {
            s32 tryCount = 0;
            s32 eventHandle = tryCount;
            event = tryCount;
            if ((nn::cec::ipcGetChangeStateEvent(&event) & (s32)0x80000000) >= 0) eventHandle = event;
            if (!isForced) {
                result = nn::cec::ipcStop(cCecCommand_Stop);
            } else {
                result = nn::cec::ipcStop(cCecCommand_StopForce);
            }
            for (;;) {
                s32 waitResult = ::svc<0x24, 0xd>(v14, eventHandle, 0x3B9ACA00, 0);
                if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailure(waitResult);
                s32 retryDescription = (s32)(s32)0xFF800000;
                s32 description = waitResult << 0x16;
                if (retryDescription != description) break;
                nn::cec::ipcGetState(&state);
                retryDescription = state;
                description = 1;
                if (retryDescription == description) break;
                retryDescription = tryCount;
                description = 0x3C;
                if (retryDescription > description) {
                    result = (s32)(s32)0xC8A10BF0;
                    break;
                }
                tryCount++;
            }
            s32 handle = eventHandle;
            if (handle != 0) closeResult = ::svc<0x23, 0x1>(v23, handle);
        } else if (!isForced) {
            result = nn::cec::ipcStop(cCecCommand_Stop);
        } else {
            result = nn::cec::ipcStop(cCecCommand_StopForce);
        }
        sCecDaemonLock.leave();
    }
    return result;
}

bool nn::cec::isInitialized()
{
    s32 v;
    if (!sIsCecInitialized) {
        v = func_003D0FD8();
        if (v == 0) return v;
    }
    v = 1;
    return v;
}

s32 nn::cec::startDaemon(bool isFilterReset)
{
    s32 result = 0;
    if (sIsCecInitialized || func_003D0FD8() != 0) {
        sCecDaemonLock.enter();
        if (isFilterReset) {
            s32 isBusy = func_003D0FD8();
            if ((isBusy | sIsCecDebugMode) == 0) {
                result = (s32)(s32)0xC8810BEA;
                goto L28;
            }
            result = nn::cec::ipcStart(cCecCommand_ResetFilter);
        }
        if (!sIsCecNdmInitialized) {
            sCecDaemonLock.leave();
            return (s32)(s32)0xC8A10BF0;
        }
        if (sIsCecDaemonSuspended) {
            s32 resumeResult = nn::ndm::resume(0);
            result = resumeResult;
            if ((resumeResult & (s32)0x80000000) < 0) goto L28;
            sIsCecDaemonSuspended = false;
        }
        sCecDaemonLock.leave();
        return result;
    L28:;
        sCecDaemonLock.leave();
        return result;
    }
    result = (s32)(s32)0xC8A10BF0;
    return result;
}

// The unique id with the variation in the lowest byte.
s32 nn::cec::makeTitleId(s32 uniqueId, s32 variation)
{
    return variation | (uniqueId & ~0xF00000) << 8;
}

s32 nn::cec::suspendDaemon()
{
    s32 result = 0;
    if (!sIsCecNdmInitialized) {
        result = (s32)(s32)0xC8A10BF0;
    } else if (!sIsCecDaemonSuspended) {
        sCecDaemonLock.enter();
        s32 suspendResult = nn::ndm::suspend(0);
        result = suspendResult;
        if ((suspendResult & (s32)0x80000000) < 0) {
            sCecDaemonLock.leave();
            return result;
        }
        nn::os::sleepThread(0xF42400, 0);
        sIsCecDaemonSuspended = true;
        sCecDaemonLock.leave();
    }
    return result;
}

s32 nn::cec::finalize()
{
    s32 result;
    s32 v = 0;
    if (sIsCecInitialized) {
        if (sIsCecNdmInitialized) {
            result = nn::ndm::finalize();
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            sIsCecDaemonSuspended = false;
            sIsCecNdmInitialized = false;
        }
        result = nn::cec::disconnect();
        s32 isFailed = (u32)result >> 0x1F;
        v = result;
        if (isFailed != 0) return result;
        nn::cec::finalizeHeap(result, isFailed);
        sIsCecInitialized = false;
    }
    result = v;
    return result;
}

s32 nn::cec::MessageBox::readBoxInfo(nn::cec::BoxInfo* outInfo, nn::cec::MessageHeader** outHeaders, s32 a3, s32 isOutbox)
{
    s32 fileSize;
    s32 readSize[2];
    nn::cec::MessageHeader header;
    s32 result;
    s32 allocateResult2;
    s32 allocateResult;
    s32 readResult;
    s32 buffer;
    nn::os::CriticalSection* criticalSection;
    sCecBoxLock.enter();
    s32 titleId = mTitleId;
    if (titleId == 0) {
        result = (s32)(s32)0xC8810BEA;
    } else {
        readSize[0] = 0;
        fileSize = 0;
        if (isOutbox == 0) {
            openFile(titleId, cCecPathType_InboxInfo, 2, &fileSize);
        } else {
            openFile(titleId, cCecPathType_OutboxInfo, 2, &fileSize);
        }
        if (fileSize != 0) {
            readSize[1] = (s32)&mOutboxBuffer;
            if (isOutbox == 0) {
                if (sIsCecInboxAllocated) {
                    outInfo->mMessageNum = 0;
                    sCecBufferLock.enter();
                    if (sIsCecInboxAllocated) {
                        nn::cec::free(mInboxBuffer);
                        sIsCecInboxAllocated = false;
                    }
                    sCecBufferLock.leave();
                }
                s32 inboxSize = fileSize;
                sCecBufferLock.enter();
                if (sIsCecInboxAllocated) {
                    nn::cec::free(mInboxBuffer);
                    sIsCecInboxAllocated = false;
                }
                void* inboxBuffer = nn::cec::allocate(inboxSize, 4);
                mInboxBuffer = (s32)inboxBuffer;
                if (!inboxBuffer) {
                    sIsCecInboxAllocated = false;
                    sCecBufferLock.leave();
                    allocateResult = (s32)(s32)0xC8610BF3;
                } else {
                    sIsCecInboxAllocated = true;
                    sCecBufferLock.leave();
                    allocateResult = 0;
                }
                if ((allocateResult & (s32)0x80000000) < 0) goto L8F;
                readResult = readFile(mInboxBuffer, fileSize, (s32*)readSize, mTitleId, cCecPathType_InboxInfo, 0x12);
                buffer = mInboxBuffer;
            } else {
                if (isOutbox == 1 && sIsCecOutboxAllocated) {
                    outInfo->mMessageNum = 0;
                    sCecBufferLock.enter();
                    if (sIsCecOutboxAllocated) {
                        nn::cec::free(mOutboxBuffer);
                        sIsCecOutboxAllocated = false;
                    }
                    sCecBufferLock.leave();
                }
                s32 outboxSize = fileSize;
                sCecBufferLock.enter();
                if (sIsCecOutboxAllocated) {
                    nn::cec::free(mOutboxBuffer);
                    sIsCecOutboxAllocated = false;
                }
                void* outboxBuffer = nn::cec::allocate(outboxSize, 4);
                mOutboxBuffer = (s32)outboxBuffer;
                if (!outboxBuffer) {
                    sIsCecOutboxAllocated = false;
                    sCecBufferLock.leave();
                    allocateResult2 = (s32)(s32)0xC8610BF3;
                } else {
                    sIsCecOutboxAllocated = true;
                    sCecBufferLock.leave();
                    allocateResult2 = 0;
                }
                if ((allocateResult2 & (s32)0x80000000) < 0) goto L8F;
                readResult = readFile(mOutboxBuffer, fileSize, (s32*)readSize, mTitleId, cCecPathType_OutboxInfo, 0x12);
                buffer = field<s32>(readSize[1], 0x0);
            }
            if ((readResult & (s32)0x80000000) >= 0) {
                s32 outboxReadSize = readSize[0];
                if (outboxReadSize != 0) {
                    if ((u32)outboxReadSize >= 32) {
                        memcpy(outInfo, (void*)buffer, 32);
                        s32 infoSize = readSize[0];
                        if (outInfo->mInfoSize == infoSize) {
                            s32 messageNum = outInfo->mMessageNum;
                            if ((u32)((messageNum * 7 << 4) + 32) <= (u32)infoSize) {
                                s32 headerAddress = buffer + 32;
                                s32 i = 0;
                                if (messageNum != 0) {
                                    do {
                                        memcpy(&header, (void*)headerAddress, 0x70);
                                        if (header.mMagic != 0x6060 || header.mTitleId != mTitleId) goto LD4;
                                        outHeaders[i] = (nn::cec::MessageHeader*)headerAddress;
                                        i++;
                                        headerAddress += 0x70;
                                    } while ((u32)outInfo->mMessageNum > (u32)i);
                                }
                                if (fileSize == 0) goto L2A;
                                result = 0;
                                goto L2B;
                            }
                        }
                    }
                LD4:;
                    sCecBoxLock.leave();
                    return (s32)(s32)0xC8E1086A;
                }
            }
            outInfo->mMessageNum = 0;
            if (isOutbox == 0) {
                sCecBufferLock.enter();
                if (sIsCecInboxAllocated) {
                    nn::cec::free(mInboxBuffer);
                    sIsCecInboxAllocated = false;
                }
                criticalSection = &sCecBufferLock;
            } else {
                sCecBufferLock.enter();
                if (sIsCecOutboxAllocated) {
                    nn::cec::free(mOutboxBuffer);
                    sIsCecOutboxAllocated = false;
                }
                criticalSection = &sCecBufferLock;
            }
            criticalSection->leave();
            goto L2A;
        L8F:;
            outInfo->mMessageNum = 0;
            sCecBoxLock.leave();
            return (s32)(s32)0xC8610BF3;
        }
    L2A:;
        result = (s32)(s32)0xC8810BEF;
    }
L2B:;
    sCecBoxLock.leave();
    return result;
}

s32 nn::cec::MessageBox::readMessage(nn::cec::MessageHeader* buffer, s32 bufferSize, s32 isOutbox, s32 messageId)
{
    s32 readSize[2];
    s32 result;
    s32 titleId = mTitleId;
    if (titleId == 0) return (s32)(s32)0xC8810BEA;
    if (!buffer || (u32)bufferSize < 0x70) return (s32)(s32)0xE0E10BFD;
    field<s32>(readSize, 0x0) = 0;
    if (isOutbox == 1) {
        s32 outboxResult = readMessageFile(titleId, 1, messageId, 8, (s32)readSize, (s32)buffer, bufferSize);
        if ((outboxResult & (s32)0x80000000) < 0) return outboxResult;
    } else {
        result = readMessageFile(titleId, 0, messageId, 8, (s32)readSize, (s32)buffer, bufferSize);
        if ((result & (s32)0x80000000) < 0) return result;
    }
    result = (s32)(field<s32>(readSize, 0x0) == 0 ? (void*)(s32)0xC8810BEF : NULL);
    return result;
}

s32 nn::cec::MessageBox::readMessage(nn::cec::Message* outMessage, nn::cec::MessageHeader* buffer, s32 bufferSize, s32 isOutbox, s32 messageId)
{
    s32 v = readMessage(buffer, bufferSize, isOutbox, messageId);
    if ((v & (s32)0x80000000) < 0) return v;
    return outMessage->readFrom(buffer, bufferSize);
}

s32 nn::cec::MessageBox::writeBoxInfo(s32 isOutbox, nn::cec::BoxInfo* info)
{
    s32 result;
    s32 titleId = mTitleId;
    if (titleId == 0) {
        result = (s32)(s32)0xC8810BEA;
    } else if (isOutbox == 0) {
        result = writeFile((s32)info, 32, titleId, cCecPathType_InboxInfo, 0x14);
        if ((result & (s32)0x80000000) >= 0) {
            s32 readResult = readBoxInfo(&mInboxInfo, &mInboxHeaders[0], mInboxBuffer, 0);
            mIsInboxInfoCached = false;
            return readResult;
        }
    } else {
        result = writeFile((s32)info, 32, titleId, cCecPathType_OutboxInfo, 0x14);
        if ((result & (s32)0x80000000) >= 0) {
            result = readBoxInfo(&mOutboxInfo, &mOutboxHeaders[0], mOutboxBuffer, 1);
            mIsOutboxInfoCached = false;
        }
    }
    return result;
}

s32 nn::cec::MessageBox::writeMessage(nn::cec::Message* message, u8 isOutbox, nn::cec::MessageId* outMessageId)
{
    return writeMessage(message, isOutbox, outMessageId, true);
}

s32 nn::cec::MessageBox::writeMessage(nn::cec::Message* message, u8 isOutbox, nn::cec::MessageId* outMessageId, bool isInfoWritten)
{
    s32 bf8[49];
    s32 errorResult;
    s32* limits2;
    s32 messageNum2;
    s32 boxSize;
    s32 messageNumMax;
    s32 boxSizeMax;
    s32* limits;
    s32 messageNum;
    s32 messageSize;
    void* buffer;
    bool isIdEmpty2;
    s32 messageSize2;
    s32 bufferAddress;
    s32 writeResult;
    s32 infoResult;
    s32 newMessageNum;
    s32 messageNumAddress;
    bool isIdEmpty3;
    sCecBoxLock.enter();
    s32 isReplaced = 0;
    new ((void*)((s32)bf8 + 0x88)) nn::cec::MessageId();
    bool result = mIsEulaCheckSkipped;
    field<s32>(bf8, 0x9C) = 0;
    field<s32>(bf8, 0x98) = 0;
    if (!result) {
        errorResult = checkIsAllowed();
        if ((errorResult & (s32)0x80000000) < 0) goto L80;
    }
    if (mTitleId == 0) {
        sCecBoxLock.leave();
        return (s32)(s32)0xC8810BEA;
    }
    if (message->mHeader.mBodySize != 0) {
        field<s32>(bf8, 0xA0) = 0;
        s32 exHeader = message->getExHeader(2, (s32*)((s32)bf8 + 0xC0), (s32*)((s32)bf8 + 0xA0));
        if ((exHeader & (s32)0x80000000) >= 0) {
            if (mTitleId != message->mHeader.mTitleId) {
                sCecBoxLock.leave();
                return (s32)(s32)0xC8E1086B;
            }
            nn::cec::getMessageId((nn::cec::MessageId*)bf8, message, (nn::cec::MessageId*)((s32)bf8 + 0x88));
            message->copyHeaderTo((nn::cec::MessageHeader*)((s32)bf8 + 0x18));
            bool isIdEmpty = ((nn::cec::MessageId*)((s32)bf8 + 0x88))->isEmpty();
            if (!isIdEmpty) {
                s32 existingIndex = findMessage(isOutbox == 0 ? isOutbox : 1, (nn::cec::MessageId*)((s32)bf8 + 0x88));
                if (existingIndex != -1) isReplaced = 1;
            } else {
                nn::fnd::DateTime::getNow((nn::fnd::DateTime*)((s32)bf8 + 0xB0));
                copy<2>((void*)((s32)bf8 + 0xA8), (void*)((s32)bf8 + 0xB0));
                nn::fnd::DateTime::getParameters((nn::fnd::DateTimeParameters*)bf8, (nn::fnd::DateTime*)((s32)bf8 + 0xA8));
                copy<3>((void*)((s32)bf8 + 0x78), bf8);
            }
            if (message->mHeader.mSendCount > 1 && message->mHeader.mPropagationCount > 1) {
                sCecBoxLock.leave();
                return (s32)(s32)0xE0E10BEE;
            }
            field<s32>(bf8, 0xA4) = (s32)&mCachedInboxInfo.mMessageNum;
            field<s32>(bf8, 0xB0) = (s32)&mCachedInboxInfo.mBoxSize;
            field<s32>(bf8, 0xB4) = (s32)&mCachedOutboxInfo.mMessageNum;
            errorResult = (s32)(s32)0xC8E10869;
            field<s32>(bf8, 0xA8) = (s32)&mCachedOutboxInfo.mBoxSize;
            if (isOutbox == 0) {
                if (mIsInboxInfoCached) {
                    limits = &mCachedInboxInfo.mBoxSizeMax;
                    messageNum = mCachedInboxInfo.mMessageNum;
                } else {
                    limits = &mInboxInfo.mBoxSizeMax;
                    messageNum = mInboxInfo.mMessageNum;
                }
                boxSizeMax = *limits;
                boxSize = limits[1];
                messageNumMax = limits[2];
                field<s32>(bf8, 0xBC) = messageNum;
                s32 messageSizeMax = mInboxInfo.mMessageSizeMax;
                if (messageSizeMax != 0 && (u32)message->mHeader.mMessageSize > (u32)messageSizeMax) goto L80;
            } else {
                if (mIsOutboxInfoCached) {
                    limits2 = &mCachedOutboxInfo.mBoxSizeMax;
                    messageNum2 = mCachedOutboxInfo.mMessageNum;
                } else {
                    limits2 = &mOutboxInfo.mBoxSizeMax;
                    messageNum2 = mOutboxInfo.mMessageNum;
                }
                boxSizeMax = *limits2;
                boxSize = limits2[1];
                messageNumMax = limits2[2];
                field<s32>(bf8, 0xBC) = messageNum2;
                s32 messageSizeMax2 = mOutboxInfo.mMessageSizeMax;
                if (messageSizeMax2 != 0 && (u32)message->mHeader.mMessageSize > (u32)messageSizeMax2) goto L80;
            }
            if (isReplaced == 0) {
                if (boxSizeMax != 0 && (u32)(message->mHeader.mMessageSize + boxSize) > (u32)boxSizeMax) goto LAA;
                messageSize = message->mHeader.mMessageSize;
            } else {
                s32 index = findMessage(isOutbox, (nn::cec::MessageId*)((s32)bf8 + 0x88));
                if (index == -1) goto LBB;
                nn::cec::MessageHeader* oldMessage = getMessageHeader(isOutbox, index);
                if (oldMessage) oldMessage = (nn::cec::MessageHeader*)oldMessage->mMessageSize;
                if (boxSizeMax != 0 && (u32)(message->mHeader.mMessageSize + (boxSize - (s32)oldMessage)) > (u32)boxSizeMax) goto LAA;
                messageSize = message->mHeader.mMessageSize - (s32)oldMessage;
            }
            field<s32>(bf8, 0x9C) = messageSize;
        LBB:;
            if (messageNumMax == 0) {
                if (isReplaced != 0) goto LCD;
            } else {
                if (isReplaced != 0) goto LCD;
                if ((u32)(field<s32>(bf8, 0xBC) + 1) > (u32)messageNumMax) {
                    sCecBoxLock.leave();
                    return (s32)(s32)0xC8E10866;
                }
            }
            field<s32>(bf8, 0x98) = 1;
        LCD:;
            buffer = nn::cec::allocate(message->mHeader.mMessageSize, 4);
            field<s32>(bf8, 0xAC) = (s32)buffer;
            if (!buffer) {
                sCecBoxLock.leave();
                return (s32)(s32)0xC8610BF3;
            }
            message->writeTo((nn::cec::MessageHeader*)buffer);
            memcpy((void*)field<s32>(bf8, 0xAC), (void*)((s32)bf8 + 0x18), 0x70);
            field<s32>(bf8, 0x90) = 0;
            field<s32>(bf8, 0x94) = 0;
            isIdEmpty2 = ((nn::cec::MessageId*)((s32)bf8 + 0x88))->isEmpty();
            if (!isIdEmpty2) copyTwoWordsTo((s32*)((s32)bf8 + 0x88), (s32*)((s32)bf8 + 0x90));
            messageSize2 = message->mHeader.mMessageSize;
            bufferAddress = field<s32>(bf8, 0xAC);
            field<s32>(bf8, 0x0) = 8;
            field<s32>(bf8, 0x4) = bufferAddress;
            field<s32>(bf8, 0x8) = messageSize2;
            field<s32>(bf8, 0xC) = (s32)mHmacKey;
            writeResult = writeMessageFile(mTitleId, isOutbox, (nn::cec::MessageId*)((s32)bf8 + 0x90), 0, 0, 0, 0);
            if (!isInfoWritten) {
                if (isOutbox == 1) {
                    if (!mIsOutboxInfoCached) mCachedOutboxInfo = mOutboxInfo;
                    mIsOutboxInfoCached = true;
                    if ((writeResult & (s32)0x80000000) < 0) goto L166;
                    field<s32>(field<s32>(bf8, 0xA8), 0x0) = mCachedOutboxInfo.mBoxSize + field<s32>(bf8, 0x9C);
                    newMessageNum = mCachedOutboxInfo.mMessageNum + field<s32>(bf8, 0x98);
                    messageNumAddress = field<s32>(bf8, 0xB4);
                } else {
                    if (!mIsInboxInfoCached) mCachedInboxInfo = mInboxInfo;
                    mIsInboxInfoCached = true;
                    if ((writeResult & (s32)0x80000000) < 0) goto L166;
                    field<s32>(field<s32>(bf8, 0xB0), 0x0) = mCachedInboxInfo.mBoxSize + field<s32>(bf8, 0x9C);
                    newMessageNum = mCachedInboxInfo.mMessageNum + field<s32>(bf8, 0x98);
                    messageNumAddress = field<s32>(bf8, 0xA4);
                }
                field<s32>(messageNumAddress, 0x0) = newMessageNum;
            } else {
                if (isOutbox == 1) {
                    infoResult = writeBoxInfo(1, &mOutboxInfo);
                } else {
                    infoResult = writeBoxInfo(0, &mInboxInfo);
                }
                if ((infoResult & (s32)0x80000000) < 0) {
                    nn::cec::free(field<s32>(bf8, 0xAC));
                    sCecBoxLock.leave();
                    return infoResult;
                }
                if ((writeResult & (s32)0x80000000) < 0) goto L166;
            }
            isIdEmpty3 = ((nn::cec::MessageId*)((s32)bf8 + 0x88))->isEmpty();
            if (isIdEmpty3) {
                new (bf8) nn::cec::MessageId((nn::cec::MessageId*)((s32)bf8 + 0x90));
                copyTwoWords((s32*)((s32)bf8 + 0x88), (s32*)bf8);
                copyTwoWords(&outMessageId->mWords[0], (s32*)((s32)bf8 + 0x88));
            }
            if (isOutbox == 1 && isReplaced == 0) {
                field<s32>(bf8, 0x0) = 2;
                s32 dataResult = setServiceData(mTitleId, (nn::cec::MessageId*)((s32)bf8 + 0x88), 8, 0);
                if ((dataResult & (s32)0x80000000) >= 0) readOutboxIndex();
            }
        L166:;
            nn::cec::free(field<s32>(bf8, 0xAC));
            sCecBoxLock.leave();
            return writeResult;
        LAA:;
            sCecBoxLock.leave();
            return (s32)(s32)0xC8E10865;
        }
    }
    sCecBoxLock.leave();
    return (s32)(s32)0xC8810BEF;
L80:;
    sCecBoxLock.leave();
    return errorResult;
}

void nn::cec::MessageBox::deleteMessage(u8 isOutbox, nn::cec::MessageId* messageId)
{
    deleteMessage(isOutbox, messageId, true);
}

s32 nn::cec::MessageBox::deleteMessage(u8 isOutbox, nn::cec::MessageId* messageId, bool isInfoWritten)
{
    s32 result;
    s32 infoResult2;
    s32 inboxIndex;
    s32 inboxResult;
    nn::cec::BoxInfo* boxInfo;
    s32 isOutboxInfo;
    sCecBoxLock.enter();
    if (mTitleId == 0) {
        sCecBoxLock.leave();
        return (s32)(s32)0xC8810BEA;
    }
    s32 messageSize = 0;
    s32 messageSize_ = messageSize;
    if (isOutbox == 1) {
        s32 outboxIndex = findMessage(isOutbox, messageId);
        if (outboxIndex != -1) {
            nn::cec::MessageHeader* messageHeader = getMessageHeader(isOutbox, outboxIndex);
            if (messageHeader) messageSize = messageHeader->mMessageSize;
            messageSize_ = messageSize;
        }
        s32 outboxResult = deleteFile(mTitleId, cCecPathType_OutboxMessage, isOutbox, (s32)messageId, 8);
        result = outboxResult;
        if ((outboxResult & (s32)0x80000000) < 0) {
            if (isInfoWritten) {
                boxInfo = &mOutboxInfo;
                isOutboxInfo = 1;
                goto L31;
            }
            if (!mIsOutboxInfoCached) mCachedOutboxInfo = mOutboxInfo;
            mIsOutboxInfoCached = true;
            goto LB6;
        }
        if (!isInfoWritten) {
            if (!mIsOutboxInfoCached) {
                s32 infoSize = mOutboxInfo.mInfoSize;
                s32 boxSizeMax = mOutboxInfo.mBoxSizeMax;
                s32 boxSize = mOutboxInfo.mBoxSize;
                s32 messageNumMax = mOutboxInfo.mMessageNumMax;
                s32 messageNum = mOutboxInfo.mMessageNum;
                s32 batchNumMax = mOutboxInfo.mBatchNumMax;
                s32 messageSizeMax = mOutboxInfo.mMessageSizeMax;
                field<s32>(this, 0x89C) = field<s32>(this, 0x3AC);
                mCachedOutboxInfo.mInfoSize = infoSize;
                mCachedOutboxInfo.mBoxSizeMax = boxSizeMax;
                mCachedOutboxInfo.mBoxSize = boxSize;
                mCachedOutboxInfo.mMessageNumMax = messageNumMax;
                mCachedOutboxInfo.mMessageNum = messageNum;
                mCachedOutboxInfo.mBatchNumMax = batchNumMax;
                mCachedOutboxInfo.mMessageSizeMax = messageSizeMax;
            }
            mIsOutboxInfoCached = true;
            mCachedOutboxInfo.mBoxSize -= messageSize_;
            mCachedOutboxInfo.mMessageNum--;
        } else {
            s32 infoResult = writeBoxInfo(1, &mOutboxInfo);
            result = infoResult;
            if ((s32)((u32)infoResult >> 0x1F) != 0) goto LA1;
        }
        if ((setServiceData(mTitleId, messageId, 8, 3) & (s32)0x80000000) < 0) goto LB6;
        readOutboxIndex();
        goto LB6;
    }
    inboxIndex = findMessage(isOutbox, messageId);
    if (inboxIndex != -1) {
        nn::cec::MessageHeader* messageHeader7 = getMessageHeader(isOutbox, inboxIndex);
        if (messageHeader7) messageSize = messageHeader7->mMessageSize;
        messageSize_ = messageSize;
    }
    inboxResult = deleteFile(mTitleId, cCecPathType_InboxMessage, isOutbox, (s32)messageId, 8);
    result = inboxResult;
    if ((inboxResult & (s32)0x80000000) < 0) {
        if (isInfoWritten) {
            boxInfo = &mInboxInfo;
            isOutboxInfo = 0;
            goto L31;
        }
        if (!mIsInboxInfoCached) mCachedInboxInfo = mInboxInfo;
        mIsInboxInfoCached = true;
        goto LB6;
    }
    if (!isInfoWritten) {
        if (!mIsInboxInfoCached) mCachedInboxInfo = mInboxInfo;
        mIsInboxInfoCached = true;
        mCachedInboxInfo.mBoxSize -= messageSize_;
        mCachedInboxInfo.mMessageNum--;
        goto LB6;
    }
    infoResult2 = writeBoxInfo(0, &mInboxInfo);
    result = infoResult2;
    if ((s32)((u32)infoResult2 >> 0x1F) == 0) goto LB6;
LA1:;
    sCecBoxLock.leave();
    return result;
L31:;
    writeBoxInfo(isOutboxInfo, boxInfo);
LB6:;
    sCecBoxLock.leave();
    return result;
}

// Fails if the box was made with another private id.
s32 nn::cec::MessageBox::open(s32 titleId, s32 privateId)
{
    nn::fnd::DateTime isOutbox;
    s32 metaInfo[24];
    nn::fnd::DateTime dateTime2;
    nn::fnd::DateTimeParameters dateTime;
    sCecBoxLock.enter();
    nn::cec::suspendDaemon();
    sIsCecDaemonStopped = true;
    mTitleId = titleId;
    s32 metaResult = readMetaInfo((s32)metaInfo, titleId);
    if ((metaResult & (s32)0x80000000) < 0) {
        mTitleId = 0;
        close(true);
        if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
        sCecBoxLock.leave();
        return metaResult;
    }
    if (field<s32>(metaInfo, 0x8) != privateId) {
        mTitleId = 0;
        close(true);
        if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
        sCecBoxLock.leave();
        return (s32)(s32)0xC8810BEA;
    }
    mIsInboxInfoCached = false;
    mIsOutboxInfoCached = false;
    memcpy(&mMetaInfoMagic, metaInfo, 0x60);
    s32 inboxResult = readBoxInfo(&mInboxInfo, &mInboxHeaders[0], mInboxBuffer, 0);
    s32 result = inboxResult;
    if ((inboxResult & (s32)0x80000000) >= 0) {
        s32 outboxResult = readBoxInfo(&mOutboxInfo, &mOutboxHeaders[0], mOutboxBuffer, 1);
        result = outboxResult;
        if ((outboxResult & (s32)0x80000000) >= 0) {
            readOutboxIndex();
            field<u8>(this, 0x1DC) = 0;
            field<u8>(this, 0x1DD) = 0;
            nn::fnd::DateTime::getNow(&isOutbox);
            dateTime2 = isOutbox;
            nn::fnd::DateTime::getParameters(&dateTime, &dateTime2);
            copy<3>((void*)mLastAccessTime, &dateTime);
            sIsCecBoxOpen = true;
            sCecBoxLock.leave();
            return 0;
        }
        mTitleId = 0;
        close(true);
        if (!sIsCecDaemonStopped) goto L5E;
    } else {
        mTitleId = 0;
        close(true);
        if (!sIsCecDaemonStopped) goto L5E;
    }
    nn::cec::startDaemon(false);
L5E:;
    sCecBoxLock.leave();
    return result;
}

void nn::cec::MessageBox::close()
{
    close(false);
}

// A discarded box's changes are not written.
void nn::cec::MessageBox::close(bool isDiscarded)
{
    s32 programIdSize[2];
    sCecBoxLock.enter();
    if (!isDiscarded) {
        if (mTitleId != 0) {
            if (mIsInboxInfoCached) writeBoxInfo(0, &mInboxInfo);
            if (mIsOutboxInfoCached) writeBoxInfo(1, &mOutboxInfo);
            if (sIsCecBoxOpen) {
                openFile(mTitleId, cCecPathType_BoxProgramId, 0x14, (s32*)programIdSize);
                writeMetaInfo();
            }
        }
        setServiceData(mTitleId, NULL, 0, 5);
    }
    mTitleId = 0;
    field<s32>(this, 0x1FC) = 0;
    mInboxInfo.mInfoSize = 0;
    mInboxInfo.mBoxSizeMax = 0;
    mInboxInfo.mBoxSize = 0;
    mInboxInfo.mMessageNumMax = 0;
    mInboxInfo.mMessageNum = 0;
    mInboxInfo.mBatchNumMax = 0;
    mInboxInfo.mMessageSizeMax = 0;
    field<s32>(this, 0x3AC) = 0;
    mOutboxInfo.mInfoSize = 0;
    mOutboxInfo.mBoxSizeMax = 0;
    mOutboxInfo.mBoxSize = 0;
    mOutboxInfo.mMessageNumMax = 0;
    mOutboxInfo.mMessageNum = 0;
    mOutboxInfo.mBatchNumMax = 0;
    mOutboxInfo.mMessageSizeMax = 0;
    __aeabi_memclr((void*)mInboxHeaders, 0x18C);
    __aeabi_memclr((void*)mOutboxHeaders, 0x18C);
    field<s32>(this, 0x55C) = 0;
    mOutboxIndexNum = 0;
    __aeabi_memclr((void*)mOutboxIndex, 0x318);
    sCecBufferLock.enter();
    if (sIsCecInboxAllocated) {
        nn::cec::free(mInboxBuffer);
        sIsCecInboxAllocated = false;
    }
    sCecBufferLock.leave();
    sCecBufferLock.enter();
    if (sIsCecOutboxAllocated) {
        nn::cec::free(mOutboxBuffer);
        sIsCecOutboxAllocated = false;
    }
    sCecBufferLock.leave();
    mInboxInfo.mMagic = 0x6262;
    mOutboxInfo.mMagic = 0x6262;
    mOutboxIndexMagic = 0x6767;
    if (!isDiscarded) {
        nn::cec::startDaemon(false);
        sIsCecDaemonStopped = false;
    }
    sIsCecBoxOpen = false;
    sCecBoxLock.leave();
}

s32 nn::cec::MessageBox::readMessageFile(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize)
{
    s32 v = nn::cec::ipcReadMessage(titleId, isOutbox, messageId, idSize, outReadSize, buffer, bufferSize);
    s32 v3 = v;
    if ((v & (s32)0x80000000) < 0 && v3 == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        v = nn::cec::ipcReadMessage(titleId, isOutbox, messageId, idSize, outReadSize, buffer, bufferSize);
    }
    return v;
}

s32 nn::cec::MessageBox::readOutboxIndex()
{
    s32 fileSize;
    s32 readSize;
    s32 titleId = mTitleId;
    if (titleId != 0) {
        readSize = 0;
        fileSize = 0;
        s32 openResult = openFile(titleId, cCecPathType_OutboxIndex, 2, &fileSize);
        if ((s32)(s32)0xFDC00000 != openResult << 0x16 && ((fileSize != 0 && ((s32)((u32)(openResult & 0x3FC00) >> 0xA) != 0x11 || (openResult & 0x3FF) < 0x64 || (openResult & 0x3FF) > 0xB3)) || (setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) >= 0)) {
            void* buffer = nn::cec::allocate(0x320, 4);
            if (!buffer) {
                mOutboxIndexNum = 0;
            } else {
                if ((readFile((s32)buffer, fileSize, &readSize, mTitleId, cCecPathType_OutboxIndex, 0x12) & (s32)0x80000000) >= 0) {
                    if (readSize != 0) copyTwoWords((s32*)&mOutboxIndexMagic, (s32*)buffer);
                    if (mOutboxIndexMagic != 0x6767 || mOutboxIndexNum != (s32)((u32)(fileSize - 8) >> 3)) {
                        if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) < 0) goto L5A;
                        if ((openFile(mTitleId, cCecPathType_OutboxIndex, 2, &fileSize) & (s32)0x80000000) >= 0 && (readFile((s32)buffer, fileSize, &readSize, mTitleId, cCecPathType_OutboxIndex, 0x12) & (s32)0x80000000) >= 0) {
                            copyTwoWords((s32*)&mOutboxIndexMagic, (s32*)buffer);
                            if (mOutboxIndexMagic == 0x6767 && mOutboxIndexNum == (s32)((u32)(fileSize - 8) >> 3)) goto L82;
                        }
                        mOutboxIndexNum = 0;
                        goto L5A;
                    }
                L82:;
                    s32* messageId = (s32*)((u8*)buffer + 0x8);
                    s32 i = 0;
                    if (mOutboxIndexNum != 0) {
                        do {
                            copyTwoWords(&mOutboxIndex[i].mWords[0], messageId);
                            i++;
                            messageId = &messageId[2];
                        } while ((u32)mOutboxIndexNum > (u32)i);
                    }
                    nn::cec::free((s32)buffer);
                    return mOutboxIndexNum;
                }
            L5A:;
                nn::cec::free((s32)buffer);
            }
        }
    }
    return 0;
}

// The box must not exist yet; both files together may take 1 MB and hold 99 messages each.
s32 nn::cec::MessageBox::create(s32 titleId, s32 privateId, s32 hmacKey, s32 icon, s32 iconSize, s32 title, s32 titleSize, s32 inboxSizeMax, s32 outboxSizeMax, s32 inboxMessageNumMax, s32 outboxMessageNumMax, s32 messageSizeMax)
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime dateTime2;
    nn::fnd::DateTime dateTime;
    s32 result;
    s32 titleResult;
    s32 openedSize;
    s32 directorySize;
    nn::cec::suspendDaemon();
    sIsCecDaemonStopped = true;
    mTitleId = titleId;
    if (titleId != 0) {
        if ((u32)(inboxSizeMax + outboxSizeMax) > 0x100000 || (u32)inboxMessageNumMax > 0x63 || (u32)outboxMessageNumMax > 0x63 || (u32)messageSizeMax > 0x19000 || inboxMessageNumMax == 0 || outboxMessageNumMax == 0 || inboxSizeMax == 0 || outboxSizeMax == 0 || messageSizeMax == 0) {
            if (1 != 0) nn::cec::startDaemon(false);
        } else if (hmacKey != 0) {
            s32 boxNum = getBoxNum(0);
            s32 i = 0;
            if (boxNum != 0) {
                while ((s32)((u32)mBoxNames[i].parseTitleId() >> 8) != (s32)((u32)titleId >> 8)) {
                    i++;
                    if ((u32)boxNum <= (u32)i) goto L45;
                }
                if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
                mTitleId = 0;
                result = (s32)(s32)0xC8E10868;
                return result;
            }
        L45:;
            if ((u32)getBoxNum(1) >= 0xC) {
                if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
                mTitleId = 0;
                return (s32)(s32)0xC8E10867;
            }
            mInboxInfo.mBoxSizeMax = inboxSizeMax;
            mInboxInfo.mMessageNumMax = inboxMessageNumMax;
            mOutboxInfo.mBoxSizeMax = outboxSizeMax;
            mOutboxInfo.mMessageNumMax = outboxMessageNumMax;
            mInboxInfo.mMessageSizeMax = messageSizeMax;
            mOutboxInfo.mMessageSizeMax = messageSizeMax;
            openFile(mTitleId, cCecPathType_BoxDirectory, 8, &directorySize);
            openFile(mTitleId, cCecPathType_InboxDirectory, 8, &openedSize);
            writeBoxInfo(0, &mInboxInfo);
            openFile(mTitleId, cCecPathType_OutboxDirectory, 8, &openedSize);
            writeBoxInfo(1, &mOutboxInfo);
            if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) >= 0) readOutboxIndex();
            __aeabi_memclr(&mMetaInfoMagic, 0x60);
            mMetaInfoMagic = 0x6363;
            mMetaInfoTitleId = titleId;
            field<u8>(this, 0x1A9) = 1;
            mPrivateId = privateId;
            mMetaInfoFlags = 1;
            memcpy((void*)mHmacKey, (void*)hmacKey, 32);
            nn::fnd::DateTime::getNow(&dateTime);
            dateTime2 = dateTime;
            nn::fnd::DateTime::getParameters(&dateTimeParameters, &dateTime2);
            copy<3>((void*)mLastAccessTime, &dateTimeParameters);
            s32 metaResult = writeMetaInfo();
            s32 createResult = metaResult;
            if ((metaResult & (s32)0x80000000) >= 0) {
                s32 listResult = writeBoxList();
                createResult = listResult;
                if ((listResult & (s32)0x80000000) >= 0) {
                    if ((u32)titleSize > 128) {
                        titleResult = (s32)(s32)0xC8E1086A;
                    } else {
                        titleResult = setData(cCecPathType_BoxTitle, (u8*)title, titleSize);
                    }
                    createResult = titleResult;
                    if ((titleResult & (s32)0x80000000) >= 0) {
                        s32 iconResult = setData(cCecPathType_BoxIcon, (u8*)icon, iconSize);
                        createResult = iconResult;
                        if ((iconResult & (s32)0x80000000) >= 0) {
                            result = 0;
                            sIsCecBoxOpen = true;
                            return result;
                        }
                        deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, 0, 0);
                        writeBoxList();
                        close(false);
                        if (!sIsCecDaemonStopped) goto L112;
                    } else {
                        deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, 0, 0);
                        writeBoxList();
                        close(false);
                        if (!sIsCecDaemonStopped) goto L112;
                    }
                } else {
                    deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, 0, 0);
                    writeBoxList();
                    close(false);
                    if (!sIsCecDaemonStopped) goto L112;
                }
            } else {
                deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, 0, 0);
                writeBoxList();
                close(false);
                if (!sIsCecDaemonStopped) goto L112;
            }
            nn::cec::startDaemon(false);
        L112:;
            mTitleId = 0;
            return createResult;
        }
        mTitleId = 0;
        return (s32)(s32)0xE0E10BFD;
    }
    result = (s32)(s32)0xC8810BEA;
    return result;
}

s32 nn::cec::MessageBox::remove()
{
    s32 titleId = mTitleId;
    if (titleId == 0) return (s32)(s32)0xC8810BEA;
    deleteFile(titleId, cCecPathType_BoxDirectory, 0, 0, 0);
    s32 result = writeBoxList();
    mTitleId = 0;
    close(false);
    return result;
}

// Counts all boxes, or only those with one of these flags.
s32 nn::cec::MessageBox::getBoxNum(s32 flags)
{
    s32 readSize;
    s32 metaInfo[25];
    s32 result;
    s32 i = 0;
    s32 boxNum = readBoxList();
    if (boxNum != 0) {
        for (s32 j = 0; (u32)mBoxNum > (u32)j; j++) {
            s32 titleId = mBoxNames[j].parseTitleId();
            if (titleId == 0) {
                result = (s32)(s32)0xE0E10BFD;
            } else {
                readSize = 0;
                __aeabi_memclr(metaInfo, 0x60);
                result = readFile((s32)metaInfo, 0x60, &readSize, titleId, cCecPathType_BoxInfo, 0x12);
                if ((s32)(s32)0xFDC00000 != result << 0x16 && readSize == 0) result = (s32)(s32)0xC8810BEF;
            }
            if ((s32)((u32)result >> 0x1F) == 0 && ((field<u8>(metaInfo, 0xC) & (flags & ~128)) != 0 || flags == 0)) i++;
        }
        boxNum = i;
    }
    return boxNum;
}

s32 nn::cec::MessageBox::setData(CecPathType pathType, u8* data, s32 size)
{
    s32 v;
    s32 titleId = mTitleId;
    if (titleId == 0) {
        v = (s32)(s32)0xC8810BEA;
    } else if ((u32)size > 0x2800) {
        v = (s32)(s32)0xC8E10BE9;
    } else {
        if (pathType == (CecPathType)140) {
            field<u8>(this, 0x1DC) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)141) {
            field<u8>(this, 0x1DD) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)142) {
            field<u8>(this, 0x1DE) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)143) {
            field<u8>(this, 0x1DF) = *data;
            return writeMetaInfo();
        }
        if ((u32)(pathType - 0x65) >= 0x63) {
            v = (s32)(s32)0xE0E10BFD;
        } else {
            if (size == 0 || !data) return deleteFile(titleId, pathType, 0, 0, 0);
            v = writeFile((s32)data, size, titleId, pathType, 0x14);
        }
    }
    return v;
}

s32 nn::cec::MessageBox::readBoxList()
{
    s32 readSize;
    s32 openSize[2];
    readSize = 0;
    s32 readResult = readFile((s32)&mBoxListMagic, 0x18C, &readSize, mTitleId, cCecPathType_BoxList, 0x12);
    if ((s32)(s32)0xFDC00000 != readResult << 0x16) {
        if (readSize == 0) {
            writeBoxList();
            setServiceData(mTitleId, NULL, 0, 5);
            return 0;
        }
        if ((readResult & (s32)0x80000000) >= 0 && mBoxListMagic - 0x6800 == 0x68) {
            s32 i = 0;
            if (mBoxNum != 0) {
                for (;;) {
                    s32 titleId = mBoxNames[i].parseTitleId();
                    s32 openResult = openFile(titleId, cCecPathType_BoxDirectory, 0, (s32*)openSize);
                    if ((s32)((u32)openResult >> 0x1F) != 0) break;
                    i++;
                    if ((u32)mBoxNum <= (u32)i) return readSize;
                }
                s32 writeResult = writeBoxList();
                if ((s32)((u32)writeResult >> 0x1F) != 0) return 0;
            }
            return readSize;
        }
        writeBoxList();
    }
    return 0;
}

s32 nn::cec::MessageBox::writeMetaInfo()
{
    s32 titleId = mTitleId;
    if (titleId == 0) return (s32)(s32)0xC8810BEA;
    return writeFile((s32)&mMetaInfoMagic, 0x60, titleId, cCecPathType_BoxInfo, 0x14);
}

s32 nn::cec::MessageBox::writeBoxList()
{
    s32 readSize[2];
    openFile(mTitleId, cCecPathType_RootDirectory, 8, readSize);
    s32 result = writeFile((s32)&mBoxListMagic, 0x18C, mTitleId, cCecPathType_BoxList, 0x14);
    if ((s32)((u32)result >> 0x1F) == 0) result = readFile((s32)&mBoxListMagic, 0x18C, (s32*)readSize, mTitleId, cCecPathType_BoxList, 0x12);
    return result;
}

// An error if the user agreement isn't accepted or the parental controls forbid StreetPass.
s32 nn::cec::MessageBox::checkIsAllowed()
{
    s32 isSet[2];
    s32 result = getSystemInfo((s32)isSet, 1, 2, 0, 0);
    if ((s32)((u32)result >> 0x1F) == 0) {
        if (field<u8>(isSet, 0x0) != 0) {
            result = getSystemInfo((s32)isSet, 1, 3, 0, 0);
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            if (field<u8>(isSet, 0x0) != 0) {
                result = (s32)0xE0A1086C | (u32)(s32)(s32)0xE0A1086C >> 0x1F;
                return result;
            }
            if (!sIsCecEulaChecked) {
                result = checkEula();
                sIsCecEulaChecked = (result >> 0x1F) + 1;
            }
            if (sIsCecEulaChecked) {
                result = 0;
                return result;
            }
            if (result == (s32)(s32)0xC8610BF3) return result;
        }
        result = (s32)(s32)0xE0A1086C;
    }
    return result;
}

s32 nn::cec::MessageBox::writeMessageFile(s32 titleId, u8 isOutbox, nn::cec::MessageId* messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey)
{
    s32 v = nn::cec::ipcWriteMessageWithHmac(titleId, isOutbox, (s32)messageId, idSize, message, messageSize, hmacKey);
    s32 v3 = v;
    if ((v & (s32)0x80000000) < 0 && v3 == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        v = nn::cec::ipcWriteMessageWithHmac(titleId, isOutbox, (s32)messageId, idSize, message, messageSize, hmacKey);
    }
    return v;
}

s32 nn::cec::MessageBox::deleteFile(s32 titleId, CecPathType pathType, u8 isOutbox, s32 messageId, s32 idSize)
{
    s32 v = nn::cec::ipcDelete(titleId, pathType, isOutbox, messageId, idSize);
    s32 v3 = v;
    if ((v & (s32)0x80000000) < 0 && v3 == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        v = nn::cec::ipcDelete(titleId, pathType, isOutbox, messageId, idSize);
    }
    return v;
}

s32 nn::cec::MessageBox::setServiceData(s32 titleId, nn::cec::MessageId* data, s32 size, s32 option)
{
    s32 v = nn::cec::ipcSetData(titleId, (s32)data, size, option);
    s32 v3 = v;
    if ((v & (s32)0x80000000) < 0 && v3 == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        v = nn::cec::ipcSetData(titleId, (s32)data, size, option);
    }
    return v;
}

s32 nn::cec::MessageBox::finalize()
{
    mTitleId = 0;
    if (sIsCecBoxOpen) close(false);
    sCecBufferLock.enter();
    if (sIsCecInboxAllocated) {
        nn::cec::free(mInboxBuffer);
        sIsCecInboxAllocated = false;
    }
    sCecBufferLock.leave();
    sCecBufferLock.enter();
    if (sIsCecOutboxAllocated) {
        nn::cec::free(mOutboxBuffer);
        sIsCecOutboxAllocated = false;
    }
    sCecBufferLock.leave();
    if (sIsCecDaemonStopped) {
        nn::cec::startDaemon(false);
        sIsCecDaemonStopped = false;
    }
    if (mIsInitialized) mIsInitialized = false;
    return 0;
}

nn::cec::MessageBox::MessageBox(s32 a1)
    : mIsInitialized(false),
      mIsInboxInfoCached(false),
      mIsOutboxInfoCached(false)
{
    sIsCecInboxAllocated = false;
    sIsCecOutboxAllocated = false;
    memset(&mCachedInboxInfo, 0, sizeof(mCachedInboxInfo));
    memset(&mCachedOutboxInfo, 0, sizeof(mCachedOutboxInfo));
    if (a1 != 0) return;

    mInboxInfo.mMagic = 0x6262;
    mOutboxInfo.mMagic = 0x6262;
    mOutboxIndexMagic = 0x6767;
    mTitleId = 0;
    nn::cec::isInitialized();
    mIsEulaCheckSkipped = func_003D0FD8() != 0;
    mIsInitialized = true;
}

nn::cec::MessageBox::~MessageBox()
{
    finalize();
}

void nn::cec::setAllocator(nn::fnd::IAllocator* allocator)
{
    sCecAllocator = allocator;
}

// If this is set, StreetPass works without being initialized and without the user agreement.
s32 func_003D0FD8()
{
    return data_0071589C;
}

void nn::cec::finalizeHeap(s32 a0, u8 a1)
{
    if (sIsCecHeapInitialized) {
        data_007A0338 = 0;
        data_007A033C = a1;
        data_007A033D = (u32)(a1 << 16) >> 0x18;
        data_007A033E = a1 << 8 >> 0x18;
        sCecHeap.mLock.mLockCount = -1;
        sCecHeap.finalize();
        sCecAllocator = NULL;
        sIsCecHeapInitialized = false;
    }
}

s32 nn::cec::BoxName::parseTitleId()
{
    s32 text[4];
    u8 nextCharacter;
    field<s32>(text, 0x0) = 0;
    field<s32>(text, 0x4) = 0;
    field<s32>(text, 0x8) = 0;
    field<s32>(text, 0xC) = 0;
    field<s32>(text, 0x0) = field<s32>(this, 0x0);
    u8 character = field<u8>(text, 0x0);
    field<s32>(text, 0x4) = field<s32>(this, 0x4);
    s32 address = (s32)text;
    field<u8>(text, 0x8) = mCharacters[8];
    s32 titleId = 0;
    if (character != 0) {
        do {
            u8 character2 = field<u8>(address, 0x0);
            titleId <<= 4;
            s32 digit = (u32)(character2 - 0x30) <= 9 ? character2 - 0x30 : character2 - 0x57;
            if ((u32)(digit - 1) < 0xF) titleId += digit;
            nextCharacter = field<u8>(address, 0x1);
            address++;
        } while (nextCharacter != 0);
    }
    return titleId;
}

// These use the system's session if there is one, or else the one for games.
s32 nn::cec::ipcReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize)
{
    s32 result;
    if (sCecSystemSession == 0) {
        if (sCecSession != 0) return nn::cec::cmdReadMessage(titleId, isOutbox, messageId, idSize, outReadSize, buffer, bufferSize);
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdSystemReadMessage(titleId, isOutbox, messageId, idSize, outReadSize, buffer, bufferSize);
    }
    return result;
}

s32 nn::cec::ipcGetState(s32* outState)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemGetState(outState);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdGetState(outState);
}

s32 nn::cec::ipcOpenAndRead(s32 buffer, s32 bufferSize, s32 outReadSize, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 result;
    if (sCecSystemSession == 0) {
        if (sCecSession != 0) return nn::cec::cmdOpenAndRead(buffer, bufferSize, (s32*)outReadSize, titleId, pathType, openFlags);
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdSystemOpenAndRead(buffer, bufferSize, (s32*)outReadSize, titleId, pathType, openFlags);
    }
    return result;
}

s32 nn::cec::ipcOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 result;
    if (sCecSystemSession != 0) return nn::cec::cmdSystemOpenAndWrite(buffer, size, titleId, pathType, openFlags);
    if (sCecSession == 0) {
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdOpenAndWrite(buffer, size, titleId, pathType, openFlags);
    }
    return result;
}

s32 nn::cec::disconnect()
{
    s32 sCecSession2 = sCecSession;
    if (sCecSession2 == 0) return (s32)(s32)0xE0810BF8;
    return nn::svc::closeHandle(sCecSession2);
}

s32 nn::cec::waitForConnection()
{
    while (sCecSession == 0) {
        nn::os::sleepThread(0x989680, 0);
    }
    return 0;
}

static const char sServiceNames[][7] = { "cecd:u", "cecd:s" };

s32 nn::cec::connect()
{
    s32 result = nn::srv::initialize();
    if (result < 0) return result;
    return nn::srv::getServiceHandle(&sCecSession, sServiceNames[0], getStringLength(sServiceNames[0]), 0);
}

s32 nn::cec::ipcWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey)
{
    s32 result;
    if (sCecSystemSession == 0) {
        if (sCecSession != 0) return nn::cec::cmdWriteMessageWithHmac(titleId, isOutbox, messageId, idSize, message, messageSize, hmacKey);
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdSystemWriteMessageWithHmac(titleId, isOutbox, messageId, idSize, message, messageSize, hmacKey);
    }
    return result;
}

s32 nn::cec::ipcGetChangeStateEvent(s32* outEvent)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemGetChangeStateEvent(outEvent);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdGetChangeStateEvent(outEvent);
}

s32 nn::cec::cmdReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30104;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = isOutbox;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x90) = bufferSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = messageId;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    field<s32>(tls(), 0xA0) = buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        field<s32>(outReadSize, 0x0) = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdGetState(s32* outState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xE0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outState = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdOpenAndRead(s32 buffer, s32 bufferSize, s32* outReadSize, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x120104;
    field<s32>(tls(), 0x8C) = pathType;
    field<s32>(tls(), 0x90) = openFlags;
    field<s32>(tls(), 0x94) = 32;
    field<s32>(tls(), 0x84) = bufferSize;
    field<s32>(tls(), 0x88) = titleId;
    field<s32>(tls(), 0xA0) = buffer;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x110104;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = titleId;
    field<s32>(tls(), 0x8C) = pathType;
    field<s32>(tls(), 0x90) = openFlags;
    field<s32>(tls(), 0x94) = 32;
    field<s32>(tls(), 0xA0) = buffer;
    field<s32>(tls(), 0x9C) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x70106;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = isOutbox;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x90) = messageSize;
    field<s32>(tls(), 0x94) = 0xA | messageSize << 4;
    field<s32>(tls(), 0x98) = message;
    field<s32>(tls(), 0x9C) = 0x20A;
    field<s32>(tls(), 0xA0) = hmacKey;
    field<s32>(tls(), 0xA4) = 0xE | idSize << 4;
    field<s32>(tls(), 0xA8) = messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdGetChangeStateEvent(s32* outEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outEvent = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdOpen(s32 titleId, s32 pathType, s32 openFlags, s32* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100C2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = openFlags;
    field<s32>(tls(), 0x90) = 32;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdStop(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0040;
    field<s32>(tls(), 0x84) = command;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdStart(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0040;
    field<s32>(tls(), 0x84) = command;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80102;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<u8>(tls(), 0x8C) = isOutbox;
    field<s32>(tls(), 0x90) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSetData(s32 titleId, s32 data, s32 size, s32 option)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x900C2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = option;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    field<s32>(tls(), 0x94) = data;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xA00C4;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = infoType;
    field<s32>(tls(), 0x8C) = paramSize;
    field<s32>(tls(), 0x90) = 0xA | paramSize << 4;
    field<s32>(tls(), 0x94) = param;
    field<s32>(tls(), 0x9C) = outData;
    field<s32>(tls(), 0x98) = 0xC | outSize << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::ipcOpen(s32 titleId, s32 pathType, s32 openFlags, s32 outSize)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemOpen(titleId, pathType, openFlags, (s32*)outSize);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdOpen(titleId, pathType, openFlags, (s32*)outSize);
}

s32 nn::cec::ipcStop(CecCommand command)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemStop(command);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdStop(command);
}

s32 nn::cec::ipcStart(CecCommand command)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemStart(command);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdStart(command);
}

s32 nn::cec::cmdSystemReadMessage(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 outReadSize, s32 buffer, s32 bufferSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30104;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = isOutbox;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x90) = bufferSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = messageId;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    field<s32>(tls(), 0xA0) = buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        field<s32>(outReadSize, 0x0) = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemGetState(s32* outState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xE0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outState = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemOpenAndRead(s32 buffer, s32 bufferSize, s32* outReadSize, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x120104;
    field<s32>(tls(), 0x8C) = pathType;
    field<s32>(tls(), 0x90) = openFlags;
    field<s32>(tls(), 0x94) = 32;
    field<s32>(tls(), 0x84) = bufferSize;
    field<s32>(tls(), 0x88) = titleId;
    field<s32>(tls(), 0xA0) = buffer;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemOpenAndWrite(s32 buffer, s32 size, s32 titleId, s32 pathType, s32 openFlags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x110104;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = titleId;
    field<s32>(tls(), 0x8C) = pathType;
    field<s32>(tls(), 0x90) = openFlags;
    field<s32>(tls(), 0x94) = 32;
    field<s32>(tls(), 0xA0) = buffer;
    field<s32>(tls(), 0x9C) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemWriteMessageWithHmac(s32 titleId, u8 isOutbox, s32 messageId, s32 idSize, s32 message, s32 messageSize, s32 hmacKey)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x70106;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = isOutbox;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x90) = messageSize;
    field<s32>(tls(), 0x94) = 0xA | messageSize << 4;
    field<s32>(tls(), 0x98) = message;
    field<s32>(tls(), 0x9C) = 0x20A;
    field<s32>(tls(), 0xA0) = hmacKey;
    field<s32>(tls(), 0xA4) = 0xE | idSize << 4;
    field<s32>(tls(), 0xA8) = messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemGetChangeStateEvent(s32* outEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outEvent = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemOpen(s32 titleId, s32 pathType, s32 openFlags, s32* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100C2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = openFlags;
    field<s32>(tls(), 0x90) = 32;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemStop(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0040;
    field<s32>(tls(), 0x84) = command;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemStart(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0040;
    field<s32>(tls(), 0x84) = command;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80102;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<u8>(tls(), 0x8C) = isOutbox;
    field<s32>(tls(), 0x90) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemSetData(s32 titleId, s32 data, s32 size, s32 option)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x900C2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = option;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    field<s32>(tls(), 0x94) = data;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xA00C4;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = infoType;
    field<s32>(tls(), 0x8C) = paramSize;
    field<s32>(tls(), 0x90) = 0xA | paramSize << 4;
    field<s32>(tls(), 0x94) = param;
    field<s32>(tls(), 0x9C) = outData;
    field<s32>(tls(), 0x98) = 0xC | outSize << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::ipcDelete(s32 titleId, s32 pathType, u8 isOutbox, s32 messageId, s32 idSize)
{
    s32 result;
    if (sCecSystemSession != 0) return nn::cec::cmdSystemDelete(titleId, pathType, isOutbox, messageId, idSize);
    if (sCecSession == 0) {
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdDelete(titleId, pathType, isOutbox, messageId, idSize);
    }
    return result;
}

s32 nn::cec::ipcSetData(s32 titleId, s32 data, s32 size, s32 option)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemSetData(titleId, data, size, option);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdSetData(titleId, data, size, option);
}

s32 nn::cec::ipcReadData(s32 outData, s32 outSize, s32 infoType, s32 param, s32 paramSize)
{
    s32 result;
    if (sCecSystemSession != 0) return nn::cec::cmdSystemReadData(outData, outSize, infoType, param, paramSize);
    if (sCecSession == 0) {
        result = (s32)(s32)0xE0810BF8;
    } else {
        result = nn::cec::cmdReadData(outData, outSize, infoType, param, paramSize);
    }
    return result;
}

s32 nn::cec::Message::create(s32 titleId, s32 batchId, u8 typeFlag, u8 sendMode, u8 sendCount, u8 propagationCount)
{
    s32 countResult;
    s32 result;
    s32 modeResult = (s32)(s32)0xE0E10BFD;
    if (titleId != 0) {
        mHeader.mTitleId = titleId;
        result = 0;
    } else {
        result = modeResult;
    }
    if ((s32)((u32)result >> 0x1F) != 0) {
        countResult = result;
    } else {
        mHeader.mBatchId = batchId;
        mHeader.mTypeFlag = typeFlag;
        if (sendMode < 4) {
            modeResult = 0;
            mHeader.mSendMode = sendMode;
        }
        if ((s32)((u32)modeResult >> 0x1F) != 0) {
            countResult = modeResult;
        } else {
            s32 v4 = propagationCount;
            s32 minCount = 1;
            mHeader.mSendCount = sendCount;
            if ((u32)v4 > (u32)minCount) {
                v4 = sendCount;
                minCount = 1;
            }
            mHeader.mPropagationCount = propagationCount;
            countResult = (s32)((u32)v4 > (u32)minCount ? (void*)(s32)0xE0E10BEE : NULL);
        }
    }
    return countResult;
}

s32 nn::cec::Message::setExHeader(s32 type, s32 size, s32 data)
{
    s32 currentId2[2];
    s32 messageId2[2];
    s32 messageId[2];
    nn::cec::MessageId currentId;
    nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), &mHeader.mMessageId);
    copyTwoWords((s32*)currentId2, (s32*)((nn::cec::MessageId*)messageId));
    nn::cec::copyMessageId(((nn::cec::MessageId*)messageId2), &mHeader.mMessageId);
    if (mIsReceived || !((nn::cec::MessageId*)currentId2)->isEmpty()) return (s32)(s32)0xC8810BEA;
    s32 result = setExHeaderData(type, size, data);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 headerSize = 0x70;
        s32 exHeaderNum = mExHeaderNum;
        if (exHeaderNum != 0) {
            s32 i = 0;
            do {
                exHeaderNum--;
                s32 exHeaderSize = mExHeaders[i].mSize;
                i++;
                headerSize = headerSize + (exHeaderSize + 3 & ~3) + 8;
            } while (exHeaderNum != 0);
        }
        mHeader.mMessageSize = mBodySize + headerSize + 32;
        mHeader.mHeaderSize = headerSize;
        result = 0;
    }
    return result;
}

s32 nn::cec::Message::readFrom(nn::cec::MessageHeader* buffer, s32 size)
{
    s32 result;
    clear();
    mIsReceived = true;
    if (buffer && (u32)size >= 0x70 && (u32)size <= 0x19000) {
        if (buffer->mMagic - 0x6000 == 0x60) {
            s32 messageSize = buffer->mMessageSize;
            if ((u32)messageSize > (u32)size) goto L17;
            s32 bodySize = buffer->mBodySize;
            s32 headerSize = buffer->mHeaderSize;
            if ((u32)(bodySize + headerSize + 32) > (u32)messageSize) {
                result = (s32)(s32)0xC8810BEF;
                return result;
            }
            memcpy(this, buffer, 0x70);
            s32 restSize = headerSize - 0x70;
            if (headerSize != 0x70) {
                s32 exHeader = (s32)((u8*)buffer + 0x70);
                for (;;) {
                    if ((u32)restSize < 0xC) return (s32)(s32)0xE0E10BFD;
                    s32 exHeaderSize = field<s32>(exHeader, 0x4);
                    setExHeaderData(field<s32>(exHeader, 0x0), exHeaderSize, exHeader + 8);
                    s32 paddedSize = (exHeaderSize + 3 & ~3) + 8;
                    if ((u32)restSize <= (u32)paddedSize) break;
                    restSize -= paddedSize;
                    exHeader += paddedSize;
                }
            }
            mHmac = (s32)((u8*)buffer + headerSize + bodySize);
            mHmacSize = 32;
            if (bodySize != 0) {
                mBody = (s32)((u8*)buffer + headerSize);
                mBodySize = bodySize;
            } else {
                mBodySize = 0;
                mBody = 0;
            }
            s32 newHeaderSize = 0x70;
            s32 exHeaderNum = mExHeaderNum;
            if (exHeaderNum != 0) {
                s32 i = 0;
                do {
                    exHeaderNum--;
                    s32 exHeaderSize2 = mExHeaders[i].mSize;
                    i++;
                    newHeaderSize = (exHeaderSize2 + 3 & ~3) + newHeaderSize + 8;
                } while (exHeaderNum != 0);
            }
            mHeader.mMessageSize = mBodySize + newHeaderSize + 32;
            mHeader.mHeaderSize = newHeaderSize;
            return 0;
        }
        return (s32)(s32)0xE0E10BFD;
    }
L17:;
    result = (s32)(s32)0xC8E10BE9;
    return result;
}

void nn::cec::Message::clear()
{
    s32 exHeaderNum = mExHeaderNum;
    if (exHeaderNum > 0) {
        s32 i = 0;
        do {
            exHeaderNum--;
            s32 exHeader = (s32)((u8*)this + i * 12);
            i++;
            field<s32>(exHeader, 0x74) = 0;
            field<s32>(exHeader, 0x70) = 0;
        } while (exHeaderNum != 0);
    }
    mExHeaderNum = 0;
    __aeabi_memclr(this, 0x70);
    mHeader.mMagic = 0x6060;
    mBodySize = 0;
    mIsReceived = false;
}

// Replaces an extra header of the same type or adds one.
s32 nn::cec::Message::setExHeaderData(s32 type, s32 size, s32 data)
{
    if ((u32)size > 0x2000) return (s32)(s32)0xC8E10BE9;
    if (data == 0) return (s32)(s32)0xE0E10BFD;
    s32 i = 0;
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum > 0) {
        while (mExHeaders[i].mType != type) {
            i++;
            if (exHeaderNum <= i) goto L1B;
        }
        s32 exHeader = (s32)((u8*)this + i * 12);
        field<s32>(exHeader, 0x74) = size;
        field<s32>(exHeader, 0x78) = data;
        return 0;
    }
L1B:;
    mExHeaders[exHeaderNum].mType = type;
    s8 exHeaderNum2 = mExHeaderNum;
    mExHeaders[exHeaderNum2].mSize = size;
    s8 exHeaderNum3 = mExHeaderNum;
    mExHeaders[exHeaderNum3].mData = data;
    mExHeaderNum = (u8)mExHeaderNum + 1;
    return 0;
}

void nn::cec::free(s32 buffer)
{
    if (buffer != 0) {
        nn::fnd::IAllocator* sCecAllocator2 = sCecAllocator;
        if (sCecAllocator2) sCecAllocator2->free((void*)buffer);
    }
}

nn::cec::MessageId::MessageId(nn::cec::MessageId* other)
{
    if (!other) {
        clear();
    } else {
        copyTwoWords(&mWords[0], &other->mWords[0]);
    }
}

nn::cec::MessageId::MessageId()
{
    clear();
}

void* nn::cec::allocate(s32 size, s32 alignment)
{
    nn::fnd::IAllocator* sCecAllocator2 = sCecAllocator;
    if (!sCecAllocator2) return sCecAllocator2;
    return sCecAllocator2->allocate(size, alignment);
}

s32 nn::ndm::cmdResumeDaemons(s32 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x70040;
    field<s32>(tls(), 0x84) = mask;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::ndm::resume(s32 daemon)
{
    if ((u32)daemon >= 4) return (s32)(s32)0xD8E06BED;
    return nn::ndm::cmdResumeDaemons(lsl(1, daemon));
}

// Daemon 0 is StreetPass, 1 SpotPass, 2 the network installer, 3 the friend list.
s32 nn::ndm::suspend(s32 daemon)
{
    if ((u32)daemon >= 4) return (s32)(s32)0xD8E06BED;
    return nn::ndm::cmdSuspendDaemons(lsl(1, daemon));
}

s32 nn::ndm::finalize()
{
    s32 v6;
    sNdmLock.enter();
    s32 sNdmUserCount2 = sNdmUserCount;
    if (sNdmUserCount2 == 0) {
        sNdmLock.leave();
        return (s32)(s32)0xC8A06BF8;
    }
    if (sNdmUserCount2 == 1) {
        s32 v5 = ::svc<0x23, 0x1>(v6, sNdmSession);
        if ((s32)((u32)v5 >> 0x1F) != 0) {
            sNdmLock.leave();
            return v5;
        }
        sNdmSession = 0;
    }
    sNdmUserCount--;
    sNdmLock.leave();
    return 0;
}

nn::cec::MessageHeader* nn::cec::MessageBox::getMessageHeader(s32 isOutbox, s32 index)
{
    s32 messageId[2];
    nn::cec::MessageHeader* outboxHeaders;
    s32 self = (s32)((u8*)this + index * 4);
    if (isOutbox == 0) {
        if ((u32)mInboxInfo.mMessageNum > (u32)index) {
            outboxHeaders = (nn::cec::MessageHeader*)field<s32>(self, 0x21C);
            return outboxHeaders;
        }
    } else {
        s32 messageNum = mOutboxInfo.mMessageNum;
        if ((u32)messageNum > (u32)index) {
            if (mOutboxIndexNum != messageNum) {
                outboxHeaders = (nn::cec::MessageHeader*)field<s32>(self, 0x3CC);
                return outboxHeaders;
            }
            nn::cec::copyMessageId(((nn::cec::MessageId*)messageId), (nn::cec::MessageId*)&mOutboxIndex[index]);
            s32 i = 0;
            if (mOutboxInfo.mMessageNum != 0) {
                while (!((nn::cec::MessageId*)messageId)->equals((s32)&mOutboxHeaders[i]->mMessageId)) {
                    i++;
                    if ((u32)mOutboxInfo.mMessageNum <= (u32)i) return NULL;
                }
                outboxHeaders = mOutboxHeaders[i];
                return outboxHeaders;
            }
        }
    }
    return NULL;
}

s32 nn::cec::MessageBox::getMessageSize(s32 isOutbox, s32 index)
{
    nn::cec::MessageHeader* messageSize = getMessageHeader(isOutbox, index);
    if (messageSize) messageSize = (nn::cec::MessageHeader*)messageSize->mMessageSize;
    return (s32)messageSize;
}

// -1 if there is none.
s32 nn::cec::MessageBox::findMessage(s32 isOutbox, nn::cec::MessageId* messageId)
{
    s32 headerId[2];
    s32 errorId[3];
    s32 messageNum = isOutbox == 0 ? mInboxInfo.mMessageNum : mOutboxInfo.mMessageNum;
    s32 i = 0;
    if (messageNum != 0) {
        for (;;) {
            nn::cec::MessageHeader* messageHeader = getMessageHeader(isOutbox, i);
            if (!messageHeader || (s32)messageHeader == -0x20) {
                new (((nn::cec::MessageId*)errorId)) nn::cec::MessageId((nn::cec::MessageId*)"ERROR   ");
            } else {
                nn::cec::copyMessageId(((nn::cec::MessageId*)errorId), &messageHeader->mMessageId);
            }
            copy<2>(headerId, ((nn::cec::MessageId*)errorId));
            s32 difference = memcmp(messageId, headerId, 8);
            if (difference == 0) break;
            i++;
            if ((u32)messageNum <= (u32)i) return -1;
        }
        return i;
    }
    return -1;
}

s32 nn::cec::MessageBox::readFile(s32 buffer, s32 size, s32* outReadSize, s32 titleId, CecPathType pathType, s32 openFlags)
{
    s32 v;
    s32 i = 0;
    do {
        v = nn::cec::ipcOpenAndRead(buffer, size, (s32)outReadSize, titleId, pathType, openFlags);
        if (v != (s32)(s32)0xC8A10BF0) break;
        nn::cec::stopDaemon(true, false);
        i++;
        sIsCecDaemonStopped = true;
    } while (i < 3);
    return v;
}

s32 nn::cec::MessageBox::writeFile(s32 buffer, s32 size, s32 titleId, CecPathType pathType, s32 openFlags)
{
    s32 result;
    s32 i = 0;
    do {
        result = nn::cec::ipcOpenAndWrite(buffer, size, titleId, pathType, openFlags);
        if (result != (s32)(s32)0xC8A10BF0) break;
        nn::cec::stopDaemon(true, false);
        i++;
        sIsCecDaemonStopped = true;
    } while (i < 3);
    return result;
}

s32 nn::cec::MessageBox::readMetaInfo(s32 outInfo, s32 titleId)
{
    s32 readSize;
    if (titleId == 0) return (s32)(s32)0xE0E10BFD;
    readSize = 0;
    __aeabi_memclr((void*)outInfo, 0x60);
    s32 result = readFile(outInfo, 0x60, &readSize, titleId, cCecPathType_BoxInfo, 0x12);
    if ((s32)(s32)0xFDC00000 != result << 0x16 && readSize == 0) result = (s32)(s32)0xC8810BEF;
    return result;
}

s32 nn::cec::MessageBox::checkEula()
{
    s32 eulaVersion[2];
    s32 result = getSystemInfo((s32)eulaVersion, 2, 1, 0, 0);
    if ((result & (s32)0x80000000) >= 0) {
        void* buffer = nn::cec::allocate(0x36C0, 4);
        if (!buffer) {
            result = (s32)(s32)0xC8610BF3;
        } else {
            bool isInitialized = nn::fs::isInitialized();
            if (!isInitialized) {
                nn::cec::free((s32)buffer);
                return (s32)(s32)0xE0810BF8;
            }
            s32 readResult = nn::cfg::readApplicationIcon((nn::cfg::ApplicationIcon*)buffer);
            if ((readResult & (s32)0x80000000) >= 0) {
                s32 requiredVersion = field<u8>(buffer, 0x202C) | field<u8>(buffer, 0x202D) << 8;
                nn::cec::free((s32)buffer);
                return (s32)(field<u16>(eulaVersion, 0x0) >= (u32)requiredVersion ? NULL : (void*)(s32)0xE0A1086C);
            }
            nn::cec::free((s32)buffer);
            result = (s32)(s32)0xE0A1086C;
        }
    }
    return result;
}

bool nn::cec::MessageBox::isOpen()
{
    s32 titleId = mTitleId;
    if (titleId != 0) titleId = 1;
    return titleId;
}

s32 nn::cec::MessageBox::openFile(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize)
{
    s32 result;
    s32 tryCount = 0;
    do {
        result = nn::cec::ipcOpen(titleId, pathType, openFlags, (s32)outSize);
        s32 v3 = result & (s32)0x80000000;
        s32 v4 = 0;
        if (v3 < v4) {
            v3 = tryCount;
            v4 = 2;
        }
        if (v3 >= v4 || result != (s32)(s32)0xC8A10BF0) break;
        nn::cec::stopDaemon(true, false);
        tryCount++;
        sIsCecDaemonStopped = true;
    } while (tryCount < 3);
    return result;
}

s32 nn::cec::MessageBox::getSystemInfo(s32 outInfo, s32 outSize, s32 infoType, s32 param, s32 paramSize)
{
    s32 result = nn::cec::ipcReadData(outInfo, outSize, infoType, param, paramSize);
    s32 v3 = result;
    if ((result & (s32)0x80000000) < 0 && v3 == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        result = nn::cec::ipcReadData(outInfo, outSize, infoType, param, paramSize);
    }
    return result;
}

s32 nn::cec::Message::getExHeader(s32 type, s32* outSize, s32* outData)
{
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum != 0) {
        s32 i = 0;
        if (exHeaderNum > 0) {
            while (mExHeaders[i].mType != type) {
                i++;
                if (exHeaderNum <= i) goto L1A;
            }
            s32 exHeader = (s32)((u8*)this + i * 12);
            *outSize = field<s32>(exHeader, 0x74);
            *outData = field<s32>(exHeader, 0x78);
            return 0;
        }
    }
L1A:;
    *outSize = 0;
    return (s32)(s32)0xC8810BEF;
}

s32 nn::cec::Message::writeTo(nn::cec::MessageHeader* buffer)
{
    memcpy(buffer, this, 0x70);
    s32* position = (s32*)((u8*)buffer + 0x70);
    s8 exHeaderNum = mExHeaderNum;
    s32 i = 0;
    if (exHeaderNum != 0) {
        do {
            s32 exHeader = (s32)((u8*)this + i * 12);
            copyTwoWords(position, (s32*)(exHeader + 0x70));
            memcpy(&position[2], (void*)field<s32>(exHeader, 0x78), field<s32>(exHeader, 0x74));
            i++;
            position = (s32*)((u8*)position + (field<s32>(exHeader, 0x74) + 3 & ~3) + 0x8);
        } while ((u32)exHeaderNum > (u32)i);
    }
    s32 body = mBody;
    if (body != 0) {
        memcpy(position, (void*)body, mBodySize);
        position = (s32*)((u8*)position + mBodySize);
    }
    s32 hmac = mHmac;
    if (hmac != 0) memcpy(position, (void*)hmac, 32);
    return mHeader.mMessageSize;
}

bool nn::cec::MessageId::isEmpty()
{
    s32 i = 0;
    while (field<u8>(this, i) == 0 && field<u8>(this, i + 0x1) == 0) {
        i += 2;
        if (i >= 8) return true;
    }
    return false;
}

bool nn::cec::MessageId::equals(s32 other)
{
    s32 v = other;
    if (v != 0) {
        if (memcmp((void*)v, this, 8) == 0) {
            v = 1;
        } else {
            v = 0;
        }
    }
    return v;
}
