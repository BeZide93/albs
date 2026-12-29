#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Types.hpp"

struct S_00416FB4_0;
struct S_0041B66C_0;
struct S_0041B66C_84;
struct S_0041B66C_84_0;
struct S_0041B66C_F0;
struct S_0041B9E0;
struct S_0041BE78_0;
struct S_0041BE78_84_0;
struct S_0041C6E8;
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { class WaveArchiveFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveArchiveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class DisposeCallback; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class DisposeCallbackManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoadInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundSetupArg; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundStartInfo; } } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveArchiveFileReader
{
public:
    WaveArchiveFileReader(void* file, bool isLoadIndividual); // 004134E4
    WaveArchiveFileReader(); // 0041359C
    void* getWaveFile(s32 waveIndex); // 0056C9A4
    void* setWaveFile(s32 waveIndex, void* waveFile); // 0041343C
    u32 getWaveFileSize(s32 waveIndex); // 0056C9FC
    u32 getWaveFileCount(); // 0056CA24
    bool hasLoadTable(); // 0056CA3C
    s32 getWaveFileOffset(s32 waveIndex); // 0056CA78
    void initialize(void* file, bool isLoadIndividual); // 00413394
    void finalize(); // 004134C0
    void clearLoadTable(); // 00413470

    void* mFile; // 0
    nw::snd::internal::WaveArchiveInfoBlock* mInfoBlock; // 4
    void** mLoadTable; // 8
    bool mIsInitialized; // C
    u8 unkD[0x3];
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundStartInfo
{
public:
    s32 mSequenceOffset; // 0
    u8 mStartOffsetType; // 4
    u8 unk5[0x3];
    s32 mStartOffset; // 8
};

// 0xc bytes, as far as is known
struct S_00416FB4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x34 bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundLoadInfo
{
public:
    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::SoundPlayer* mSoundPlayer; // 8
    nw::snd::internal::LoadItemInfo mSequenceFile; // C
    nw::snd::internal::LoadItemInfo mBankFiles[4]; // 14
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundSetupArg
{
public:
    nw::snd::internal::driver::MmlSequenceTrackAllocator* mTrackAllocator; // 0
    u32 mAllocTracks; // 4
    nw::snd::internal::SequenceNoteOnCallback* mNoteOnCallback; // 8
};

// 0x14 bytes, as far as is known
struct S_0041BE78_84_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_0041BE78_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0041B66C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0041B66C_84_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0041B66C_F0
{
    u8 unk0[0x4];
};

// 0x94 bytes, as far as is known
struct S_0041C6E8
{
    u8 unk0[0x90];
    s32 unk90; // 90
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::DisposeCallbackManager
{
public:
    static nw::snd::internal::driver::DisposeCallbackManager* getInstance(); // 0041C81C
    void registerDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback); // 0041C870
    void unregisterDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback); // 0041C880
    void dispose(void* start, u32 size); // 0041C888

    nw::ut::internal::LinkListImpl mCallbackList; // 0
};

// Told before memory with sound data is given back, so that nothing goes on playing from it.
// 0xc bytes, as far as is known
class nw::snd::internal::driver::DisposeCallback
{
public:
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mDisposeLink; // 4
};

// 0xc bytes, as far as is known
struct S_0041B9E0
{
    u8 unk0[0x1];
    u8 unk1; // 1
    u16 unk2; // 2
    s32 unk4; // 4
    s16 unk8; // 8
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
struct S_0041B66C_84
{
    S_0041B66C_84_0* unk0; // 0
};

s32 convertU64ToFloat(s32 low, s32 high); // 00691F28
s32 convertS64ToFloat(s32 low, s32 high); // 00691F30
s32 _frem(s32 x, s32 y); // 00691F88
s64 func_006920B0(s32 a0, s32 a1); // 006920B0
u64 convertSpecialToU64(s32 raw); // 006920F8

extern s32 sDisposeCallbackManagerGuard;
extern s32 data_007A3DA4;
extern s16 sGlobalSequenceVariables[16];
extern nw::snd::internal::driver::DisposeCallbackManager sDisposeCallbackManager;
extern nw::ut::internal::LinkListNode* data_007A87DC;
extern nw::ut::internal::LinkListNode* data_007A87E0;
