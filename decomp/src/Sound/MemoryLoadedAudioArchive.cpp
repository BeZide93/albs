#include "Sound/MemoryLoadedAudioArchive.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/FileSoundArchive.hpp"
#include "Sound/MemoryLoadedAudioArchive_8.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Types.hpp"

bool sead::MemoryLoadedAudioArchive::open(const char* path)
{
    s32 isOpen = ((nw::snd::FileSoundArchive*)&((sead::MemoryLoadedAudioArchive_8&)*this))->open(path);
    if (isOpen != 0) {
        s32 infoBlockSize = ((nw::snd::internal::SoundArchiveFileReader*)((u8*)this + 0x144))->getInfoBlockSize();
        void* infoBlock = operator new[](infoBlockSize, (sead::Heap*)field<s32>(this, 0x19C), 32);
        s32 isLoaded = 0;
        field<s32>(this, 0x1A0) = (s32)infoBlock;
        if (infoBlock && ((nw::snd::FileSoundArchive*)&((sead::MemoryLoadedAudioArchive_8&)*this))->loadHeader(infoBlock, infoBlockSize)) {
            if (field<u8>(this, 0x1A8) != 0) {
                s32 stringBlockSize = ((nw::snd::internal::SoundArchiveFileReader*)((u8*)this + 0x144))->getStringBlockSize();
                void* stringBlock = operator new[](stringBlockSize, (sead::Heap*)field<s32>(this, 0x19C), 32);
                field<s32>(this, 0x1A4) = (s32)stringBlock;
                if (!stringBlock || !((nw::snd::FileSoundArchive*)&((sead::MemoryLoadedAudioArchive_8&)*this))->loadLabelStrings(stringBlock, stringBlockSize)) goto L29;
            }
            isLoaded = 1;
        }
    L29:;
        isOpen = isLoaded;
    }
    return isOpen;
}
