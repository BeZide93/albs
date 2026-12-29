#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Types.hpp"

struct S_00111EF0__88;
struct S_00111EF0__88_0;
struct S_00111EF0___0;
struct S_0011224C_10;
struct S_0011224C_4;
struct S_00407B44_0;
struct S_00407C6C_38;
struct S_00409F8C;
struct S_00409F8C__38;
struct S_00409F8C__84;
struct S_00409F8C__D0;
struct S_0040A180_8_0;
struct S_0040A588_;
struct S_0040B28C;
struct S_0040B28C__;
struct S_0040D9A0_0;
struct S_0040EF54;
struct S_0040EF54_;
struct S_00412744_0;
struct S_00412744__4;
struct S_00412A3C_;
struct S_0041D5DC;
struct S_0041DD74_8;
struct S_00569D88_0;
struct S_0056B678;
struct S_0056BA1C;
struct S_0056BA88;
struct S_0056BAF0;
struct S_0056D40C_;
namespace nw { namespace snd { class FileInfo; } }
namespace nw { namespace snd { class GroupInfo; } }
namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchiveParametersHook; } }
namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { class StartInfoSequenceSound; } }
namespace nw { namespace snd { class StartInfoWaveSound; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo2; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class AmbientInfo; } } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class BitFlag; } } }
namespace nw { namespace snd { namespace internal { class Command; } } }
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }
namespace nw { namespace snd { namespace internal { class OldStreamSoundInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { class SequenceLabelTable; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { class WaveArchiveInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundPlayParam; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoaderArg; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadPlayerCallback; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoaderArg; } } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x4 bytes, as far as is known
struct S_00111EF0___0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00111EF0__88_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
class nw::snd::SoundHandle
{
public:
    bool isAttachedSound(); // 0057D86C
    void stop(s32 fadeFrames); // 00110DDC
    void setVolume(s32 frames, f32 volume); // 0048BD2C
    void setPitch(f32 pitch); // 0048BD10
    void setPan(f32 pan); // 0048BCE0
    void pause(s32 fadeFrames); // 0048BCBC
    void resume(s32 fadeFrames); // 0048BCF4
    void detachSound(); // 00407A24
    void attachSound(nw::snd::internal::BasicSound* sound); // 00407A60
    void attachSoundAsTempHandle(nw::snd::internal::BasicSound* sound); // 00407A8C
    void clearAmbientInfo(); // 0040881C

    nw::snd::internal::BasicSound* mSound; // 0
};

// 0x5c bytes, as far as is known
class nw::snd::SoundPlayer
{
public:
    SoundPlayer(); // 00407FA4
    void setVolume(f32 volume); // 00407F88
    void sortPriorityList(nw::snd::internal::BasicSound* sound); // 0011224C
    void insertPriorityList(nw::snd::internal::BasicSound* sound); // 00112274
    void stopAllSound(s32 fadeFrames); // 00407AB8
    void pauseAllSound(bool flag, s32 fadeFrames); // 00407AF4
    void setBiquadFilter(s32 type, f32 value); // 00407B38
    bool appendSound(nw::snd::internal::BasicSound* sound); // 00407B44
    bool canPlaySound(s32 startPriority); // 00407C04
    void setPlayableSoundCount(s32 count); // 00407C6C
    void freePlayerHeap(nw::snd::internal::PlayerHeap* heap); // 00407CB8
    nw::snd::internal::PlayerHeap* allocPlayerHeap(); // 00407CEC
    void appendPlayerHeap(nw::snd::internal::PlayerHeap* heap); // 00407D18
    void sortPriorityList(bool isReverse); // 00407DD8
    void removeSound(nw::snd::internal::BasicSound* sound); // 0040D930
    void update(); // 00407D4C
    void setFxSend(s32 bus, f32 send); // 00407EF8

