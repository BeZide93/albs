#include "Sound/StreamHeaderLoadTask.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/Sound/BlockReference.hpp"
#include "Library/Sound/StreamAdpcmInfo.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// 0: 8 bits, 1: 16 bits, 3: ADPCM.
u8 nw::snd::internal::getSampleFormat(u8 encoding)
{
    if (encoding != 0 && encoding != 1) encoding = 3;
    return encoding;
}

bool nw::snd::internal::driver::StreamSoundLoader::loadFileHeader(void* buffer, u32 size)
{
    nw::snd::internal::StreamSoundFileInfo info;
    u8 headerBuffer[0x60];
    void* header = (void*)((s32)headerBuffer + 0x1F & ~0x1F);
    bool isSucceeded;
    nw::snd::internal::ArchiveFileStream* headerStream = mHeaderStream;
    headerStream->seek(0, 0);
    nw::snd::internal::ArchiveFileStream* headerStream2 = mHeaderStream;
    if (headerStream2->read(header, 64) == 64) {
        nw::snd::internal::StreamSoundFileReader reader;
        isSucceeded = reader.isValidFileHeader(header);
        if (!isSucceeded) return isSucceeded;
        s32 infoBlockOffset_ = ((nw::snd::internal::StreamSoundFileHeader*)header)->getInfoBlockOffset();
        s32 headerSize = infoBlockOffset_ + ((nw::snd::internal::StreamSoundFileHeader*)header)->getInfoBlockSize();
        if ((u32)headerSize <= size) {
            nw::snd::internal::ArchiveFileStream* headerStream3 = mHeaderStream;
            headerStream3->seek(0, 0);
            nw::snd::internal::ArchiveFileStream* headerStream4 = mHeaderStream;
            if (headerStream4->read(buffer, headerSize) == headerSize) {
                mReader.initialize(buffer);
                isSucceeded = mReader.readStreamSoundInfo(&info);
                if (!isSucceeded) return isSucceeded;
                if (nw::snd::internal::getSampleFormat(info.mEncoding) == 3) {
                    nw::snd::internal::StreamSoundFileHeader* file = mReader.mFile;
                    if (file) file = (nw::snd::internal::StreamSoundFileHeader*)file->getSeekBlockOffset();
                    mSeekBlockOffset = (s32)file;
                }
                return true;
            }
        }
    }
    isSucceeded = false;
    return isSucceeded;
}

void nw::snd::internal::StreamSoundFileReader::initialize(void* file)
{
    if (field<s32>(file, 0x0) == 0x4D545343 && (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFE000000) <= 0x20000) {
        mFile = (nw::snd::internal::StreamSoundFileHeader*)file;
        mInfoBlock = (nw::snd::internal::StreamSoundFileInfoBlock*)((u8*)file + ((nw::snd::internal::StreamSoundFileHeader*)file)->getInfoBlockOffset() + 0x8);
    }
}

void nw::snd::internal::driver::StreamSoundLoader::finalizeReader()
{
    mReader.finalize();
}

void nw::snd::internal::StreamSoundFileReader::finalize()
{
    mFile = NULL;
    mInfoBlock = NULL;
}

nw::snd::internal::StreamSoundFileReader::StreamSoundFileReader()
{
    mFile = NULL;
    mInfoBlock = NULL;
}

