#pragma once

#include "Raw.hpp"
#include "Sound/SoundActor.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ResourceLevel;
class SEPlayer;
struct S_001078C0;
struct S_001078C0_0;
struct S_001078C0_1C;
struct S_001078C0_8;
struct S_C_006CE070_0;
class SndObj;
class SoundStartQueue;
namespace sead { class Heap; }

// A heap and the up to 196 resources that were loaded into it.
// 0x328 bytes, as far as is known
class ResourceLevel
{
public:
    ResourceLevel(); // 001066DC

    sead::Heap* mHeap; // 0
    sead::Heap* mSubHeap; // 4
    sead::Heap* mArchiveHeap; // 8
    sead::PtrArrayImpl mResources; // C
    void* mResourceBuffer[196]; // 18
};

// 0x94 bytes, as far as is known
struct S_001078C0
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_001078C0_8* unk8; // 8
    S_C_006CE070_0* unkC; // C
    S_C_006CE070_0* unk10; // 10
    sead::ListNode unk14; // 14
    S_001078C0_1C* unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    S_001078C0* unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    S_001078C0* unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    u8 unk5C[0x2c];
    s32 unk88; // 88
    f32 unk8C; // 8C
    f32 unk90; // 90
};

// 0x60 bytes, as far as is known
struct S_001078C0_0
{
    u8 unk0[0x60];
};

// 0x4 bytes, as far as is known
struct S_001078C0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001078C0_1C
{
    u8 unk0[0x4];
};

// Plays sounds that have no place: menus, jingles, the player's own.
// 0x88 bytes, as far as is known
class SEPlayer
{
public:
    SEPlayer(); // 00106FC4
    void playHeartRecover(); // 0025B904
    bool canPlay(s32 soundId); // 0025B970
    SndObj* hold(const sead::SafeString& name); // 0025BAAC
    SndObj* hold(s32 soundId); // 0025BAE4
    void stop(const sead::SafeString& name, s32 fadeFrames); // 0025BCAC
    void stop(s32 soundId, s32 fadeFrames); // 0025BCE8
    SndObj* play(const sead::SafeString& name); // 0025BDA4
    SndObj* play(s32 soundId); // 0025BE98
    void update(); // 0025BF90
    void initialize(); // 0025BC5C
    void updateSwitchTimer(s32 framesLeft); // 0025B894
    void playTalkSE(const sead::SafeString& name); // 0025B8E8

    nw::snd::SoundActor mSoundActor; // 0
    sead::ListImpl mSounds; // 58
    s32 mSoundsOffset; // 64
    s32 mHeartTimer; // 68
    s32 unk6C; // 6C
    s32 mHeartCount; // 70
    s32 unk74; // 74
    s32 mHeldSoundId; // 78
    s32 mTimerSoundId; // 7C
    s32 mTimerFrames; // 80
    bool mIsEnabled; // 84
    u8 unk85; // 85
    bool mIsTalkEnabled; // 86
    u8 unk87[0x1];
};

// Sounds that were asked for in this frame and start with the next update.
// 0x10 bytes, as far as is known
class SoundStartQueue
{
public:
    SoundStartQueue(); // 00107AE0
    void add(SndObj* sound); // 00297950
    void startAll(); // 0049F5A8

    sead::ListImpl mSounds; // 0
    s32 mSoundsOffset; // C
};
