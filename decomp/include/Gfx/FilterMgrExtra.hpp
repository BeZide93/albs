#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FilterMgr;
class GlassFilter;
struct S_0027033C_;
struct S_0027033C_10;
struct S_002706E0_10;
struct S_002706E0_20;
namespace sead { class Color4u8; }
namespace sead { class Heap; }

// 0x60 bytes, as far as is known
class FilterMgr
{
public:
    static FilterMgr* createInstance(sead::Heap* heap); // 002701E0
    void calc(); // 002709CC
    void showGlassFilter(bool isInstant); // 00270878
    void hideGlassFilter(); // 00270954
    void exitCourse(); // 002700A8
    void prepareCourse(); // 00270114
    void endExtraFilter(s32 frames); // 00270784
    void suspendExtraFilter(bool isScrollingOnly, s32 frames); // 00270300
    void resumeExtraFilter(s32 frames); // 002706E0
    void hideExtraFilters(s32 frames); // 002707A4
    void startExtraFilter(const sead::SafeString& name, sead::Color4u8* color, s32 frames); // 0027033C

    s32 unk0; // 0
    u8 unk4[0xc];
    GlassFilter* mGlassFilter; // 10
    GlassFilter* mExtraFilters[2]; // 14
    GlassFilter* mCurrentExtraFilter; // 1C
    GlassFilter* mSuspendedExtraFilter; // 20
    u8 unk24[0x34];
    sead::Heap* mHeap; // 58
    bool mIsGlassFilterOff; // 5C
    bool mShowsGlassFilterAgain; // 5D
    u8 unk5E[0x2];
};

// 0x4 bytes, as far as is known
struct S_0027033C_
{
    s32 unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_0027033C_10
{
    u8 unk0[0x13];
    u8 unk13; // 13
    u8 unk14[0x4];
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x15];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x38 bytes, as far as is known
struct S_002706E0_20
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    u8 unk24[0x10];
    u8 unk34; // 34
    u8 unk35[0x3];
};

// 0x38 bytes, as far as is known
struct S_002706E0_10
{
    u8 unk0[0x13];
    u8 unk13; // 13
    u8 unk14[0x4];
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x15];
    u8 unk35; // 35
    u8 unk36[0x2];
};