bool nw::snd::internal::driver::StreamSoundLoader::loadHeader(nw::snd::internal::driver::StreamHeaderLoadedCommand* command)
{
    s32 region[2];
    s32 info[16];
    nn::snd::AdpcmContext loopContext;
    nw::snd::internal::AdpcmChannelInfo adpcmInfo;
    s32 sampleCount;
    bool isSucceeded = loadFileHeader((void*)sStreamLoadBuffer, 0x4000);
    if (isSucceeded) {
        nw::snd::internal::driver::StreamSoundPlayer* player = mPlayer;
        field<s32>(&adpcmInfo, 0x0) = (s32)&mReader;
        command->mPlayer = player;
        command->mAssignNumber = mAssignNumber;
        isSucceeded = readStreamSoundInfo((nw::snd::internal::StreamSoundFileInfo*)((s32)info + 8));
        if (isSucceeded) {
            u32 channelCount = getFileChannelCount();
            mDataInfo->mChannelCount = channelCount;
            mDataInfo->mSampleFormat = nw::snd::internal::getSampleFormat(field<u8>(info, 0x8));
            mDataInfo->mSampleRate = field<s32>(info, 0xC);
            s32 isLoop = field<u8>(info, 0x9);
            nw::snd::internal::driver::StreamDataInfoDetail* dataInfo = mDataInfo;
            if (isLoop != 0) isLoop = 1;
            dataInfo->mIsLoop = isLoop;
            mDataInfo->mLoopStart = field<s32>(info, 0x10);
            mDataInfo->mSampleCount = field<s32>(info, 0x14);
            mDataInfo->mBlockSampleCount = field<s32>(info, 0x20);
            mDataInfo->mBlockSize = field<s32>(info, 0x1C);
            mDataInfo->mLastBlockSize = field<s32>(info, 0x2C);
            mDataInfo->mLastBlockSampleCount = field<s32>(info, 0x28);
            if (((nw::snd::internal::StreamSoundFileReader*)field<s32>(&adpcmInfo, 0x0))->isTrackInfoAvailable()) {
                nw::snd::internal::StreamTrackInfoTable* trackInfoTable = ((nw::snd::internal::StreamSoundFileInfoBlock*)field<s32>(field<s32>(&adpcmInfo, 0x0), 0x4))->getTrackInfoTable();
                u32 count = trackInfoTable->mCount;
                s32 i = 0;
                if (count > 4) {
                    count = 4;
                } else if ((s32)count == 0) {
                    goto L8E;
                }
                do {
                    field<u8>(info, 0x0) = 0;
                    field<u8>(info, 0x1) = 0;
                    field<u8>(info, 0x2) = 0;
                    field<u8>(info, 0x3) = 0;
                    field<u8>(info, 0x4) = 0;
                    field<u16>(info, 0x5) = 0;
                    isSucceeded = ((nw::snd::internal::StreamSoundFileReader*)field<s32>(&adpcmInfo, 0x0))->readTrackInfo((nw::snd::internal::StreamSoundTrackInfo*)info, i);
                    if (!isSucceeded) return isSucceeded;
                    s32 trackOffset = i * 0xD;
                    field<u8>(mDataInfo, trackOffset + 0x34) = field<u8>(info, 0x0);
                    field<u8>(mDataInfo, trackOffset + 0x35) = field<u8>(info, 0x1);
                    field<u8>(mDataInfo, trackOffset + 0x36) = field<u8>(info, 0x2);
                    field<u8>(mDataInfo, trackOffset + 0x37) = field<u8>(info, 0x3);
                    field<u8>(mDataInfo, trackOffset + 0x3E) = field<u8>(info, 0x4);
                    s32 j = 0;
                    if (field<u8>(info, 0x4) > 0) {
                        do {
                            s32 v9 = j + 0x3F;
                            u8 v10 = field<u8>(info, j + 0x5);
                            j++;
                            field<u8>(mDataInfo, trackOffset + v9) = v10;
                        } while (field<u8>(info, 0x4) > j);
                    }
                    field<u8>(mDataInfo, trackOffset + 0x38) = 0x7F;
                    i++;
                    mDataInfo->mTrackInfos[0].mFxSends[trackOffset] = 0;
                    mDataInfo->mTrackInfos[0].mFxSends[trackOffset + 1] = 0;
                    field<u8>(mDataInfo, trackOffset + 0x3B) = 64;
                    field<u8>(mDataInfo, trackOffset + 0x3C) = 0;
                    field<u8>(mDataInfo, trackOffset + 0x3D) = 0;
                } while ((u32)i < count);
            }
        L8E:;
            u8 sampleFormat = mDataInfo->mSampleFormat;
            mSampleFormat = sampleFormat;
            if (sampleFormat == 3) {
                s32 k = 0;
                if ((s32)channelCount != 0) {
                    do {
                        isSucceeded = readAdpcmInfo(&adpcmInfo, &loopContext, k);
                        if (!isSucceeded) return isSucceeded;
                        nw::snd::internal::driver::StreamAdpcmInfo* streamAdpcmInfo = &mAdpcmInfos[k];
                        memcpy(streamAdpcmInfo, &adpcmInfo, 32);
                        s32 commandSlot = (s32)((u8*)command + k * 4);
                        k++;
                        streamAdpcmInfo->mContext.mPredictorScale = adpcmInfo.mContext.mPredictorScale;
                        streamAdpcmInfo->mContext.mPreviousSample = (u16)adpcmInfo.mContext.mPreviousSample;
                        streamAdpcmInfo->mContext.mSecondPreviousSample = (u16)adpcmInfo.mContext.mSecondPreviousSample;
                        streamAdpcmInfo->mLoopContext.mPredictorScale = loopContext.mPredictorScale;
                        streamAdpcmInfo->mLoopContext.mPreviousSample = (u16)loopContext.mPreviousSample;
                        streamAdpcmInfo->mLoopContext.mSecondPreviousSample = (u16)loopContext.mSecondPreviousSample;
                        field<s32>(commandSlot, 0x18) = (s32)streamAdpcmInfo;
                    } while (channelCount > (u32)k);
                }
            } else if ((s32)channelCount != 0) {
                s32 v15 = channelCount & 1;
                s32 v16 = 0;
                if (v15 == 1) {
                    v16 = 1;
                    command->mAdpcmInfos[0] = NULL;
                }
                while ((u32)v15 < channelCount) {
                    v15 += 2;
                    s32 v17 = (s32)((u8*)command + v16 * 4 + 0x4);
                    command->mAdpcmInfos[v16] = NULL;
                    v16 += 2;
                    field<s32>(v17, 0x18) = 0;
                }
            }
            nw::snd::internal::StreamSoundFileHeader* file = mReader.mFile;
            if (file) file = (nw::snd::internal::StreamSoundFileHeader*)file->getDataBlockOffset();
            s32 samplesPosition = (s32)((u8*)file + field<s32>(info, 0x3C) + 0x8);
            s32 lastBlockIndex = (u32)(field<s32>(info, 0x14) - 1) / (u32)field<s32>(info, 0x20);
            s32 loopStartBlockIndex = (u32)field<s32>(info, 0x10) / (u32)field<s32>(info, 0x20);
            s32 loopStartPosition = field<s32>(info, 0x1C) * (channelCount * loopStartBlockIndex) + samplesPosition;
            nw::snd::internal::ArchiveFileStream* fileStream = mFileStream;
            fileStream->seek(samplesPosition, 0);
            mLoopStartBlockIndex = loopStartBlockIndex;
            mLastBlockIndex = lastBlockIndex;
            mSamplesFilePosition = samplesPosition;
            mLoopStartFilePosition = loopStartPosition;
            mLoopStartBlockOffset = 0;
            void* regionCallback = mRegionCallback;
            if (!regionCallback) {
                mRegionStart = 0;
                sampleCount = field<s32>(info, 0x14);
            } else {
                field<s32>(region, 0x0) = 0;
                isSucceeded = ((s32 (*)(s32, s32))regionCallback)((s32)region, (s32)mRegionCallbackArg);
                if (!isSucceeded) return isSucceeded;
                mRegionIndex = field<s32>(region, 0x0);
                sampleCount = mDataInfo->mSampleCount;
                mRegionStart = 0;
            }
            mRegionEnd = sampleCount;
            mSamplePosition = 0;
            finalizeReader();
            isSucceeded = true;
        }
    }
    return isSucceeded;
}

