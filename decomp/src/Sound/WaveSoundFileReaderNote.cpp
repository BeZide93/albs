#include "Actor/Enemy/EnemyBase.hpp"
#include "Library/Sound/WaveId.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Library/Sound/WaveSoundNoteInfo.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/WaveSoundFileWaveIds.hpp"
#include "Sound/WaveSoundLoadInfo.hpp"
#include "Sound/WaveSoundNoteRecord.hpp"
#include "Types.hpp"

bool nw::snd::internal::WaveSoundFileReader::readNoteInfo(nw::snd::internal::WaveSoundNoteInfo* info, s32 waveSoundIndex, s32 noteIndex)
{
    nw::snd::internal::WaveSoundNoteRecord* waveSoundNoteRecord = (((nw::snd::internal::WaveSoundFileInfoBlock*)mInfoBlock)->getWaveSoundData(waveSoundIndex))->getNote(noteIndex);
    nw::snd::internal::WaveIdTable* waveIdTable = ((nw::snd::internal::WaveSoundFileInfoBlock*)mInfoBlock)->getWaveIdTable();
    s32 waveIdIndex = waveSoundNoteRecord->mWaveIdIndex;
    if (waveIdTable->mCount > (u32)waveIdIndex) {
        nw::snd::internal::WaveId* waveId = &waveIdTable->mItems[waveIdIndex];
        if (waveId) {
            info->mWaveArchiveId = waveId->mWaveArchiveId;
            info->mWaveIndex = waveId->mWaveIndex;
            info->mPitch = waveSoundNoteRecord->getPitch();
            ((FlowFileEntry*)&info->mAdshrCurve)->copyFrom((S_004FC5F8*)waveSoundNoteRecord->getAdshrCurve());
            info->mOriginalKey = waveSoundNoteRecord->getOriginalKey();
            info->mPan = waveSoundNoteRecord->getPan();
            info->mSurroundPan = waveSoundNoteRecord->getSurroundPan();
            info->mVolume = waveSoundNoteRecord->getVolume();
            return true;
        }
    }
    return false;
}
