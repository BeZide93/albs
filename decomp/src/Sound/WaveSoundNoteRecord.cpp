#include "Sound/WaveSoundNoteRecord.hpp"

#include "Library/Sound/AdshrCurve.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Raw.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

nw::snd::internal::AdshrCurve* nw::snd::internal::WaveSoundNoteRecord::getAdshrCurve()
{
    u32 offset;
    nw::snd::internal::AdshrCurve* adshrCurve;
    if (!mOptions.getValue(&offset, 9)) {
        adshrCurve = &sDefaultAdshrCurve;
    } else {
        s32 reference = (s32)((u8*)this + offset);
        adshrCurve = (nw::snd::internal::AdshrCurve*)(reference + field<s32>(reference, 0x4));
    }
    return adshrCurve;
}

u8 nw::snd::internal::WaveSoundNoteRecord::getOriginalKey()
{
    u32 option;
    s32 key;
    if (mOptions.getValue(&option, 0)) {
        key = (u8)option;
    } else {
        key = 64;
    }
    return key;
}

u8 nw::snd::internal::WaveSoundNoteRecord::getSurroundPan()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 2);
    if (value != 0) value = option << 16 >> 0x18;
    return value;
}

u8 nw::snd::internal::WaveSoundNoteRecord::getPan()
{
    u32 option;
    s32 pan;
    if (mOptions.getValue(&option, 2)) {
        pan = (u8)option;
    } else {
        pan = 64;
    }
    return pan;
}

// Option 3, which is a float; the options lie one after the other, so the ones before it are counted.
f32 nw::snd::internal::WaveSoundNoteRecord::getPitch()
{
    s32 hasPitch = 0;
    u32 flags = mOptions.mFlags;
    s32 word = hasPitch;
    s32 option = hasPitch;
    s32 optionsLeft = 4;
    do {
        if ((s32)(flags & lsl(1, option)) != 0) {
            word++;
            if (option == 3) hasPitch = 1;
        }
        optionsLeft--;
        option++;
    } while (optionsLeft != 0);
    if (hasPitch == 0 || word == 0) return 1.0f;
    return field<f32>(this, word * 4 + 0x4);
}

u8 nw::snd::internal::WaveSoundNoteRecord::getVolume()
{
    u32 option;
    s32 volume;
    if (mOptions.getValue(&option, 1)) {
        volume = (u8)option;
    } else {
        volume = 0x60;
    }
    return volume;
}

nw::snd::internal::WaveIdTable* nw::snd::internal::BankFileReader::getWaveIdTable()
{
    if (!mIsInitialized) return NULL;
    return ((nw::snd::internal::BankInfoBlock*)mInfoBlock)->getWaveIdTable();
}
