#include "Sound/StreamDataLoadTask.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/Sound/StreamDecoder.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/StreamHeaderLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_007A87FC[];
extern u8 sSeekInfoBuffer[32];

bool nw::snd::internal::driver::StreamSoundLoader::readSeekInfo(u16* history1, u16* history2, s32 blockIndex, s32 channelCount)
{
    s32 isSucceeded;
    nw::snd::internal::ArchiveFileStream* headerStream = mHeaderStream;
    headerStream->seek((channelCount << 2) * blockIndex + mSeekBlockOffset + 8, 0);
    nw::snd::internal::ArchiveFileStream* headerStream2 = mHeaderStream;
    if (headerStream2->read((void*)sSeekInfoBuffer, 32) != 32) {
        isSucceeded = 0;
    } else {
        if (channelCount > 0) {
            s32 source = (s32)data_007A87FC;
            u16* nextHistory1 = &history1[-1];
            u16* nextHistory2 = &history2[-1];
            if ((channelCount & 1) != 0) {
                nextHistory1[1] = field<u16>(source, 0x4);
                nextHistory1 = &nextHistory1[1];
                u16 v6 = field<u16>(source, 0x6);
                source += 4;
                nextHistory2[1] = v6;
                nextHistory2 = &nextHistory2[1];
            }
            s32 pairCount = channelCount >> 1;
            if (pairCount != 0) {
                do {
                    pairCount--;
                    nextHistory1[1] = field<u16>(source, 0x4);
                    nextHistory2[1] = field<u16>(source, 0x6);
                    nextHistory1[2] = field<u16>(source, 0x8);
                    nextHistory1 = &nextHistory1[2];
                    u16 v8 = field<u16>(source, 0xA);
                    source += 8;
                    nextHistory2[2] = v8;
                    nextHistory2 = &nextHistory2[2];
                } while (pairCount != 0);
            }
        }
        isSucceeded = 1;
    }
    return isSucceeded;
}

nw::snd::internal::driver::StreamDataLoadTask::~StreamDataLoadTask()
{

}

void nw::snd::internal::driver::StreamDataLoadTask::execute()
{
    bool isSucceeded;
    nw::snd::internal::driver::StreamSoundLoader* loader = mLoader;
    s32 blockIndex = mBlockIndex;
    s32 startOffset = mStartOffset;
    if (loader->mIsLoadFinished) return;
    nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
    nw::snd::internal::Command* command = instanceForTaskThread->allocCommand(0x14);
    command->mEndIndex = instanceForTaskThread->mWriteIndex;
    command->mId = cDriverCommandId_StreamDataLoaded;
    u8 streamType = loader->mStreamType;
    if (streamType == 0) {
        isSucceeded = loader->loadData((nw::snd::internal::driver::StreamDataLoadedCommand*)command, &mBuffers[0], blockIndex, startOffset);
    } else if (streamType != 1) {
        isSucceeded = false;
    } else {
        isSucceeded = loader->loadDecoderData((nw::snd::internal::driver::StreamDataLoadedCommand*)command, &mBuffers[0], blockIndex, startOffset);
    }
    field<u8>(command, 0x14) = isSucceeded;
    field<s32>(command, 0x10) = (s32)loader->mPlayer;
    instanceForTaskThread->pushCommand(command);
    instanceForTaskThread->flushCommand(true);
}

nw::snd::internal::driver::StreamDataLoadTask::StreamDataLoadTask()
{
    mLoaderLink.mNext = NULL;
    mLoaderLink.mPrev = NULL;
}

