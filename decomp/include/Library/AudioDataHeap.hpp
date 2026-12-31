#pragma once

#include "Library/AudioDataHeap_20.hpp"
#include "Library/SoundHeap.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class AudioDataHeap; }
namespace sead { class AudioDataMgr; }
namespace sead { class Heap; }

// 0x30 bytes
class sead::AudioDataHeap : public nw::snd::SoundHeap, public sead::AudioDataHeap_20
{
public:
    AudioDataHeap(s32 size, sead::Heap* heap); // 00494510
    ~AudioDataHeap(); // 004945B0
    void setArchive(sead::AudioDataMgr* dataMgr, nw::snd::SoundArchive* archive); // 00494504
    s32 getCurrentLevel(); // 0041E1C4

    void* mBuffer; // 24
    sead::AudioDataMgr* mDataMgr; // 28
    nw::snd::SoundArchive* mArchive; // 2C
};
