#include "Sound/Channel.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Sound/MoveValueU8.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/EnvStatus.hpp"
#include "Sound/LfoCurve.hpp"
#include "Sound/LfoTarget.hpp"
#include "Sound/MmlParser.hpp"
#include "Sound/MmlSequenceTrack.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/MultiVoiceWaveBuffer.hpp"
#include "Sound/SequenceNoteOnCallback.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern nw::snd::internal::driver::NoteOnInfo sDefaultNoteOnInfo;
extern u8 data_006BB3BC[];
extern nw::snd::internal::driver::SequenceTrack* data_006BB3D4;
extern bool sIsMmlDebugPrintEnabled;

void nw::snd::internal::driver::SequenceTrack::open()
{
    mIsNoteFinishWait = false;
    mCallStackDepth = 0;
    mWait = 0;
    mIsOpen = true;
}

void nw::snd::internal::driver::SequenceTrack::close()
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        if (channel->mIsActive) channel->release();
        channel = channel->mNext;
    }
    nw::snd::internal::driver::Channel* attachedChannel = mChannelList;
    while (attachedChannel) {
        nw::snd::internal::driver::Channel::detachCallback(attachedChannel);
        attachedChannel = attachedChannel->mNext;
    }
    mChannelList = NULL;
    mIsOpen = false;
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::SequenceTrack::noteOn(u8 key, s32 velocity, s32 length, bool isTie)
{
    nw::snd::internal::driver::NoteOnInfo noteInfo;
    u8 release;
    s32 silenceVolumeNow;
    nw::snd::internal::driver::Channel* newChannel;
    s32 programNo;
    s32 callback;
    nw::snd::internal::driver::SequenceTrack* sequenceTrack;
    u8 playerPriority;
    u8 priority;
    s32 scaledVelocity = mVelocityRange * velocity;
    nw::snd::internal::driver::Channel* noteChannel = NULL;
    s32 v2 = (s32)((join(0, scaledVelocity) + (s64)(s32)(s32)0x81020409 * scaledVelocity) >> 32);
    nw::snd::internal::driver::Channel* tiedChannel = (nw::snd::internal::driver::Channel*)isTie;
    s32 v3 = 0;
    u8* priorityAddress = &mPlayer->mPriority;
    if ((u32)(s32)tiedChannel != (u32)v3) {
        noteChannel = mChannelList;
        tiedChannel = noteChannel;
        v3 = 0;
    }
    s32 noteVelocity = (v2 >> 6) - (v2 >> 0x1F);
    if ((u32)(s32)tiedChannel != (u32)v3) {
        noteChannel->mKey = key;
        f32 velocityRatio = (f32)noteVelocity * 0.007874016f;
        noteChannel->mInitVolume = velocityRatio * velocityRatio;
    }
    if (!mIsMonophonic) {
        if (noteChannel) goto L67;
    } else {
        noteChannel = mChannelList;
        if (noteChannel) {
            if (noteChannel->mEnvelope.mStatus != cEnvStatus_Release) {
                noteChannel->mLength = length;
                noteChannel->mKey = key;
                f32 velocityRatio2 = (f32)noteVelocity * 0.007874016f;
                noteChannel->mInitVolume = velocityRatio2 * velocityRatio2;
                goto L67;
            }
            noteChannel->stop();
        }
    }
    callback = sDefaultNoteOnInfo.mCallback;
    sequenceTrack = data_006BB3D4;
    copy<5>(&noteInfo.mKey, (void*)data_006BB3BC);
    noteInfo.mCallback = callback;
    noteInfo.mCallbackArg = sequenceTrack;
    programNo = mProgramNo;
    noteInfo.mVelocity = noteVelocity;
    noteInfo.mProgramNo = programNo;
    noteInfo.mKey = key;
    noteInfo.mLength = !isTie ? length : -1;
    noteInfo.mInitPan = mInitPan;
    playerPriority = *priorityAddress;
    priority = mPriority;
    noteInfo.mCallbackArg = this;
    noteInfo.mPriority = playerPriority + priority;
    newChannel = mPlayer->noteOn(mBankIndex, &noteInfo);
    noteChannel = newChannel;
    if (!noteChannel) return newChannel;
    if (noteChannel->mKeyGroup != 0) {
        nw::snd::internal::driver::Channel* otherChannel = mChannelList;
        while (otherChannel) {
            if (otherChannel->mKeyGroup == noteChannel->mKeyGroup) {
                otherChannel->mEnvelope.setRelease(0x7E);
                otherChannel->release();
            }
            otherChannel = otherChannel->mNext;
        }
    }
    noteChannel->mNext = mChannelList;
    mChannelList = noteChannel;
L67:;
    u8 attack = mAttack;
    if (attack <= 0x7F) noteChannel->mEnvelope.setAttack(attack);
    u8 decay = mDecay;
    if (decay <= 0x7F) noteChannel->mEnvelope.setDecay(decay);
    u8 sustain = mSustain;
    if (sustain <= 0x7F) noteChannel->mEnvelope.mSustain = sustain;
    release = mRelease;
    if (release <= 0x7F) noteChannel->mEnvelope.setRelease(release);
    s16 hold = mHold;
    if (hold <= 0x7F) noteChannel->mEnvelope.setHold(hold);
    f32 sweepPitch = mSweepPitch;
    if (mIsPortamento) sweepPitch = (f32)(mPortamentoKey - key) + sweepPitch;
    u8 portamentoTime = mPortamentoTime;
    if (portamentoTime == 0) {
        noteChannel->setSweep(length, false, sweepPitch);
    } else {
        s32 sweepLength = toInt((0.0f <= sweepPitch ? sweepPitch : -sweepPitch) * (f32)(portamentoTime * portamentoTime)) >> 5;
        noteChannel->setSweep(sweepLength * 5, true, sweepPitch);
    }
    bool isSilent = mIsSilent;
    u8* silenceVolume = &noteChannel->mSilenceVolumeFrom;
    mPortamentoKey = key;
    u16 silenceCounter = field<u16>(silenceVolume, 0x4);
    u16 silenceFrames = field<u16>(silenceVolume, 0x2);
    if (silenceCounter >= silenceFrames) {
        silenceVolumeNow = silenceVolume[1];
    } else {
        u8 silenceVolumeFrom = *silenceVolume;
        silenceVolumeNow = (u8)((silenceVolume[1] - silenceVolumeFrom) * silenceCounter / silenceFrames + silenceVolumeFrom);
    }
    *silenceVolume = silenceVolumeNow;
    silenceVolume[1] = isSilent ? 0 : 0xFF;
    field<u16>(silenceVolume, 0x2) = 0;
    field<u16>(silenceVolume, 0x4) = 0;
    noteChannel->mIsReleasePriorityFix = mPlayer->mIsReleasePriorityFix;
    noteChannel->mPanMode = mPlayer->mPanMode;
    noteChannel->mPanCurve = mPlayer->mPanCurve;
    noteChannel->mVoice->setFrontBypass(mIsFrontBypass);
    newChannel = noteChannel;
    return newChannel;
}