bool nw::snd::internal::driver::StreamSoundLoader::loadData(nw::snd::internal::driver::StreamDataLoadedCommand* command, void** buffers, s32 blockIndex, s32 startOffset)
{
    s32 offsetInBlock;
    s32 state[16];
    s32 history1[4];
    s32 history2[5];
    s32 blockSampleCount;
    s32 blockSize;
    bool isSucceeded;
    nw::snd::internal::driver::StreamDataInfoDetail* dataInfo;
    void* regionCallback;
    field<s32>(state, 0x3C) = 0;
    field<s32>(state, 0x2C) = 0;
    field<s32>(state, 0x34) = 0;
    if (startOffset != 0) {
        if (mSampleFormat == 3) startOffset = ((u32)(s32)((join(0x49249249 & (-1), 0) + (s64)((u64)(u32)startOffset * (u32)0x49249249)) >> 32) >> 2) * 7 << 1;
        s32 remainingSamples = startOffset;
        u32 regionEnd = mRegionEnd;
        if (mSamplePosition + remainingSamples >= regionEnd) {
            for (;;) {
                remainingSamples = remainingSamples - (regionEnd - mSamplePosition);
                dataInfo = mDataInfo;
                if (!dataInfo->mIsLoop) {
                    regionCallback = mRegionCallback;
                    if (regionCallback) {
                        field<s32>(state, 0x0) = mRegionIndex;
                        s32 hasNextRegion = ((s32 (*)(s32, s32))regionCallback)((s32)state, (s32)mRegionCallbackArg);
                        if (hasNextRegion == 0) break;
                        mRegionIndex = field<s32>(state, 0x0);
                        mRegionEnd = mDataInfo->mSampleCount;
                        mRegionStart = 0;
                        mSamplePosition = 0;
                        goto L3F;
                    }
                    mSamplePosition = mRegionEnd;
                LBA:;
                    mIsLoadFinished = true;
                    command->mSampleCount = 0;
                    return true;
                }
                mRegionStart = dataInfo->mLoopStart;
                mRegionEnd = mDataInfo->mSampleCount;
                mSamplePosition = mRegionStart;
            L3F:;
                field<s32>(state, 0x34)++;
                regionEnd = mRegionEnd;
                if (mSamplePosition + remainingSamples < regionEnd) goto L47;
            }
            mSamplePosition = mRegionEnd;
            goto LBA;
        }
    L47:;
        s32 startSample = mSamplePosition + remainingSamples;
        mSamplePosition = startSample;
        nw::snd::internal::driver::StreamDataInfoDetail* dataInfo2 = mDataInfo;
        s32 startBlockIndex = (u32)startSample / (u32)dataInfo2->mBlockSampleCount;
        mLoadingBlockIndex = startBlockIndex;
        nw::snd::internal::ArchiveFileStream* fileStream = mFileStream;
        fileStream->seek(dataInfo2->mBlockSize * mChannelCount * startBlockIndex + mSamplesFilePosition, 0);
        if (mSampleFormat == 3) field<s32>(state, 0x2C) = 1;
    }
    s32 bufferOffset = 0;
    field<s32>(state, 0x20) = 0;
    field<s32>(state, 0x24) = 1;
    field<s32>(state, 0x38) = mSamplePosition;
    for (;;) {
        nw::snd::internal::driver::StreamDataInfoDetail* dataInfo3 = mDataInfo;
        if ((s32)mLoadingBlockIndex != (s32)mLastBlockIndex) {
            blockSampleCount = dataInfo3->mBlockSampleCount;
            blockSize = dataInfo3->mBlockSize;
        } else {
            blockSampleCount = dataInfo3->mLastBlockSampleCount;
            blockSize = dataInfo3->mLastBlockSize;
        }
        s32 sampleInBlock = mSamplePosition % (u32)dataInfo3->mBlockSampleCount;
        offsetInBlock = sampleInBlock;
        s32 alignedSampleInBlock = mSampleFormat != 3 ? sampleInBlock : (s32)(((u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)offsetInBlock * (u32)0x49249249)) >> 32) >> 2) * 7 << 1);
        if (field<s32>(state, 0x24) != 0) {
            s32 needsContext = field<s32>(state, 0x2C);
            field<s32>(state, 0x3C) = offsetInBlock - alignedSampleInBlock;
            if (needsContext != 0) {
                nw::snd::internal::ArchiveFileStream* fileStream2 = mFileStream;
                s32 filePosition = fileStream2->getPosition();
                isSucceeded = readSeekInfo((u16*)history1, (u16*)history2, mLoadingBlockIndex, mChannelCount);
                if (!isSucceeded) return isSucceeded;
                nw::snd::internal::ArchiveFileStream* fileStream3 = mFileStream;
                fileStream3->seek(filePosition, 0);
                u32 channelCount = mChannelCount;
                if ((s32)channelCount != 0) {
                    s32 nextHistory1 = (s32)history1;
                    s32 nextHistory2 = (s32)history2;
                    s32 i = 0;
                    do {
                        u16 channelHistory1 = field<u16>(nextHistory1, 0x0);
                        nextHistory1 += 2;
                        channelCount = (s32)channelCount - 1;
                        s16* p = &mAdpcmInfos[2].mParam.mCoefs[i * 3 + 7];
                        i++;
                        p[126] = channelHistory1;
                        u16 channelHistory2 = field<u16>(nextHistory2, 0x0);
                        nextHistory2 += 2;
                        p[127] = channelHistory2;
                    } while ((s32)channelCount != 0);
                }
            }
        }
        field<s32>(state, 0x18) = nw::snd::internal::Util::getByteBySample(alignedSampleInBlock, mSampleFormat);
        u32 v22 = mChannelCount;
        s32 j = 0;
        s32 copySize = blockSize - field<s32>(state, 0x18);
        field<s32>(state, 0x8) = blockSampleCount - offsetInBlock;
        if ((s32)v22 != 0) {
            while (!mPlayer->mIsFinalizing) {
                u32 channelCount2 = mChannelCount;
                s32 readChannelNum = channelCount2 < (u32)(j + 2) ? (s32)(channelCount2 - j) : 2;
                nw::snd::internal::ArchiveFileStream* fileStream4 = mFileStream;
                s32 readSize = fileStream4->read((void*)sStreamLoadBuffer, blockSize * readChannelNum);
                if (readSize != blockSize * readChannelNum) break;
                s32 k = 0;
                if (readChannelNum != 0) {
                    s32 needsContextOffset = field<s32>(state, 0x24) & field<s32>(state, 0x2C);
                    do {
                        u8* channelBlock = &sStreamLoadBuffer[blockSize * k];
                        field<s32>(state, 0x10) = (s32)((u8*)buffers[j] + bufferOffset);
                        memcpy((void*)field<s32>(state, 0x10), &channelBlock[field<s32>(state, 0x18)], copySize);
                        nn::dsp::flushBuffer((S_003D2908*)field<s32>(state, 0x10), copySize);
                        if (needsContextOffset != 0) {
                            nn::snd::AdpcmContext* adpcmContext = &mAdpcmContexts[j];
                            adpcmContext->mPredictorScale = *channelBlock;
                            nw::snd::internal::driver::MultiVoice::calcOffsetAdpcmContext(adpcmContext, &mAdpcmInfos[j].mParam, offsetInBlock, (s32)channelBlock);
                        }
                        k++;
                        j++;
                    } while ((u32)k < (u32)readChannelNum);
                }
                if ((u32)j >= mChannelCount) goto L103;
            }
            isSucceeded = false;
            return isSucceeded;
        }
    L103:;
        s32 loadedSamples = field<s32>(state, 0x8);
        u32 samplePosition = mSamplePosition;
        u32 loadingBlockIndex = mLoadingBlockIndex;
        field<s32>(state, 0x20) += loadedSamples;
        u32 regionEnd2 = mRegionEnd;
        mSamplePosition = samplePosition + loadedSamples;
        bufferOffset += copySize;
        mLoadingBlockIndex = (s32)loadingBlockIndex + 1;
        if ((s32)(samplePosition + loadedSamples) != (s32)regionEnd2) {
            field<s32>(state, 0x24) = 0;
            if (field<s32>(state, 0x20) == 0) continue;
            break;
        }
        nw::snd::internal::driver::StreamDataInfoDetail* dataInfo4 = mDataInfo;
        if (!dataInfo4->mIsLoop) {
            void* regionCallback2 = mRegionCallback;
            if (regionCallback2) {
                offsetInBlock = mRegionIndex;
                s32 hasFollowingRegion = ((s32 (*)(s32, s32))regionCallback2)((s32)&offsetInBlock, (s32)mRegionCallbackArg);
                if (hasFollowingRegion != 0) {
                    mRegionIndex = offsetInBlock;
                    s32 sampleCount = mDataInfo->mSampleCount;
                    mRegionStart = 0;
                    mRegionEnd = sampleCount;
                    mSamplePosition = 0;
                    goto L12F;
                }
            }
            mSamplePosition = mRegionEnd;
            mIsLoadFinished = true;
            break;
        }
        mRegionStart = dataInfo4->mLoopStart;
        mRegionEnd = mDataInfo->mSampleCount;
        mSamplePosition = mRegionStart;
    L12F:;
        field<s32>(state, 0x34)++;
        nw::snd::internal::driver::StreamDataInfoDetail* dataInfo5 = mDataInfo;
        s32 nextBlockIndex = mSamplePosition / (u32)dataInfo5->mBlockSampleCount;
        mLoadingBlockIndex = nextBlockIndex;
        nw::snd::internal::ArchiveFileStream* fileStream5 = mFileStream;
        fileStream5->seek(dataInfo5->mBlockSize * mChannelCount * nextBlockIndex + mSamplesFilePosition, 0);
        break;
        return isSucceeded;
    }
    if (mSampleFormat == 3) {
        if (field<s32>(state, 0x38) == 0) {
            u32 channelCount3 = mChannelCount;
            if ((s32)channelCount3 != 0) {
                s32 v40 = channelCount3 & 1;
                if (v40 == 1) command->mAdpcmContexts[0] = &mAdpcmInfos[0].mContext;
                while (mChannelCount > (u32)v40) {
                    s32 v41 = (s32)((u8*)this + v40 * 44);
                    s32 v42 = (s32)((u8*)command + v40 * 4);
                    field<s32>(v42, 0x24) = v41 + 0xABA;
                    field<s32>(v42, 0x28) = v41 + 0xAE6;
                    v40 += 2;
                }
            }
        } else {
            nw::snd::internal::driver::StreamDataInfoDetail* dataInfo6 = mDataInfo;
            if (!dataInfo6->mIsLoop || dataInfo6->mLoopStart != field<s32>(state, 0x38)) {
                u32 channelCount4 = mChannelCount;
                if (startOffset == 0) {
                    if ((s32)channelCount4 != 0) {
                        s32 v43 = channelCount4 & 1;
                        if (v43 == 1) command->mAdpcmContexts[0] = NULL;
                        while (mChannelCount > (u32)v43) {
                            s32 v44 = (s32)((u8*)command + v43 * 4);
                            v43 += 2;
                            field<s32>(v44, 0x24) = 0;
                            field<s32>(v44, 0x28) = 0;
                        }
                    }
                } else if ((s32)channelCount4 != 0) {
                    s32 v45 = channelCount4 & 1;
                    if (v45 == 1) command->mAdpcmContexts[0] = &mAdpcmContexts[0];
                    while (mChannelCount > (u32)v45) {
                        s32 v46 = (s32)((u8*)this + v45 * 6);
                        s32 v47 = (s32)((u8*)command + v45 * 4);
                        field<s32>(v47, 0x24) = v46 + 0xBFA;
                        field<s32>(v47, 0x28) = v46 + 0xC00;
                        v45 += 2;
                    }
                }
            } else {
                u32 channelCount5 = mChannelCount;
                if ((s32)channelCount5 != 0) {
                    s32 v48 = channelCount5 & 1;
                    if (v48 == 1) command->mAdpcmContexts[0] = &mAdpcmInfos[0].mLoopContext;
                    while (mChannelCount > (u32)v48) {
                        s32 v49 = (s32)((u8*)command + v48 * 4);
                        s32 v50 = v48 * 0xB;
                        v48 += 2;
                        s32 v51 = (s32)((u8*)this + v50 * 4);
                        field<s32>(v49, 0x24) = v51 + 0xAC0;
                        field<s32>(v49, 0x28) = v51 + 0xAEC;
                    }
                }
            }
        }
    } else {
        u32 channelCount6 = mChannelCount;
        if ((s32)channelCount6 != 0) {
            s32 v52 = channelCount6 & 1;
            if (v52 == 1) command->mAdpcmContexts[0] = NULL;
            while (mChannelCount > (u32)v52) {
                s32 v53 = (s32)((u8*)command + v52 * 4);
                v52 += 2;
                field<s32>(v53, 0x24) = 0;
                field<s32>(v53, 0x28) = 0;
            }
        }
    }
    command->mBlockIndex = blockIndex;
    command->mSampleCount = field<s32>(state, 0x20);
    command->mStartSample = field<s32>(state, 0x38);
    command->mStartOffset = field<s32>(state, 0x3C);
    command->mLoopCount = field<s32>(state, 0x34);
    command->mIsLastBlock = mIsLoadFinished;
    return true;
}

