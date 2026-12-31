#pragma once

#include "Sound/SoundDataManager.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class AudioArchive; }
namespace sead { class AudioDataHeap; }
namespace sead { class AudioDataMgr; }
namespace sead { class Heap; }

// 0x230 bytes
class sead::AudioDataMgr : public nw::snd::SoundDataManager
{
public:
    AudioDataMgr(); // 0010CAAC
    ~AudioDataMgr(); // 00495C2C
    void openMemoryLoadedArchive(const sead::SafeString& path, sead::Heap* heap, u8 a3); // 00495834
    void openRomArchive(const sead::SafeString& path, sead::Heap* heap, u8 a3); // 004959A8
    void openMemoryArchive(void* data, sead::Heap* heap); // 00495B14
    void close(); // 004957DC
    nw::snd::SoundArchive* getArchive(); // 0057F260
    void setDataHeap(sead::AudioDataHeap* heap); // 004957A8
    bool loadData(s32 itemId, s32 loadFlags, s32 loadBlockSize, sead::AudioDataHeap* heap); // 00495BD0

    sead::AudioArchive* mArchive; // 220
    void* mBuffer; // 224
    sead::AudioDataHeap* mDataHeap; // 228
    bool mIsInitialized; // 22C
    u8 unk22D[0x3];
};