void nw::snd::internal::driver::SequenceTrack::setPan(f32 pan)
{
    mExtPan = pan;
}

void nw::snd::internal::driver::SequenceTrack::setMute(s32 mute)
{
    nw::snd::internal::driver::SequenceTrack* self = this;
    nw::snd::internal::driver::SequenceTrack* track = self;
    if (mute == 0) {
        self->mIsMuted = false;
    } else if (mute == 1) {
        self->mIsMuted = true;
    } else {
        if (mute == 2) {
            self->updateChannelParam();
            nw::snd::internal::driver::Channel* channel = track->mChannelList;
            while (channel) {
                self = (nw::snd::internal::driver::SequenceTrack*)channel->mIsActive;
                if (self) channel->release();
                channel = channel->mNext;
            }
            nw::snd::internal::driver::Channel* attachedChannel = track->mChannelList;
            while (attachedChannel) {
                self = (nw::snd::internal::driver::SequenceTrack*)attachedChannel;
                nw::snd::internal::driver::Channel::detachCallback((nw::snd::internal::driver::Channel*)self);
                attachedChannel = attachedChannel->mNext;
            }
        } else {
            if (mute != 3) return;
            nw::snd::internal::driver::Channel* stoppedChannel = track->mChannelList;
            while (stoppedChannel) {
                nw::snd::internal::driver::Channel::detachCallback(stoppedChannel);
                stoppedChannel->stop();
                stoppedChannel = stoppedChannel->mNext;
            }
        }
        track->mChannelList = NULL;
        track->mIsMuted = true;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::callUserProc(u16 procId, nw::snd::internal::driver::SequenceTrack* track)
{
    s32 procParam[4];
    nw::snd::internal::driver::SequenceTrack* sequenceTrack = track;
    if (mUserProcCallback) {
        field<s32>(procParam, 0x0) = (s32)mLocalVariables;
        u8** p = &sequenceTrack->mBaseAddress;
        field<s32>(procParam, 0x4) = (s32)sGlobalSequenceVariables;
        field<s32>(procParam, 0x8) = (s32)sequenceTrack->getVariable(0);
        field<u8>(procParam, 0xC) = field<u8>(p, 0x8);
        ((void (*)(s32, s32, s32))mUserProcCallback)(procId, (s32)procParam, (s32)mUserProcCallbackArg);
        sequenceTrack = (nw::snd::internal::driver::SequenceTrack*)field<u8>(procParam, 0xC);
        field<u8>(p, 0x8) = (s32)sequenceTrack;
    }
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::SequenceSoundPlayer::noteOn(s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info)
{
    nw::snd::internal::SequenceNoteOnCallback* noteOnCallback = mNoteOnCallback;
    return noteOnCallback->noteOn(this, bankIndex, info);
}

void nw::snd::internal::driver::Channel::detachCallback(nw::snd::internal::driver::Channel* channel)
{
    if (channel) {
        channel->mCallback = 0;
        channel->mCallbackArg = 0;
    }
}

void nw::snd::internal::driver::Channel::setSweep(s32 length, bool isAuto, f32 pitch)
{
    mSweepPitch = pitch;
    mSweepLength = length;
    mSweepCounter = 0;
    mIsAutoSweep = isAuto;
}

void nw::snd::internal::driver::Channel::setUserBiquadFilter(s32 type, f32 value)
{
    mBiquadFilterValue = value;
    mBiquadFilterType = type;
}

void nw::snd::internal::driver::Channel::appendWaveBuffer(nw::snd::internal::WaveInfo* waveInfo, s32 startOffset)
{
    s32 adpcmParam[9];
    s32 startSample = startOffset;
    mIsLoop = waveInfo->mIsLoop;
    s32 loopStartFrame = waveInfo->mLoopStartFrame;
    mLoopStartFrame = loopStartFrame;
    if (startSample != 0 && waveInfo->mSampleFormat == 3) startSample = ((u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)startSample * (u32)0x49249249)) >> 32) >> 2) * 7 << 1;
    field<s32>(adpcmParam, 0x20) = nw::snd::internal::driver::MultiVoice::frameToByte(loopStartFrame, waveInfo->mSampleFormat);
    nw::snd::internal::driver::MultiVoice::frameToByte(waveInfo->mLoopEndFrame, waveInfo->mSampleFormat);
    s32 voiceNum = mVoice->mVoiceNum;
    for (s32 i = 0; i < voiceNum; i++) {
        s32 v5 = i * 3;
        s32 channelInfo = (s32)((u8*)waveInfo + v5 * 16);
        s32 channelData = field<s32>(channelInfo, 0x14);
        s32 startAddress = channelData;
        if (startSample != 0) startAddress = nw::snd::internal::driver::MultiVoice::frameToByte(startSample, waveInfo->mSampleFormat) + channelData;
        s32 adpcmContexts = (s32)((u8*)this + v5 * 2);
        if (waveInfo->mSampleFormat == 3) {
            memcpy(adpcmParam, (void*)(channelInfo + 0x18), 32);
            if (startSample == 0) {
                field<u16>(adpcmContexts, 0x60) = field<u16>(channelInfo, 0x38);
                field<u16>(adpcmContexts, 0x62) = field<u16>(channelInfo, 0x3A);
                field<u16>(adpcmContexts, 0x64) = field<u16>(channelInfo, 0x3C);
            } else {
                field<u16>(adpcmContexts, 0x60) = field<u16>(startAddress, 0x0);
                field<u16>(adpcmContexts, 0x62) = field<u16>(channelInfo, 0x3A);
                field<u16>(adpcmContexts, 0x64) = field<u16>(channelInfo, 0x3C);
                nw::snd::internal::driver::MultiVoice::calcOffsetAdpcmContext((nn::snd::AdpcmContext*)(adpcmContexts + 0x60), (nn::snd::AdpcmParam*)adpcmParam, startSample, channelData);
            }
            if (waveInfo->mIsLoop) {
                field<u16>(adpcmContexts, 0x6C) = field<u16>(channelInfo, 0x3E);
                field<u16>(adpcmContexts, 0x6E) = field<u16>(channelInfo, 0x40);
                field<u16>(adpcmContexts, 0x70) = field<u16>(channelInfo, 0x42);
            }
            mVoice->setAdpcmParam(i, (nn::snd::AdpcmParam*)adpcmParam);
        }
        nn::snd::WaveBuffer* waveBuffer = (nn::snd::WaveBuffer*)((u8*)this + v5 * 16);
        waveBuffer->initialize();
        waveBuffer->mData = startAddress;
        waveBuffer->mSampleNum = waveInfo->mLoopEndFrame - startSample;
        waveBuffer->mIsLoop = false;
        s32 v18 = i;
        if (waveInfo->mSampleFormat == 3) waveBuffer->mAdpcmContext = (nn::snd::AdpcmContext*)(adpcmContexts + 0x60);
        mVoice->appendWaveBuffer(v18, waveBuffer, !waveInfo->mIsLoop ? 1 : 0);
        if (waveInfo->mIsLoop) {
            ((nn::snd::WaveBuffer*)((u8*)waveBuffer + 0x18))->initialize();
            field<s32>(waveBuffer, 0x18) = field<s32>(adpcmParam, 0x20) + channelData;
            field<s32>(waveBuffer, 0x1C) = waveInfo->mLoopEndFrame - mLoopStartFrame;
            field<u8>(waveBuffer, 0x28) = 1;
            s32 v22 = i;
            if (waveInfo->mSampleFormat == 3) field<s32>(waveBuffer, 0x20) = adpcmContexts + 0x6C;
            mVoice->appendWaveBuffer(v22, (nn::snd::WaveBuffer*)((u8*)waveBuffer + 0x18), true);
        }
    }
}

