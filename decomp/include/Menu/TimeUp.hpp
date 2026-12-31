#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00453950_0;
struct S_00453950_1C;
struct S_00453950_88;
struct S_00453950_88_0;
struct S_C_006F1E64_80;
struct S_C_006F1E64_88;
struct S_C_006F1E64_88_0;
class TimeUp;
namespace nw { namespace lyt { class Pane; } }

// 0x54 bytes, as far as is known
struct S_00453950_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x4 bytes, as far as is known
struct S_00453950_88
{
    S_00453950_88_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F1E64_88
{
    S_C_006F1E64_88_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F1E64_80
{
    u8 unk0[0x4];
};

// 0x45 bytes, as far as is known
struct S_00453950_88_0
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x71 bytes, as far as is known
struct S_00453950_1C
{
    u8 unk0[0x70];
    u8 unk70; // 70
};

// 0x45 bytes, as far as is known
struct S_C_006F1E64_88_0
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// Counts the last five seconds down in large digits and then says that the time is up.
// 0xa8 bytes, as far as is known
class TimeUp : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(TimeUp, LayoutWindow);
    TimeUp(); // 00453A7C
    virtual void startIn(); // 00453A1C v14
    virtual void updateWait(); // 004538C0 v28
    virtual void startOut(); // 00453A34 v2C
    virtual s32 getFramesLeft() = 0; // v4C
    virtual s32 getAnimMode(s32 index); // 00575A78 v50
    void show(s16 index); // 00453950

    LayoutAnim mAnim; // 74
    sead::PtrArray<nw::lyt::Pane> mPicturePanes; // 80
    nw::lyt::Pane* mPicturePaneBuffer[6]; // 8C
    s32 mIndex; // A4
};

extern sead::SafeString sTimeUpName;
extern sead::SafeString sTimeUpTAnimNames[6];
extern sead::SafeString sTimeUpTPaneNames[6];
extern sead::SafeString sTimeUpTPicturePaneNames[6];
