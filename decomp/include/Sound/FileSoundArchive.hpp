#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class FileSoundArchive; } }
namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }

// A sound archive that stays in its file; streams read from it, everything else is loaded piece by piece.
// 0x194 bytes, as far as is known
class nw::snd::FileSoundArchive : public nw::snd::SoundArchive
{
public:
    FileSoundArchive(bool isErrorAllowed); // 00410E8C
    ~FileSoundArchive(); // 00410F20
    virtual void* getFileAddress(u32 fileId); // 0056BD00 v08
    virtual nw::snd::internal::ArchiveFileStream* openStream(void* buffer, s32 size, u32 begin, u32 length); // 00410BA4 v10
    virtual void* openExternalStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority); // 0056BBE4 v14
    bool loadLabelStrings(void* buffer, u32 size); // 00410C0C
    bool open(const char* path); // 00410CEC
    bool loadHeader(void* buffer, u32 size); // 00410AFC
    void close(); // 00410E38
    virtual u32 getRequiredStreamBufferSize() { return 0; } // never called: not in the game, v0C

    nw::snd::internal::FileInputStream mFile; // 11C
    nw::snd::internal::SoundArchiveFileReader mReader; // 13C
    u8 unk17C[0x4];
    s32 mResult; // 180
    nn::os::CriticalSection mResultLock; // 184
    bool mIsOpen; // 190
    bool mIsErrorAllowed; // 191
    u8 unk192[0x2];
};