void nw::snd::internal::driver::Channel::stop()
{
    nw::snd::internal::driver::MultiVoice* voice = mVoice;
    if (voice) {
        voice->stop();
        mVoice->free();
        s32 callback = mCallback;
        mVoice = NULL;
        mIsPaused = false;
        mIsActive = false;
        if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
        voice = (nw::snd::internal::driver::MultiVoice*)mIsAllocated;
        if (voice) {
            mIsAllocated = false;
            nw::snd::internal::driver::ChannelManager::getInstance()->free(this);
        }
    }
}

void nw::snd::internal::driver::MmlParser::commandProc(nw::snd::internal::driver::MmlSequenceTrack* track, u32 command, s32 arg1, s32 arg2)
{
    nw::snd::internal::MoveValueU8* movedValue;
    s32 moveFrames;
    s16 counter;
    s16 frames;
    s32 moveTarget;
    s32 currentValue;
    u8 origin;
    s16 counter2;
    s16 frames2;
    s32 signedValue;
    s32 origin2;
    s32 transpose;
    u8* newAddress;
    s32 callEntry;
    s32 newCallStackDepth;
    u8 loopDepth;
    s32 loopEntry;
    s32 loopCount;
    s32 v21;
    s32 result;
    s32 isNegative;
    s32 compareResult;
    s32 v = arg1;
    s32 lfoDelay = arg1 + (v << 2);
    nw::snd::internal::driver::SequenceSoundPlayer* player = track->mPlayer;
    s32 v3 = arg2;
    u8* scratch = &player->mPriority;
    if (command > 0xFF) {
        if (command < 0x10000) {
            s32 v4 = (u8)command & 0xF0;
            s32 v5 = v4;
            s32 v6 = 128;
            if (v5 != v6) {
                v5 = v4;
                v6 = 0x90;
            }
            u8* variable_ = NULL;
            if (v5 == v6) {
                scratch = (u8*)player;
                if (arg1 >= 32) {
                    if (arg1 >= 0x30) return;
                    scratch = (u8*)track->getVariable(arg1 - 32);
                } else {
                    scratch = (u8*)((nw::snd::internal::driver::SequenceSoundPlayer*)scratch)->getVariable(arg1);
                }
                variable_ = scratch;
                if (!variable_) return;
            }
            scratch = (u8*)(u8)command;
            u8* extCommand = scratch;
            if ((u32)(s32)extCommand == (u32)0xA3) {
                track->mLfoParams[1].mSpeed = (f32)(u32)(u8)arg1 * 0.390625f;
                return;
            }
            if ((s32)extCommand <= 0xA3) {
                scratch = &scratch[-128];
                switch ((s32)scratch) {
                case 0:
                    field<u16>(variable_, 0x0) = v3;
                    return;
                case 1:
                    result = field<s16>(variable_, 0x0) + (s16)v3;
                    break;
                case 2:
                    result = field<u16>(variable_, 0x0) - v3;
                    break;
                case 3:
                    result = (s16)field<u16>(variable_, 0x0) * (s16)v3;
                    break;
                case 4:
                    if (v3 == 0) return;
                    result = field<s16>(variable_, 0x0) / (s16)v3;
                    break;
                case 5:
                    result = v3 >= 0 ? lsl(field<u16>(variable_, 0x0), v3) : asr(field<s16>(variable_, 0x0), -v3);
                    break;
                case 6:
                    isNegative = 0;
                    if (v3 < 0) {
                        isNegative = 1;
                        v3 = (s16)-v3;
                    }
                    result = nw::snd::internal::Util::calcRandom() * (v3 + 1) >> 16;
                    if (isNegative != 0) result = -result;
                    break;
                case 7:
                    result = field<u16>(variable_, 0x0) & v3;
                    break;
                case 8:
                    result = field<u16>(variable_, 0x0) | v3;
                    break;
                case 9:
                    result = field<u16>(variable_, 0x0) ^ v3;
                    break;
                case 10:
                    result = ~v3;
                    break;
                case 11:
                    if (v3 == 0) return;
                    field<u16>(variable_, 0x0) = field<s16>(variable_, 0x0) % v3;
                    return;
                case 16:
                    if (field<s16>(variable_, 0x0) != v3) goto L2D1;
                    goto L2CF;
                case 17:
                    if (field<s16>(variable_, 0x0) < v3) goto L2D1;
                    goto L2CF;
                case 18:
                    if (field<s16>(variable_, 0x0) <= v3) goto L2D1;
                    goto L2CF;
                case 19:
                    if (field<s16>(variable_, 0x0) > v3) goto L2D1;
                    goto L2CF;
                case 20:
                    if (field<s16>(variable_, 0x0) >= v3) goto L2D1;
                    goto L2CF;
                case 21:
                    if (field<s16>(variable_, 0x0) == v3) goto L2D1;
                    goto L2CF;
                case 32:
                    track->mLfoParams[1].mCurve = (LfoCurve)arg1;
                    return;
                case 33:
                    track->mLfoParams[1].mPhase = arg1;
                    return;
                case 34:
                    track->mLfoParams[1].mDepth = (f32)(u32)(u8)arg1 * 0.0078125f;
                    return;
                case 12: case 13: case 14: case 15: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: default:
                    return;
                }
                field<u16>(variable_, 0x0) = result;
                return;
            L2D1:;
                compareResult = 0;
                goto L2D2;
            L2CF:;
                compareResult = 1;
            L2D2:;
                track->mCompareFlag = compareResult;
                return;
            }
            u8* extCommand2 = scratch;
            if ((u32)(s32)extCommand2 == (u32)0xAE) {
                track->mLfoParams[3].mDepth = (f32)(u32)(u8)arg1 * 0.0078125f;
                return;
            }
            if ((s32)extCommand2 > 0xAE) {
                u8* extCommand3 = scratch;
                if ((u32)(s32)extCommand3 == (u32)0xE2) {
                    scratch = (u8*)(s16)v;
                    if (scratch) {
                        track->mLfoParams[1].mSpeed = 100.0f / (f32)(s32)scratch;
                        return;
                    }
                    track->mLfoParams[1].mSpeed = 0.0f;
                } else if ((s32)extCommand3 >= 0xE2) {
                    if ((u32)(s32)scratch == (u32)0xE3) {
                        track->mLfoParams[2].mDelay = lfoDelay;
                    } else if ((u32)(s32)scratch == (u32)0xE4) {
                        scratch = (u8*)(s16)v;
                        if (scratch) {
                            track->mLfoParams[2].mSpeed = 100.0f / (f32)(s32)scratch;
                            return;
                        }
                        track->mLfoParams[2].mSpeed = 0.0f;
                    } else if ((u32)(s32)scratch == (u32)0xE5) {
                        track->mLfoParams[3].mDelay = lfoDelay;
                    } else if ((u32)(s32)scratch == (u32)0xE6) {
                        scratch = (u8*)(s16)v;
                        if (scratch) {
                            track->mLfoParams[3].mSpeed = 100.0f / (f32)(s32)scratch;
                            return;
                        }
                        track->mLfoParams[3].mSpeed = 0.0f;
                    }
                } else {
                    u8* extCommand4 = scratch;
                    if ((u32)(s32)extCommand4 != (u32)0xB1) {
                        if ((s32)extCommand4 > 0xB1) {
                            if ((u32)(s32)scratch == (u32)0xE0) {
                                player->callUserProc((u16)v, track);
                                return;
                            }
                            if ((u32)(s32)scratch == (u32)0xE1) track->mLfoParams[1].mDelay = lfoDelay;
                            return;
                        }
                        if ((u32)(s32)scratch == (u32)0xAF) {
                            track->mLfoParams[3].mSpeed = (f32)(u32)(u8)arg1 * 0.390625f;
                            return;
                        }
                        if ((u32)(s32)scratch == (u32)0xB0) track->mLfoTargets[3] = (LfoTarget)arg1;
                        return;
                    }
                    track->mLfoParams[3].mRange = arg1;
                }
            } else {
                scratch = &scratch[-164];
                switch ((s32)scratch) {
                case 0:
                    track->mLfoTargets[1] = (LfoTarget)arg1;
                    return;
                case 1:
                    track->mLfoParams[1].mRange = arg1;
                    return;
                case 2:
                    track->mLfoParams[2].mCurve = (LfoCurve)arg1;
                    return;
                case 3:
                    track->mLfoParams[2].mPhase = arg1;
                    return;
                case 4:
                    track->mLfoParams[2].mDepth = (f32)(u32)(u8)arg1 * 0.0078125f;
                    return;
                case 5:
                    track->mLfoParams[2].mSpeed = (f32)(u32)(u8)arg1 * 0.390625f;
                    return;
                case 6:
                    track->mLfoTargets[2] = (LfoTarget)arg1;
                    return;
                case 7:
                    track->mLfoParams[2].mRange = arg1;
                    return;
                case 8:
                    track->mLfoParams[3].mCurve = (LfoCurve)arg1;
                    return;
                case 9:
                    track->mLfoParams[3].mPhase = arg1;
                    return;
                default:
                    break;
                }
            }
        }
    } else {
        if ((s32)command != 0xCC) {
            if ((s32)command > 0xCC) {
                switch ((s32)command - 0xCD) {
                case 0:
                    track->mLfoParams[0].mRange = arg1;
                    return;
                case 1:
                    track->mIsPortamento = arg1 != 0 ? 1 : 0;
                    return;
                case 2:
                    track->mPortamentoTime = arg1;
                    return;
                case 3:
                    track->mAttack = arg1;
                    return;
                case 4:
                    track->mDecay = arg1;
                    return;
                case 5:
                    track->mSustain = arg1;
                    return;
                case 6:
                    track->mRelease = arg1;
                    return;
                case 7:
                    scratch = (u8*)track->mCallStackDepth;
                    if ((u32)(s32)scratch >= (u32)0xA) return;
                    callEntry = (s32)((u8*)track + (s32)scratch * 8 + 0x1C);
                    field<s32>(callEntry, 0x10) = (s32)track->mCurrentAddress;
                    field<u8>(callEntry, 0xD) = arg1;
                    field<u8>(callEntry, 0xC) = 1;
                    newCallStackDepth = track->mCallStackDepth + 1;
                    break;
                case 8:
                    movedValue = &track->mVolume2;
                    moveFrames = (s16)v3;
                    counter = movedValue->mCounter;
                    frames = movedValue->mFrames;
                    moveTarget = (u8)arg1;
                    if (counter >= frames) goto LCB;
                    goto LCD;
                case 9:
                    scratch = (u8*)sIsMmlDebugPrintEnabled;
                    if (!scratch) return;
                    scratch = (u8*)player;
                    if (arg1 < 32) {
                        ((nw::snd::internal::driver::SequenceSoundPlayer*)scratch)->getVariable(arg1);
                        return;
                    }
                    if (arg1 >= 0x30) return;
                    track->getVariable(arg1 - 32);
                    return;
                case 10:
                    movedValue = (nw::snd::internal::MoveValueU8*)&track->mSurroundPan;
                    moveFrames = (s16)v3;
                    counter2 = movedValue->mCounter;
                    frames2 = movedValue->mFrames;
                    moveTarget = (s8)arg1;
                    if (counter2 < frames2) goto LFC;
                    goto LFA;
                case 11:
                    track->mLowPassFreq = (f32)(arg1 - 64) * 0.015625f;
                    return;
                case 12:
                    track->mFxSends[0] = arg1;
                    return;
                case 13:
                    track->mFxSends[1] = arg1;
                    return;
                case 14:
                    track->mMainSend = arg1;
                    return;
                case 15:
                    track->mInitPan = arg1 - 64;
                    return;
                case 16:
                    track->setMute((u8)arg1);
                    return;
                case 18:
                    track->mIsDamper = (u8)arg1 >= 64 ? 1 : 0;
                    return;
                case 19:
                    track->mLfoParams[0].mDelay = lfoDelay;
                    return;
                case 20:
                    if (v > 0x3FF) {
                        v = 0x3FF;
                    } else if (v < 0) {
                        v = 0;
                    }
                    field<u16>(scratch, 0x2) = v;
                    return;
                case 22:
                    track->mSweepPitch = (f32)arg1 * 0.015625f;
                    return;
                case 23:
                    scratch = (u8*)(s16)arg1;
                    if (!scratch) {
                        track->mLfoParams[0].mSpeed = 0.0f;
                        return;
                    }
                    track->mLfoParams[0].mSpeed = 100.0f / (f32)(s32)scratch;
                    return;
                case 46:
                    track->mAttack = 0xFF;
                    track->mDecay = 0xFF;
                    track->mSustain = 0xFF;
                    track->mRelease = 0xFF;
                    track->mHold = 0xFF;
                    return;
                case 47:
                    loopDepth = track->mCallStackDepth;
                    if (loopDepth == 0) return;
                    loopEntry = (s32)((u8*)track + loopDepth * 8 + 0x1C);
                    scratch = (u8*)field<u8>(loopEntry, 0x4);
                    if (!scratch) return;
                    loopCount = field<u8>(loopEntry, 0x5);
                    v21 = loopCount;
                    if (v21 != 0) {
                        loopCount = (u8)(loopCount - 1);
                        if (loopCount == 0) {
                            newCallStackDepth = loopDepth - 1;
                            break;
                        }
                    }
                    field<u8>(loopEntry, 0x5) = loopCount;
                    track->mCurrentAddress = (u8*)field<s32>(loopEntry, 0x8);
                    return;
                case 48:
                    scratch = (u8*)track->mCallStackDepth;
                    if (!scratch) return;
                    for (;;) {
                        scratch = (u8*)(u8)((u8)(s32)scratch - 1);
                        track->mCallStackDepth = (s32)scratch;
                        if (!track->mCallStack[(s32)scratch].mIsLoop) break;
                        if (!scratch) return;
                    }
                    scratch = (u8*)&track->mCallStack[(u8)(s32)scratch];
                    if (!scratch) return;
                    newAddress = (u8*)field<s32>(scratch, 0x4);
                    goto L1C2;
                case 17: case 21: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: default:
                    return;
                }
                track->mCallStackDepth = newCallStackDepth;
                return;
            }
            signedValue = (s8)v;
            if ((s32)command == 0xBF) {
                track->mIsFrontBypass = arg1 != 0 ? 1 : 0;
                return;
            }
            if ((s32)command >= 0xBF) {
                switch ((s32)command - 0xC0) {
                case 0:
                    movedValue = (nw::snd::internal::MoveValueU8*)&track->mPan;
                    moveTarget = (s8)(arg1 - 64);
                    counter2 = movedValue->mCounter;
                    frames2 = movedValue->mFrames;
                    moveFrames = (s16)v3;
                    if (counter2 >= frames2) goto LFA;
                    goto LFC;
                case 1:
                    movedValue = &track->mVolume;
                    moveFrames = (s16)v3;
                    counter = movedValue->mCounter;
                    frames = movedValue->mFrames;
                    moveTarget = (u8)arg1;
                    if (counter >= frames) goto LCB;
                    goto LCD;
                case 2:
                    movedValue = (nw::snd::internal::MoveValueU8*)&scratch[4];
                    counter = field<s16>(scratch, 0x8);
                    frames = movedValue->mFrames;
                    moveFrames = (s16)v3;
                    moveTarget = (u8)arg1;
                    if (counter < frames) goto LCD;
                    goto LCB;
                case 3:
                    track->mTranspose = signedValue;
                    return;
                case 4:
                    movedValue = (nw::snd::internal::MoveValueU8*)&track->mPitchBend;
                    moveFrames = (s16)v3;
                    counter2 = movedValue->mCounter;
                    frames2 = movedValue->mFrames;
                    moveTarget = (s8)arg1;
                    if (counter2 >= frames2) goto LFA;
                    goto LFC;
                case 5:
                    track->mBendRange = arg1;
                    return;
                case 6:
                    track->mPriority = arg1;
                    return;
                case 7:
                    track->mIsNoteWait = arg1 != 0 ? 1 : 0;
                    return;
                case 8:
                    track->mIsTie = arg1 != 0 ? 1 : 0;
                    break;
                case 9:
                    transpose = (u8)track->mTranspose;
                    track->mIsPortamento = true;
                    track->mPortamentoKey = transpose + arg1;
                    return;
                case 10:
                    track->mLfoParams[0].mDepth = (f32)(u32)(u8)arg1 * 0.0078125f;
                    return;
                case 11:
                    track->mLfoParams[0].mSpeed = (f32)(u32)(u8)arg1 * 0.390625f;
                    return;
                default:
                    return;
                }
            } else {
                if ((s32)command != 0xB2) {
                    if ((s32)command >= 0xB2) {
                        if ((s32)command == 0xB6) {
                            track->mBankIndex = arg1;
                            return;
                        }
                        if ((s32)command > 0xB6) {
                            if ((s32)command == 0xBD) {
                                track->mLfoParams[0].mPhase = arg1;
                                return;
                            }
                            if ((s32)command == 0xBE) track->mLfoParams[0].mCurve = (LfoCurve)arg1;
                            return;
                        }
                        if ((s32)command == 0xB3) {
                            track->mVelocityRange = arg1;
                            return;
                        }
                        if ((s32)command == 0xB4) {
                            track->mBiquadFilterType = signedValue;
                            return;
                        }
                        if ((s32)command != 0xB5) return;
                        track->mBiquadFilterValue = (f32)arg1 * 0.007874016f;
                        return;
                    }
                    if ((s32)command == 0x8A) {
                        scratch = (u8*)track->mCallStackDepth;
                        if ((u32)(s32)scratch >= (u32)0xA) return;
                        s32 callEntry2 = (s32)((u8*)track + (s32)scratch * 8 + 0x1C);
                        field<s32>(callEntry2, 0x10) = (s32)track->mCurrentAddress;
                        field<u8>(callEntry2, 0xC) = 0;
                        track->mCallStackDepth++;
                    } else {
                        if ((s32)command > 0x8A) {
                            if ((s32)command == 0xB0) {
                                scratch[1] = arg1;
                                return;
                            }
                            if ((s32)command != 0xB1) return;
                            track->mHold = (u8)arg1;
                            return;
                        }
                        if ((s32)command == 0x81) {
                            if (v < 0x10000) {
                                scratch = (u8*)(u16)arg1;
                                track->mProgramNo = (s32)scratch;
                            }
                            return;
                        }
                        if ((s32)command == 0x88) {
                            scratch = (u8*)player->getPlayerTrack(arg1);
                            u8* openedTrack = scratch;
                            if (!openedTrack || (s32)openedTrack == (s32)track) return;
                            ((nw::snd::internal::driver::SequenceTrack*)scratch)->close();
                            ((nw::snd::internal::driver::SequenceTrack*)openedTrack)->setSequenceData(track->mBaseAddress, v3);
                            ((nw::snd::internal::driver::SequenceTrack*)openedTrack)->open();
                            return;
                        }
                        if ((s32)command != 0x89) return;
                    }
                    newAddress = &track->mBaseAddress[arg1];
                    goto L1C2;
                }
                scratch = arg1 != 0 ? (u8*)1 : NULL;
                track->mIsMonophonic = (s32)scratch;
                if (!scratch) return;
            }
            track->releaseAllChannels(-1);
            track->freeAllChannels();
            return;
        LCD:;
            origin = movedValue->mOrigin;
            currentValue = (u8)((movedValue->mTarget - origin) * counter / frames + origin);
            goto LAF;
        LCB:;
            currentValue = movedValue->mTarget;
            goto LAF;
        LFA:;
            currentValue = (s8)movedValue->mTarget;
            goto LAF;
        LFC:;
            origin2 = (s8)movedValue->mOrigin;
            currentValue = (s8)(((s8)movedValue->mTarget - origin2) * counter2 / frames2 + origin2);
        LAF:;
            movedValue->mOrigin = currentValue;
            movedValue->mCounter = 0;
            movedValue->mTarget = moveTarget;
            movedValue->mFrames = moveFrames;
            return;
        L1C2:;
            track->mCurrentAddress = newAddress;
            return;
        }
        track->mLfoTargets[0] = (LfoTarget)arg1;
    }
}

void nw::snd::internal::driver::MmlParser::noteOnCommandProc(nw::snd::internal::driver::MmlSequenceTrack* track, u8 key, s32 velocity, s32 length, bool isTie)
{
    track->noteOn(key, velocity, length, isTie);
}