bool nw::snd::internal::driver::StreamSoundLoader::loadDecoderHeader(nw::snd::internal::driver::StreamHeaderLoadedCommand* command)
{
    s32 region[7];
    s32 streamInfo[4];
    s32 isSucceeded = (s32)sStreamDecoder;
    if (isSucceeded != 0) {
        isSucceeded = vcall<s32>(isSucceeded, 0x8, (s32)mFileStream, (s32)streamInfo);
        if (isSucceeded != 0) {
            command->mPlayer = mPlayer;
            command->mAssignNumber = mAssignNumber;
            s32 channelCount = field<s32>(streamInfo, 0x0);
            mDataInfo->mChannelCount = channelCount;
            mDataInfo->mTrackCount = 1;
            mDataInfo->mSampleFormat = 1;
            mDataInfo->mSampleRate = field<s32>(streamInfo, 0x4);
            mDataInfo->mIsLoop = mIsLoop;
            mDataInfo->mLoopStart = mLoopStart;
            mDataInfo->mSampleCount = mLoopEnd;
            mDataInfo->mBlockSampleCount = field<s32>(streamInfo, 0x8);
            mDataInfo->mBlockSize = 0x800;
            mDataInfo->mLastBlockSize = 0x800;
            mDataInfo->mPitch = mPitch;
            mDataInfo->mMainSend = mMainSend;
            mDataInfo->mFxSends[0] = mFxSends[0];
            mDataInfo->mFxSends[1] = mFxSends[1];
            if (channelCount != 0) {
                s32 clearedNum = channelCount & 1;
                s32 clearedIndex = 0;
                if (clearedNum == 1) {
                    clearedIndex = 1;
                    command->mAdpcmInfos[0] = NULL;
                }
                while ((u32)clearedNum < (u32)channelCount) {
                    clearedNum += 2;
                    s32 v5 = (s32)((u8*)command + clearedIndex * 4 + 0x4);
                    command->mAdpcmInfos[clearedIndex] = NULL;
                    clearedIndex += 2;
                    field<s32>(v5, 0x18) = 0;
                }
            }
            nw::snd::internal::driver::StreamDataInfoDetail* dataInfo = mDataInfo;
            s32 blockSampleCount = dataInfo->mBlockSampleCount;
            s32 loopStart = dataInfo->mLoopStart;
            s32 sampleCount = dataInfo->mSampleCount;
            s32 lastBlockIndex = (u32)(sampleCount - 1) / (u32)blockSampleCount;
            dataInfo->mLastBlockSampleCount = dataInfo->mIsLoop ? sampleCount - blockSampleCount * lastBlockIndex : 0x400;
            mDataInfo->mTrackInfos[0].mVolume = 0x7F;
            mDataInfo->mTrackInfos[0].mPan = 64;
            mDataInfo->mTrackInfos[0].mSurroundPan = 0;
            mDataInfo->mTrackInfos[0].mSurroundMode = 3;
            mDataInfo->mTrackInfos[0].mChannelCount = channelCount;
            s32 i = 0;
            if (channelCount != 0) {
                do {
                    s32 v7 = i;
                    s32 v8 = i + 0x3F;
                    i++;
                    field<u8>(mDataInfo, v8) = v7;
                } while ((u32)channelCount > (u32)i);
            }
            mDataInfo->mTrackInfos[0].mMainSend = 0x7F;
            mDataInfo->mTrackInfos[0].mFxSends[0] = 0;
            mDataInfo->mTrackInfos[0].mFxSends[1] = 0;
            mDataInfo->mTrackInfos[0].mLowPassFreq = 64;
            mDataInfo->mTrackInfos[0].mBiquadFilterType = 0;
            mDataInfo->mTrackInfos[0].mBiquadFilterValue = 0;
            mLoopStartBlockOffset = loopStart - blockSampleCount * ((u32)loopStart / (u32)blockSampleCount);
            mLastBlockIndex = lastBlockIndex;
            mLoopStartBlockIndex = (u32)loopStart / (u32)blockSampleCount;
            void* regionCallback = mRegionCallback;
            if (!regionCallback) {
                mRegionEnd = mLoopEnd;
                mRegionStart = 0;
            } else {
                field<s32>(region, 0x0) = 0;
                isSucceeded = ((s32 (*)(s32, s32))regionCallback)((s32)region, (s32)mRegionCallbackArg);
                if (isSucceeded == 0) return isSucceeded;
                mRegionIndex = field<s32>(region, 0x0);
                mRegionEnd = mDataInfo->mSampleCount;
                mRegionStart = 0;
            }
            isSucceeded = 1;
            mSamplePosition = 0;
        }
    }
    return isSucceeded;
}

