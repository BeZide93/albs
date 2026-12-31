#pragma once

#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/Fader.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NewSoundList;
struct S_00199F6C_14;
struct S_0019A2DC;
struct S_0019A2DC_14;
struct S_0019A2DC_14_0;
struct S_0019A414;
struct S_0019A414_8;
struct S_001DF678_24;
struct S_001E0090_60;
struct S_001E0090_70;
struct S_00379AF4_2C;
struct S_004090E0_0;
struct S_00409100_0;
struct S_00409100__;
struct S_005699DC;
class SndObj;
class SoundGroup;
class SoundGroupMgr;
class SoundHandle;
class SoundSource;
namespace nw { namespace snd { class MemorySoundArchive; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundStartable; } }
namespace nw { namespace snd { class StartInfo; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace sead { class Audio3DActorCtr; }
namespace xlink { class LocatorSLink; }

// 0x6c bytes, as far as is known
struct S_00199F6C_14
{
    u8 unk0[0x6c];
};

// 0x20 bytes, as far as is known
struct S_0019A2DC_14_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x10 bytes, as far as is known
struct S_0019A414
{
    u8 unk0[0x8];
    S_0019A414_8* unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001DF678_24
{
    nw::snd::internal::BasicSound* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E0090_60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00379AF4_2C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_004090E0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x44 bytes, as far as is known
struct S_00409100__
{
    s32 unk0; // 0
    u8 unk4[0x3c];
    s32 unk40; // 40
};

// 0xc bytes, as far as is known
struct S_00409100_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0019A2DC_14
{
    S_0019A2DC_14_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0019A414_8
{
    u8 unk0[0x1a];
    s16 unk1A; // 1A
};

// 0x4 bytes, as far as is known
struct S_001E0090_70
{
    u8 unk0[0x4];
};

// 0x3c bytes, as far as is known
struct S_0019A2DC
{
    u8 unk0[0x14];
    S_0019A2DC_14* unk14; // 14
    u8 unk18[0x20];
    s32 unk38; // 38
};

// All sounds with one id. Its flags: 1 makes later ones quieter, 2 starts them one after the other, 4 keeps the sum of their volumes in bounds, 8 replaces those that start together by one sound, 16 merges all into one.
// 0xac bytes, as far as is known
class SoundGroup
{
public:
    SoundGroup(); // 0010A4CC
    void normalizeVolume(); // 00321900
    void updateMergedSound(); // 00321A24
    void startSounds(); // 00321D9C
    void reset(); // 003221DC
    void add(SndObj* sound); // 00322274
    void update(); // 003222C4
    void addFlag(s32 flag); // 003223B8
    bool hasSounds(); // 0054D254

    sead::ListNode mListNode; // 0
    sead::ListImpl mSounds; // 8
    s32 mSoundsOffset; // 14
    s32 mFlags; // 18
    s32 mStartedNum; // 1C
    s32 mPrevStartedNum; // 20
    s32 mMergedSoundId; // 24
    s32 mSoundId; // 28
    u16 mOverlapFrames; // 2C
    u16 unk2E; // 2E
    Fader mVolume; // 30
    Fader mPan; // 48
    Fader mSurroundPan; // 60
    Fader mFxSend; // 78
    Fader mLowPassFilterFrequency; // 90
    bool mIsPaused; // A8
    u8 unkA9[0x3];
};

// 0x38 bytes, as far as is known
class SoundGroupMgr
{
public:
    SoundGroupMgr(); // 00107E6C
    void update(); // 00429AA4
    SoundGroup* find(s32 soundId); // 00379AF4
    SoundGroup* create(s32 soundId, SndObj* sound); // 00379B54
    void addNewSound(SndObj* sound); // 00429A78
    bool isNewSound(s32 soundId); // 0057049C

    sead::PtrArray<SoundGroup> mGroups; // 0
    u8 unkC[0x8];
    sead::OffsetListHead mFree; // 14
    sead::OffsetListHead mUsed; // 24
    NewSoundList* mNewSounds; // 34
};

// 0x4 bytes, as far as is known
struct S_005699DC
{
    s32 unk0; // 0
};

// A place sounds come from: follows a position and holds the sounds playing there.
// 0x50 bytes, as far as is known
class SoundSource
{
public:
    SoundSource(); // 00109994
    virtual s32 startSound(nw::snd::SoundHandle* handle, s32 soundId, s32* outKind); // 0019A4D4 v00
    virtual s32 holdSound(nw::snd::SoundHandle* handle, s32 soundId, s32* outKind); // 0019A364 v04
    virtual void setPosition(sead::Vector3f* position); // 0019A6AC v08
    virtual s32 vf0C(); // 004A6C58 v0C
    virtual s32 vf10(); // 004A6C50 v10
    virtual void stopByLocator(xlink::LocatorSLink* locator); // 0019A6BC v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void fadeByLocator(xlink::LocatorSLink* locator); // 0019A414 v28
    SndObj* func_00199C7C(s32 a1, SoundHandle* a2, s32 a3, s32 a4); // 00199C7C
    SndObj* func_0019A020(const sead::SafeString& a1, s32 a2, s32* a3); // 0019A020
    SndObj* play(const sead::SafeString& name); // 0019A014
    SndObj* play(s32 soundId, SoundHandle* handle); // 0019AA88
    void stopAll(); // 0019A848
    void resume(); // 0019A9DC
    void pause(); // 0019A778
    void stop(s32 soundId, s32 fadeFrames); // 0019A6DC
    bool hasSounds(); // 0052781C
    bool isPlaying(const sead::SafeString& name); // 00527794
    void setPosition(const sead::Vector3f& position); // 0019A4C4
    void pauseAll(); // 00199EC8
    SndObj* play(const sead::SafeString& name, SoundHandle* handle); // 0019AA44
    SndObj* findSound(const sead::SafeString& name); // 0052782C
    sead::Vector3f* getPosition(); // 00199F6C
    void removeStoppedSounds(); // 0019A2EC
    void restorePause(); // 0019A38C
    void initialize(); // 0019A6C8
    sead::Vector3f* getVelocity(); // 00199F78
    s32 getUserParam(); // 0019A23C
    void setMainSend(f32 send); // 00199F84
    void setFxSend(f32 send); // 0019A248

    sead::IDisposer unk4; // 4
    sead::Audio3DActorCtr* mSoundActor; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    sead::ListImpl mSounds; // 28
    s32 mSoundsOffset; // 34
    s32 mActorId; // 38
    s32 mNum; // 3C
    f32 mMainSend; // 40
    f32 mFxSend; // 44
    bool mIsPaused; // 48
    u8 unk49; // 49
    u8 unk4A; // 4A
    bool mIsSEBlocked; // 4B
    u8 unk4C; // 4C
    bool mIsUsed; // 4D
    u8 unk4E[0x2];
};

// 0x4 bytes, as far as is known
class nw::snd::SoundStartable
{
public:
    SEAD_RTTI_BASE(nw::snd::SoundStartable);
    s32 startSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo); // 004090A0
    s32 prepareSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo); // 004090E0
    s32 holdSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo); // 00409100

};

void func_0019A2DC(S_0019A2DC* a0); // 0019A2DC
s32 func_005699DC(nw::snd::MemorySoundArchive* a0, s32 a1, s32 a2, S_005699DC* a3); // 005699DC