    nw::ut::internal::LinkListImpl mSoundList; // 0
    nw::ut::internal::LinkListImpl mPriorityList; // C
    nw::ut::internal::LinkListImpl mFreeHeapList; // 18
    nw::ut::internal::LinkListImpl mBusyHeapList; // 24
    s32 mPlayableSoundCount; // 30
    s32 mPlayableSoundLimit; // 34
    s32 mPlayerHeapCount; // 38
    f32 mVolume; // 3C
    f32 mLowPassFilterFrequency; // 40
    s32 mBiquadFilterType; // 44
    f32 mBiquadFilterValue; // 48
    f32 mMainSend; // 4C
    f32 mFxSend[2]; // 50
    bool mIsFirstComeBased; // 58
    u8 unk59[0x3];
};

// 0x20 bytes, as far as is known
class nw::snd::internal::StreamSoundInstanceManager
{
public:
    void* mBuffer; // 0
    u32 mBufferSize; // 4
    nw::ut::internal::LinkListImpl mPriorityList; // 8
    nw::ut::internal::LinkListImpl mFreeList; // 14
};

// 0x14 bytes, as far as is known
struct S_00407B44_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00407C6C_38
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00409F8C
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class nw::snd::internal::driver::WaveSoundLoaderArg
{
public:
    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::internal::LoadItemInfo* mWaveSoundFile; // 8
    nw::snd::SoundPlayer* mSoundPlayer; // C
};

// 0x18 bytes, as far as is known
class nw::snd::StartInfoSequenceSound
{
public:
    void* mSequenceFile; // 0
    const char* mStartLabel; // 4
    u32 mBankIds[4]; // 8
};

// 0xc bytes, as far as is known
struct S_0040A588_
{
    nw::ut::BinaryFileHeader* unk0; // 0
    u8 unk4[0x5];
    s8 unk9; // 9
    u8 unkA[0x2];
};

// 0x8 bytes, as far as is known
class nw::snd::SoundArchiveParametersHook
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual s32 vf08() = 0; // v08
    virtual void readSoundInfo(u32 soundId, nw::snd::SoundInfo* info) = 0; // v0C
    virtual void readBankInfo(u32 bankId, void* info) = 0; // v10
    virtual void readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* info) = 0; // v14
    virtual void readSoundGroupInfo(u32 groupId, void* info) = 0; // v18
    virtual void readGroupInfo(u32 groupId, nw::snd::GroupInfo* info) = 0; // v1C
    virtual void readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* info) = 0; // v20
    virtual void readFileInfo(u32 fileId, nw::snd::FileInfo* info, s32 index) = 0; // v24
    virtual void readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* info) = 0; // v28
    virtual void readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* info) = 0; // v2C
    virtual void readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info) = 0; // v30
    virtual void readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* info) = 0; // v34
    virtual void readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info) = 0; // v38
    virtual void readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* info) = 0; // v3C
    virtual s32 vf40() = 0; // v40
    virtual u32 getSoundUserParam(u32 soundId, u32 userParam) = 0; // v44

    bool mIsEnabled; // 4
    u8 unk5[0x3];
};

