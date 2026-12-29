#pragma once

#include "Library/OffsetListConstruct.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SoundSourceFxSendDelegate.hpp"
#include "Sound/SoundSourceMainSendDelegate.hpp"
#include "Sound/SoundSourceMainSendSetter.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Actor;
struct S_002975CC_0_8;
class SoundSource;
class SoundSourceFxSendSetter;
class SoundSourceMgr;

// Passes the value of a Fader on to all sound sources: how much of them goes to the echo.
// 0x4 bytes, as far as is known
class SoundSourceFxSendSetter
{
public:
    void set(f32 value); // 002975CC

    SoundSourceMgr* mMgr; // 0
};

// 0x4 bytes, as far as is known
struct S_002975CC_0_8
{
    SoundSource* unk0; // 0
};

// Hands out the places that sounds come from.
// 0x94 bytes, as far as is known
class SoundSourceMgr
{
public:
    SoundSourceMgr(); // 001078C0
    void free(SoundSource* source); // 0029757C
    SoundSource* allocate(Actor* actor); // 0029767C
    void update(); // 002977C8
    void setFilter(s32 frames, f32 value); // 00297450
    s32 disableAll(); // 00297648
    void enableAll(); // 0029753C
    void restorePauses(); // 002974A0
    void initialize(); // 00297750
    void onCourseEnter(); // 00297780
    void restoreAfterMenu(s32 frames); // 002976EC
    void blockSE(); // 00297724
    void setFader(s32 frames, f32 value); // 0029747C
    void setFaderForMenu(s32 frames, f32 value); // 00297610

    sead::PtrArray<SoundSource> mSources; // 0
    u8 unkC[0x8];
    sead::OffsetListHead mFree; // 14
    sead::OffsetListHead mUsed; // 24
    SoundSourceMainSendSetter mMainSendSetter; // 34
    SoundSourceMainSendDelegate mMainSendDelegate; // 38
    SoundSourceFxSendSetter mFxSendSetter; // 48
    SoundSourceFxSendDelegate mFxSendDelegate; // 4C
    Fader mFilterFader; // 5C
    Fader mFxSendFader; // 74
    f32 mFilter; // 8C
    SoundSource* unk90; // 90
};