bool nw::snd::internal::driver::StreamSoundLoader::loadDecoderData(nw::snd::internal::driver::StreamDataLoadedCommand* command, void** buffers, s32 blockIndex, s32 startOffset)
{
    s32 channelBuffers[9];
    s32 blockSampleNum;
    u32 loopStartBlockIndex2;
    nw::snd::internal::ArchiveFileStream* fileStream5;
    f32 samplePosition;
    s32 filePosition;
    nw::snd::internal::ArchiveFileStream* fileStream6;
    s32 isSucceeded;
    u32 samplePosition2;
    u32 loadingBlockIndex;
    u32 lastBlockIndex;
    u32 channelCount3;
    s32 offsetInBlock = 0;
    s32 loopCount = offsetInBlock;
    s32 remainingSamples = startOffset;
    u32 blockToLoad = mLoadingBlockIndex;
    u32 lastBlock = mLastBlockIndex;
    nw::snd::internal::driver::StreamDataInfoDetail* dataInfo = mDataInfo;
    if ((s32)blockToLoad == (s32)lastBlock) {
        blockSampleNum = dataInfo->mLastBlockSampleCount;
    } else {
        blockSampleNum = dataInfo->mBlockSampleCount;
        if (blockToLoad > lastBlock && dataInfo->mIsLoop) {
            mLoadingBlockIndex = mLoopStartBlockIndex;
            nw::snd::internal::ArchiveFileStream* fileStream = mFileStream;
            fileStream->seek(mLoopStartFilePosition, 0);
            if ((s32)mLoopStartBlockIndex != 0) {
                u32 channelCount = mChannelCount;
                if ((s32)channelCount != 0) {
                    s32 v7 = channelCount & 1;
                    s32 v8 = 0;
                    if (v7 == 1) {
                        v8 = 1;
                        channelBuffers[0] = (s32)*buffers;
                    }
                    if (channelCount > (u32)v7) {
                        do {
                            v7 += 2;
                            channelBuffers[v8] = (s32)buffers[v8];
                            channelBuffers[v8 + 1] = (s32)buffers[v8 + 1];
                            v8 += 2;
                        } while (mChannelCount > (u32)v7);
                    }
                }
                nw::snd::internal::driver::StreamDecoder* sStreamDecoder2 = sStreamDecoder;
                isSucceeded = vcall<s32>(sStreamDecoder2, 0x10, (s32)mFileStream, mChannelCount, (s32)channelBuffers);
                if (isSucceeded == 0) return isSucceeded;
            }
            mSamplePosition = mDataInfo->mLoopStart;
            mIsLoopJumped = true;
        }
    }
    if (remainingSamples == 0) {
        if (mIsLoopJumped) offsetInBlock = mLoopStartBlockOffset;
    } else {
        u32 regionEnd = mRegionEnd;
        if (mSamplePosition + remainingSamples >= regionEnd) {
            for (;;) {
                remainingSamples = remainingSamples - (regionEnd - mSamplePosition);
                nw::snd::internal::driver::StreamDataInfoDetail* dataInfo2 = mDataInfo;
                if (!dataInfo2->mIsLoop) {
                    void* regionCallback = mRegionCallback;
                    if (!regionCallback) break;
                    channelBuffers[0] = mRegionIndex;
                    if (((s32 (*)(s32, s32))regionCallback)((s32)channelBuffers, (s32)mRegionCallbackArg) == 0) break;
                    mRegionIndex = channelBuffers[0];
                    mRegionEnd = mDataInfo->mSampleCount;
                    mRegionStart = 0;
                    mSamplePosition = 0;
                } else {
                    mRegionStart = dataInfo2->mLoopStart;
                    mRegionEnd = mDataInfo->mSampleCount;
                    mSamplePosition = mRegionStart;
                }
                regionEnd = mRegionEnd;
                loopCount++;
                if (mSamplePosition + remainingSamples < regionEnd) goto L72;
            }
            mSamplePosition = mRegionEnd;
            mIsLoadFinished = true;
            command->mSampleCount = 0;
            goto L114;
        }
    L72:;
        s32 startSample = remainingSamples + mSamplePosition;
        mSamplePosition = startSample;
        nw::snd::internal::driver::StreamDataInfoDetail* dataInfo3 = mDataInfo;
        s32 startBlockIndex = (u32)startSample / (u32)dataInfo3->mBlockSampleCount;
        mLoadingBlockIndex = startBlockIndex;
        offsetInBlock = startSample - startBlockIndex * dataInfo3->mBlockSampleCount;
        nw::snd::internal::ArchiveFileStream* fileStream2 = mFileStream;
        fileStream2->seek(0, 0);
        for (s32 i = 0; mLoadingBlockIndex > (u32)i; i++) {
            u32 loopStartBlockIndex = mLoopStartBlockIndex;
            if ((s32)loopStartBlockIndex != 0 && (s32)((s32)loopStartBlockIndex - 1) == i) {
                nw::snd::internal::ArchiveFileStream* fileStream3 = mFileStream;
                mLoopStartFilePosition = fileStream3->getPosition();
            }
            nw::snd::internal::driver::StreamDecoder* sStreamDecoder3 = sStreamDecoder;
            vcall<void>(sStreamDecoder3, 0xC, (s32)mFileStream);
        }
    }
    loopStartBlockIndex2 = mLoopStartBlockIndex;
    if ((s32)loopStartBlockIndex2 != 0 && (s32)mLoadingBlockIndex == (s32)((s32)loopStartBlockIndex2 - 1)) {
        nw::snd::internal::ArchiveFileStream* fileStream4 = mFileStream;
        mLoopStartFilePosition = fileStream4->getPosition();
    }
    fileStream5 = mFileStream;
    samplePosition = flt(mSamplePosition);
    filePosition = fileStream5->getPosition();
    fileStream6 = mFileStream;
    if ((u32)filePosition >= (u32)fileStream6->getSize()) {
        blockSampleNum = 0;
    } else if (blockSampleNum != 0) {
        u32 channelCount2 = mChannelCount;
        if ((s32)channelCount2 != 0) {
            s32 v19 = channelCount2 & 1;
            s32 v20 = 0;
            if (v19 == 1) {
                v20 = 1;
                channelBuffers[0] = (s32)*buffers;
            }
            if (channelCount2 > (u32)v19) {
                do {
                    v19 += 2;
                    channelBuffers[v20] = (s32)buffers[v20];
                    channelBuffers[v20 + 1] = (s32)buffers[v20 + 1];
                    v20 += 2;
                } while (mChannelCount > (u32)v19);
            }
        }
        nw::snd::internal::driver::StreamDecoder* sStreamDecoder4 = sStreamDecoder;
        isSucceeded = vcall<s32>(sStreamDecoder4, 0x10, (s32)mFileStream, mChannelCount, (s32)channelBuffers);
        if (isSucceeded == 0) return isSucceeded;
        nw::snd::internal::ArchiveFileStream* fileStream7 = mFileStream;
        s32 newFilePosition = fileStream7->getPosition();
        nw::snd::internal::ArchiveFileStream* fileStream8 = mFileStream;
        if ((u32)fileStream8->getSize() <= (u32)newFilePosition) mLastBlockIndex = mLoadingBlockIndex;
    }
    samplePosition2 = mSamplePosition;
    loadingBlockIndex = mLoadingBlockIndex;
    lastBlockIndex = mLastBlockIndex;
    mIsLoopJumped = false;
    mLoadingBlockIndex = (s32)loadingBlockIndex + 1;
    mSamplePosition = samplePosition2 + blockSampleNum;
    if ((s32)loadingBlockIndex + 1 > lastBlockIndex && !mDataInfo->mIsLoop) mIsLoadFinished = true;
    channelCount3 = mChannelCount;
    if ((s32)channelCount3 != 0) {
        s32 v23 = channelCount3 & 1;
        if (v23 == 1) command->mAdpcmContexts[0] = NULL;
        while (mChannelCount > (u32)v23) {
            s32 v24 = (s32)((u8*)command + v23 * 4);
            v23 += 2;
            field<s32>(v24, 0x24) = 0;
            field<s32>(v24, 0x28) = 0;
        }
    }
    command->mBlockIndex = blockIndex;
    command->mSampleCount = blockSampleNum;
    (f32&)command->mStartSample = samplePosition;
    command->mLoopCount = loopCount;
    command->mStartOffset = offsetInBlock;
    command->mIsLastBlock = mIsLoadFinished;
L114:;
    isSucceeded = 1;
    return isSucceeded;
}