void nw::snd::internal::driver::StreamHeaderLoadTask::execute()
{
    bool isSucceeded;
    nw::snd::internal::driver::StreamSoundLoader* loader = mLoader;
    nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
    nw::snd::internal::Command* command = instanceForTaskThread->allocCommand(0xF);
    command->mEndIndex = instanceForTaskThread->mWriteIndex;
    command->mId = cDriverCommandId_StreamHeaderLoaded;
    u8 streamType = loader->mStreamType;
    if (streamType == 0) {
        isSucceeded = loader->loadHeader((nw::snd::internal::driver::StreamHeaderLoadedCommand*)command);
    } else if (streamType != 1) {
        isSucceeded = false;
    } else {
        isSucceeded = loader->loadDecoderHeader((nw::snd::internal::driver::StreamHeaderLoadedCommand*)command);
    }
    field<u8>(command, 0x14) = isSucceeded;
    instanceForTaskThread->pushCommand(command);
    instanceForTaskThread->flushCommand(true);
}

static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

s32 nw::snd::internal::StreamSoundFileHeader::getInfoBlockSize()
{
    return findBlock(mBlocks, 3, 0x4000)->mSize;
}

s32 nw::snd::internal::StreamSoundFileHeader::getDataBlockOffset()
{
    return findBlock(mBlocks, 3, 0x4002)->mOffset;
}

