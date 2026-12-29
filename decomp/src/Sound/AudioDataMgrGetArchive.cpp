#include "Sound/AudioArchive.hpp"
#include "Sound/MemoryAudioArchive.hpp"
#include "Sound/MemoryLoadedAudioArchive.hpp"
#include "Sound/RomAudioArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Types.hpp"

nw::snd::SoundArchive* sead::AudioDataMgr::getArchive()
{
    sead::AudioArchive* archive = mArchive;
    if (archive) {
        u8 kind = archive->mKind;
        if (kind == 0) {
            if (!sead::IsDerivedFrom<sead::RomAudioArchive>(archive)) archive = NULL;
            if (!archive) return NULL;
        } else if (kind == 1) {
            if (!sead::IsDerivedFrom<sead::MemoryAudioArchive>(archive)) archive = NULL;
            if (!archive) return NULL;
        } else {
            if (kind != 2) return NULL;
            if (!sead::IsDerivedFrom<sead::MemoryLoadedAudioArchive>(archive)) archive = NULL;
            if (!archive) return NULL;
        }
        return (nw::snd::SoundArchive*)((u8*)archive + 0x8);
    }
    return NULL;
}
