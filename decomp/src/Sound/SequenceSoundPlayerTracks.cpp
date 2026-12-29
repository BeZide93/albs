#include "Sound/SequenceSoundPlayerTracks.hpp"

#include "Library/Sound/SequenceTrackSetter.hpp"
#include "Raw.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Types.hpp"

extern nw::snd::internal::driver::SequenceTrackSetter sTrackSilenceSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackSurroundPanSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackLowPassFreqSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackBiquadFilterSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackPanRangeSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackBankIndexSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackTransposeSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackVelocityRangeSetter;

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackLowPassFreq(u32 trackFlags, f32 freq)
{
    setTrackParam(trackFlags, sTrackLowPassFreqSetter.mFunction, sTrackLowPassFreqSetter.mThisAdjustment, freq);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackSilence(u32 trackFlags, bool isSilent, s32 fadeTime)
{
    s64 q1;
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 function = sTrackSilenceSetter.mFunction;
    s32 thisAdjustment = sTrackSilenceSetter.mThisAdjustment;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                if ((thisAdjustment & 1) != 0) trackFlags = field<s32>(adjustedTrack, 0x0);
                q1 = ((s64 (*)(s32, s32, s32))((thisAdjustment & 1) == 0 ? function : field<s32>(trackFlags, function)))(adjustedTrack, isSilent, fadeTime);
                trackFlags = (s32)(q1 >> 32);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setLocalVariable(s32 index, s16 value)
{
    mLocalVariables[index] = value;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPanRange(u32 trackFlags, f32 range)
{
    setTrackParam(trackFlags, sTrackPanRangeSetter.mFunction, sTrackPanRangeSetter.mThisAdjustment, range);
}

void nw::snd::internal::driver::setGlobalSequenceVariable(s32 index, s16 value)
{
    sGlobalSequenceVariables[index] = value;
}

bool nw::snd::internal::driver::SequenceSoundPlayer::setTrackBankIndex(u32 trackFlags, s32 bankIndex)
{
    s32 isSet;
    u32 restFlags = trackFlags;
    if (!mBankReaders[bankIndex].mIsInitialized) {
        isSet = 0;
    } else {
        s32 i = 0;
        s32 function = sTrackBankIndexSetter.mFunction;
        s32 thisAdjustment = sTrackBankIndexSetter.mThisAdjustment;
        while ((s32)restFlags != 0) {
            if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
                nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
                if (track) {
                    s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                    ((void (*)(s32, s32))((thisAdjustment & 1) != 0 ? field<s32>(field<s32>(adjustedTrack, 0x0), function) : function))(adjustedTrack, bankIndex);
                }
            }
            i++;
            restFlags >>= 1;
            if (i >= 16) break;
        }
        isSet = 1;
    }
    return isSet;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackTranspose(u32 trackFlags, s8 transpose)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 function = sTrackTransposeSetter.mFunction;
    s32 thisAdjustment = sTrackTransposeSetter.mThisAdjustment;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                if ((thisAdjustment & 1) != 0) track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(adjustedTrack, 0x0);
                ((void (*)(s32, s32, s32))((thisAdjustment & 1) == 0 ? function : field<s32>(track, function)))(adjustedTrack, transpose, adjustedTrack);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackSurroundPan(u32 trackFlags, f32 pan)
{
    setTrackParam(trackFlags, sTrackSurroundPanSetter.mFunction, sTrackSurroundPanSetter.mThisAdjustment, pan);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackBiquadFilter(u32 trackFlags, s32 type, f32 value)
{
    s64 q1;
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 function = sTrackBiquadFilterSetter.mFunction;
    s32 thisAdjustment = sTrackBiquadFilterSetter.mThisAdjustment;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                if ((thisAdjustment & 1) != 0) trackFlags = field<s32>(adjustedTrack, 0x0);
                q1 = ((s64 (*)(s32, s32, f32))((thisAdjustment & 1) == 0 ? function : field<s32>(trackFlags, function)))(adjustedTrack, type, value);
                trackFlags = (s32)(q1 >> 32);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackVelocityRange(u32 trackFlags, u8 range)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 function = sTrackVelocityRangeSetter.mFunction;
    s32 thisAdjustment = sTrackVelocityRangeSetter.mThisAdjustment;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                if ((thisAdjustment & 1) != 0) track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(adjustedTrack, 0x0);
                ((void (*)(s32, s32, s32))((thisAdjustment & 1) == 0 ? function : field<s32>(track, function)))(adjustedTrack, range, adjustedTrack);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}