s32 nw::snd::internal::StreamSoundFileHeader::getInfoBlockOffset()
{
    return findBlock(mBlocks, 3, 0x4000)->mOffset;
}

s32 nw::snd::internal::StreamSoundFileHeader::getSeekBlockOffset()
{
    return findBlock(mBlocks, 3, 0x4001)->mOffset;
}

void* nw::snd::internal::StreamChannelInfoRecord::getAdpcmInfo()
{
    return mAdpcmInfoType == 0x300 ? (u8*)this + mAdpcmInfoOffset : NULL;
}

nw::snd::internal::StreamTrackInfoTable* nw::snd::internal::StreamSoundFileInfoBlock::getTrackInfoTable()
{
    return mTrackTableType - 0x100 == 1 ? (nw::snd::internal::StreamTrackInfoTable*)((u8*)this + mTrackTableOffset) : NULL;
}

nw::snd::internal::StreamSoundFileInfo* nw::snd::internal::StreamSoundFileInfoBlock::getStreamSoundInfo()
{
    return mStreamInfoType == 0x4100 ? (nw::snd::internal::StreamSoundFileInfo*)((u8*)this + mStreamInfoOffset) : NULL;
}

nw::snd::internal::StreamChannelInfoTable* nw::snd::internal::StreamSoundFileInfoBlock::getChannelInfoTable()
{
    return mChannelTableType - 0x100 == 1 ? (nw::snd::internal::StreamChannelInfoTable*)((u8*)this + mChannelTableOffset) : NULL;
}

void* nw::snd::internal::StreamTrackInfoTable::getTrackInfo(s32 index)
{
    s32 info;
    if (mCount > (u32)index) {
        s32 entry = (s32)((u8*)this + index * 8);
        if (field<u16>(entry, 0x4) == 0x4101) {
            info = (s32)((u8*)this + field<s32>(entry, 0x8));
            return (void*)info;
        }
    }
    info = 0;
    return (void*)info;
}

nw::snd::internal::StreamChannelInfoRecord* nw::snd::internal::StreamChannelInfoTable::getChannelInfo(s32 index)
{
    s32 info;
    if (mCount > (u32)index) {
        s32 entry = (s32)((u8*)this + index * 8);
        if (field<u16>(entry, 0x4) == 0x4102) {
            info = (s32)((u8*)this + field<s32>(entry, 0x8));
            return (nw::snd::internal::StreamChannelInfoRecord*)info;
        }
    }
    info = 0;
    return (nw::snd::internal::StreamChannelInfoRecord*)info;
}

bool nw::snd::internal::driver::StreamSoundLoader::readStreamSoundInfo(nw::snd::internal::StreamSoundFileInfo* info)
{
    if (!mReader.mFile) return false;
    mReader.readStreamSoundInfo(info);
    return true;
}

u32 nw::snd::internal::driver::StreamSoundLoader::getFileChannelCount()
{
    if (!mReader.mFile) return 0;
    nw::snd::internal::StreamChannelInfoTable* channelInfoTable = mReader.mInfoBlock->getChannelInfoTable();
    return channelInfoTable->mCount;
}

bool nw::snd::internal::driver::StreamSoundLoader::readAdpcmInfo(nw::snd::internal::AdpcmChannelInfo* info, nn::snd::AdpcmContext* loopContext, s32 channel)
{
    if (!mReader.mFile) return false;
    mReader.readAdpcmInfo(info, loopContext, channel);
    return true;
}

bool nw::snd::internal::StreamSoundFileReader::isValidFileHeader(void* file)
{
    return field<s32>(file, 0x0) == 0x4D545343 ? ((u32)(field<s32>(file, 0x8) + (s32)(s32)0xFE000000) <= 0x20000 ? 1 : 0) : 0;
}

