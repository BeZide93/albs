#include "Sound/WaveSoundFileWaveIds.hpp"

#include "Library/Sound/WaveIdTable.hpp"
#include "Types.hpp"

nw::snd::internal::WaveIdTable* nw::snd::internal::WaveSoundFileInfoBlock::getWaveIdTable()
{
    return (nw::snd::internal::WaveIdTable*)((u8*)this + mWaveIdTableOffset);
}
