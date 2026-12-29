// What a velocity region holds when it has all options.
struct BankRegionParameter
{
    u8 mOriginalKey; // 0
    u8 unk1[0x3];
    u8 mVolume; // 4
    u8 unk5[0x3];
    u8 mPan; // 8
    u8 unk9[0x3];
    f32 mPitch; // C
    bool mIsIgnoreNoteOff; // 10
    u8 mKeyGroup; // 11
    u8 mInterpolationType; // 12
    u8 unk13[0xD];
    nw::snd::internal::AdshrCurve mAdshrCurve; // 20
};

bool nw::snd::internal::BankFileReader::readVelocityRegionInfo(nw::snd::internal::VelocityRegionInfo* info, s32 programNo, s32 key, s32 velocity)
{
    if (!mIsInitialized) return false;
    nw::snd::internal::BankInfoBlock* infoBlock = (nw::snd::internal::BankInfoBlock*)mInfoBlock;
    if (programNo < 0 || programNo >= (s32)infoBlock->getInstrumentTable()->mCount) return false;

    nw::snd::internal::BankInstrument* instrument = infoBlock->getInstrument(programNo);
    if (!instrument) return false;
    nw::snd::internal::BankKeyRegion* keyRegion = instrument->getKeyRegion(key);
    if (!keyRegion) return false;
    nw::snd::internal::BankVelocityRegion* region = keyRegion->getVelocityRegion(velocity);
    if (!region) return false;

    u32 waveIdIndex = region->mWaveIdIndex;
    nw::snd::internal::WaveIdTable* waveIdTable = infoBlock->getWaveIdTable();
    if (waveIdIndex >= waveIdTable->mCount) return false;
    nw::snd::internal::WaveId* waveId = &waveIdTable->mItems[waveIdIndex];
    if (!waveId || waveId->mWaveIndex == 0xFFFFFFFF) return false;
    info->mWaveArchiveId = waveId->mWaveArchiveId;
    info->mWaveIndex = waveId->mWaveIndex;

    const BankRegionParameter* parameter = (const BankRegionParameter*)region->getRegionParameter();
    if (parameter) {
        info->mOriginalKey = parameter->mOriginalKey;
        info->mVolume = parameter->mVolume;
        info->mPan = parameter->mPan;
        info->mPitch = parameter->mPitch;
        info->mIsIgnoreNoteOff = parameter->mIsIgnoreNoteOff;
        info->mKeyGroup = parameter->mKeyGroup;
        info->mInterpolationType = parameter->mInterpolationType;
        info->mAdshrCurve = parameter->mAdshrCurve;
    } else {
        info->mOriginalKey = region->getOriginalKey();
        info->mVolume = region->getVolume();
        info->mPan = region->getPan();
        info->mPitch = region->getPitch();
        info->mIsIgnoreNoteOff = region->isIgnoreNoteOff();
        info->mKeyGroup = region->getKeyGroup();
        info->mInterpolationType = region->getInterpolationType();
        info->mAdshrCurve = *(nw::snd::internal::AdshrCurve*)region->getAdshrCurve();
    }
    return true;
}