bool nw::snd::internal::StreamSoundFileReader::readStreamSoundInfo(nw::snd::internal::StreamSoundFileInfo* info)
{
    nw::snd::internal::StreamSoundFileInfo* streamSoundInfo = mInfoBlock->getStreamSoundInfo();
    f32 sampleRate = flt(streamSoundInfo->mSampleRate);
    f32 loopStart = flt(streamSoundInfo->mLoopStart);
    f32 sampleCount = flt(streamSoundInfo->mSampleCount);
    f32 blockCount = flt(streamSoundInfo->mBlockCount);
    f32 blockSize = flt(streamSoundInfo->mBlockSize);
    f32 blockSampleCount = flt(streamSoundInfo->mBlockSampleCount);
    f32 lastBlockSize = flt(streamSoundInfo->mLastBlockSize);
    field<f32>(info, 0x0) = field<f32>(streamSoundInfo, 0x0);
    (f32&)info->mSampleRate = sampleRate;
    (f32&)info->mLoopStart = loopStart;
    (f32&)info->mSampleCount = sampleCount;
    (f32&)info->mBlockCount = blockCount;
    (f32&)info->mBlockSize = blockSize;
    (f32&)info->mBlockSampleCount = blockSampleCount;
    (f32&)info->mLastBlockSize = lastBlockSize;
    f32 lastBlockPaddedSize = flt(streamSoundInfo->mLastBlockPaddedSize);
    f32 seekEntrySize = flt(streamSoundInfo->mSeekEntrySize);
    f32 seekIntervalSampleCount = flt(streamSoundInfo->mSeekIntervalSampleCount);
    f32 samplesType = flt(streamSoundInfo->mSamplesType);
    f32 samplesOffset = flt(streamSoundInfo->mSamplesOffset);
    (f32&)info->mLastBlockSampleCount = flt(streamSoundInfo->mLastBlockSampleCount);
    (f32&)info->mLastBlockPaddedSize = lastBlockPaddedSize;
    (f32&)info->mSeekEntrySize = seekEntrySize;
    (f32&)info->mSeekIntervalSampleCount = seekIntervalSampleCount;
    (f32&)info->mSamplesType = samplesType;
    (f32&)info->mSamplesOffset = samplesOffset;
    return true;
}

bool nw::snd::internal::StreamSoundFileReader::readTrackInfo(nw::snd::internal::StreamSoundTrackInfo* info, s32 index)
{
    s32 trackInfoTable = (s32)mInfoBlock->getTrackInfoTable();
    if (trackInfoTable != 0) {
        if (field<s32>(trackInfoTable, 0x0) <= index) {
            trackInfoTable = 0;
        } else {
            void* trackInfo = ((nw::snd::internal::StreamTrackInfoTable*)trackInfoTable)->getTrackInfo(index);
            info->mVolume = field<u8>(trackInfo, 0x0);
            info->mPan = field<u8>(trackInfo, 0x1);
            info->mSurroundPan = field<u8>(trackInfo, 0x2);
            info->mSurroundMode = field<u8>(trackInfo, 0x3);
            s32 channelCount = (u8)field<s32>(trackInfo, field<s32>(trackInfo, 0x8));
            s32 v2 = channelCount;
            s32 v3 = 2;
            info->mChannelCount = channelCount;
            if ((u32)v2 > (u32)v3) {
                channelCount = 2;
            } else {
                v2 = channelCount;
                v3 = 0;
            }
            s32 i = 0;
            if ((u32)v2 > (u32)v3) {
                do {
                    s32 infoBase = (s32)((u8*)info + i);
                    s32 channelIndex = (s32)((u8*)trackInfo + field<s32>(trackInfo, 0x8) + i);
                    i++;
                    field<u8>(infoBase, 0x5) = field<u8>(channelIndex, 0x4);
                } while ((u32)channelCount > (u32)i);
            }
            trackInfoTable = 1;
        }
    }
    return trackInfoTable;
}

// Files newer than version 2.1.0.0 have it no more: the sound archive has it then.
bool nw::snd::internal::StreamSoundFileReader::isTrackInfoAvailable()
{
    return mFile->mVersion <= 0x2010000 ? 1 : 0;
}

bool nw::snd::internal::StreamSoundFileReader::readAdpcmInfo(nw::snd::internal::AdpcmChannelInfo* info, nn::snd::AdpcmContext* loopContext, s32 channel)
{
    s32 adpcmInfo = (s32)mInfoBlock->getChannelInfoTable()->getChannelInfo(channel)->getAdpcmInfo();
    s32 source = adpcmInfo;
    if (source != 0) {
        memcpy(info, (void*)adpcmInfo, 0x26);
        copySixBytes(loopContext, (void*)(source + 0x26));
        adpcmInfo = 1;
    }
    return adpcmInfo;
}