// 0x18 bytes, as far as is known
struct S_0040B28C
{
    nw::snd::SoundDataManager* unk0; // 0
    const char* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    nw::snd::SoundPlayer* unk10; // 10
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_0040B28C__
{
    s8 unk0; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundLoaderArg
{
public:
    SequenceSoundLoaderArg(nw::snd::SoundArchive* soundArchive, nw::snd::SoundDataManager* soundDataManager, nw::snd::internal::LoadItemInfo* sequenceFile, nw::snd::internal::LoadItemInfo* bankFiles, nw::snd::SoundPlayer* soundPlayer); // 0041B564

    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::internal::LoadItemInfo* mSequenceFile; // 8
    nw::snd::internal::LoadItemInfo* mBankFiles[4]; // C
    nw::snd::SoundPlayer* mSoundPlayer; // 1C
};

// 0x10 bytes, as far as is known
struct S_0040D9A0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
class nw::snd::WaveSoundInfo
{
public:
    u32 mIndex; // 0
    u32 mAllocTrackCount; // 4
    u8 mChannelPriority; // 8
    bool mIsReleasePriorityFix; // 9
    u8 unkA[0x2];
};

// 0x14 bytes, as far as is known
struct S_00412744_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
class nw::snd::StartInfoWaveSound
{
public:
    void* mWaveFile; // 0
    u8 unk4[0x5];
    s8 mWaveType; // 9
    u8 unkA[0xa];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::WaveSoundFileReader
{
public:
    WaveSoundFileReader(void* file); // 0041297C
    bool readNoteInfo(nw::snd::internal::WaveSoundNoteInfo* info, s32 waveSoundIndex, s32 noteIndex); // 0056C5EC
    static void* getInfoBlock(nw::ut::BinaryFileHeader* file); // 0056A244
    bool readPlayParam(nw::snd::internal::WaveSoundPlayParam* outParam, s32 index); // 0056C6A8

    void* mFile; // 0
    void* mInfoBlock; // 4
};

// 0x4 bytes, as far as is known
struct S_0041D5DC
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0041DD74_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_0040A180_8_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00569D88_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// A word of flags, followed by one word for each flag that is set.
// 0x4 bytes, as far as is known
class nw::snd::internal::BitFlag
{
public:
    bool getValue(u32* outValue, s32 bit); // 0056D40C

    u32 mFlags; // 0
};

// 0xc bytes, as far as is known
class nw::snd::internal::WaveSoundInfoRecord
{
public:
    u8 getChannelPriority(); // 0056B4A0
    s32 isReleasePriorityFix(); // 0056B4C8

    s32 unk0; // 0
    s32 unk4; // 4
    nw::snd::internal::BitFlag mOptions; // 8
};

// 0xc bytes, as far as is known
class nw::snd::internal::WaveArchiveInfoRecord
{
public:
    s32 getWaveCount(); // 0056B658

    u32 mFileId; // 0
    bool mIsLoadIndividual; // 4
    u8 unk5[0x3];
    nw::snd::internal::BitFlag mOptions; // 8
};

// 0x10 bytes, as far as is known
struct S_0056B678
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
class nw::snd::internal::SequenceSoundInfoRecord
{
public:
    void getBankIds(u32* outBankIds); // 0056B678
    s32 getStartOffset(); // 0056B6D8
    s32 getChannelPriority(); // 0056B6F8
    bool isReleasePriorityFix(); // 0056B720

    u8 unk0[0x4];
    s32 mBankIdTableOffset; // 4
    u32 mAllocTrackFlags; // 8
    nw::snd::internal::BitFlag mOptions; // C
};

// How sound archives older than version 2.3.1.0 describe a stream sound.
// 0x1c bytes, as far as is known
class nw::snd::internal::OldStreamSoundInfoRecord
{
public:
    s32 getLoopEndFrame(); // 0056B754
    s32 getLoopStartFrame(); // 0056B774
    s32 getStreamType(); // 0056B794
    void* getTrackInfoTable(); // 0056B7BC
    bool isLoop(); // 0056B7D8

    u16 mAllocTrackFlags; // 0
    u16 mAllocChannelCount; // 2
    s32 mTrackInfoTableType; // 4
    s32 mTrackInfoTableOffset; // 8
    u8 unkC[0xc];
    nw::snd::internal::BitFlag mOptions; // 18
};

// 0x20 bytes, as far as is known
class nw::snd::internal::StreamSoundInfoRecord
{
public:
    void* getSendValue(); // 0056B4F4
    void* getTrackInfoTable(); // 0056B500
    void* getExtension(); // 0056B51C

    u16 mAllocTrackFlags; // 0
    u16 mAllocChannelCount; // 2
    s32 mTrackInfoTableType; // 4
    s32 mTrackInfoTableOffset; // 8
    f32 mPitch; // C
    u8 unk10[0x4];
    s32 mSendValueOffset; // 14
    s32 mExtensionType; // 18
    s32 mExtensionOffset; // 1C
};

// 0x4 bytes, as far as is known
struct S_0056D40C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0011224C_10
{
    S_0011224C_10* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00111EF0__88
{
    S_00111EF0__88_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0011224C_4
{
    S_0011224C_4* unk0; // 0
};

// 0xd4 bytes, as far as is known
struct S_00409F8C__84
{
    S_00409F8C__84* unk0; // 0
    u8 unk4[0xcc];
    nw::snd::internal::driver::SoundThreadPlayerCallback* unkD0; // D0
};

// 0x1a8 bytes, as far as is known
struct S_00409F8C__38
{
    S_00409F8C__38* unk0; // 0
    u8 unk4[0x1a0];
    nw::snd::internal::driver::SoundThreadPlayerCallback* unk1A4; // 1A4
};

// 0x10 bytes, as far as is known
struct S_0040EF54_
{
    u8 unk0; // 0
    u8 unk1[0xf];
};

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceLabelTable
{
public:
    bool getOffset(const char* label, u32* outOffset); // 0056BAF8

    s32 mCount; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00409F8C__D0
{
    S_00409F8C__D0* unk0; // 0
};

// 0x14 bytes, as far as is known
class nw::snd::internal::AmbientInfo
{
public:
    void* mParamUpdateCallback; // 0
    void* mArgUpdateCallback; // 4
    void* mArgAllocatorCallback; // 8
    void* mArg; // C
    u32 mArgSize; // 10
};

// 0x4 bytes, as far as is known
struct S_00412744__4
{
    S_00412744__4* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00412A3C_
{
    S_00412A3C_* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x48 bytes, as far as is known
class nw::snd::internal::Command
{
public:
    nw::snd::internal::Command* mNext; // 0
    DriverCommandId mId; // 4
    u8 unk5[0x3];
    s32 mTag; // 8
    u32 mEndIndex; // C
    u8 unk10; // 10
    u8 unk11[0x3];
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x64 bytes, as far as is known
struct S_0056BA1C
{
    u8 unk0[0x8];
    nw::snd::SoundPlayer unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_0056BA88
{
    u8 unk0[0x8];
    nw::snd::internal::SequenceLabelTable unk8; // 8
};

// 0x1c bytes, as far as is known
class nw::snd::SoundArchivePlayerInfo
{
public:
    s32 mSequenceSoundCount; // 0
    s32 mSequenceTrackCount; // 4
    s32 mStreamSoundCount; // 8
    s32 mStreamTrackCount; // C
    s32 mStreamChannelCount; // 10
    s32 mWaveSoundCount; // 14
    s32 mWaveTrackCount; // 18
};

// 0x18 bytes, as far as is known
class nw::snd::SoundInfo
{
public:
    u32 mFileId; // 0
    u32 mPlayerId; // 4
    s32 mActorPlayerId; // 8
    s32 mPlayerPriority; // C
    s32 mVolume; // 10
    u8 mPanMode; // 14
    u8 mPanCurve; // 15
    bool mIsFrontBypass; // 16
    u8 unk17[0x1];
};

// 0x1c bytes, as far as is known
class nw::snd::SequenceSoundInfo
{
public:
    u32 mStartOffset; // 0
    u32 mBankIds[4]; // 4
    u32 mAllocTrackFlags; // 14
    u8 mChannelPriority; // 18
    bool mIsReleasePriorityFix; // 19
    u8 unk1A[0x2];
};

// 0x40 bytes, as far as is known
class nw::snd::StreamSoundInfo
{
public:
    u16 mAllocTrackFlags; // 0
    u16 mAllocChannelCount; // 2
    u8 unk4[0x34];
    f32 mPitch; // 38
    u8 mMainSend; // 3C
    u8 mFxSend[2]; // 3D
    u8 mStreamType; // 3F
};

// 0xc bytes, as far as is known
class nw::snd::StreamSoundInfo2
{
public:
    bool mIsLoop; // 0
    u8 unk1[0x3];
    u32 mLoopStartFrame; // 4
    u32 mLoopEndFrame; // 8
};

// 0x2 bytes, as far as is known
struct S_0040EF54
{
    u8 unk0; // 0
    u8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_0056BAF0
{
    s32 unk0; // 0
};
