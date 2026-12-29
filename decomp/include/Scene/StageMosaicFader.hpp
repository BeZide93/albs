#pragma once

#include "Gfx/MosaicCapture.hpp"
#include "Scene/MosaicFader.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_003C1FC4;
struct S_003C209C;
struct S_003C209C_1EC;
class StageMosaicFader;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_003C1FC4
{
    s32 unk0; // 0
};

// 0x1f0 bytes, as far as is known
struct S_003C209C
{
    s32 unk0; // 0
    u8 unk4[0x1e8];
    S_003C209C_1EC* unk1EC; // 1EC
};

// 0x98 bytes, as far as is known
struct S_003C209C_1EC
{
    s32 unk0; // 0
    u8 unk4[0x88];
    s32 unk8C; // 8C
    u8 unk90[0x2];
    u8 unk92; // 92
    u8 unk93; // 93
    u8 unk94; // 94
    u8 unk95[0x3];
};

// A MosaicFader that keeps its pictures in the stage manager's heap and doesn't go on before the mosaic is complete.
// 0x1f0 bytes, as far as is known
class StageMosaicFader : public MosaicFader
{
public:
    SEAD_RTTI_OVERRIDE(StageMosaicFader, MosaicFader);
    StageMosaicFader(sead::TaskConstructArg* arg) : MosaicFader(arg) {} // 003C209C
    ~StageMosaicFader(); // 003C2148
    virtual void onFadeChange(s32* change); // 003C1FC4 v5C
    virtual void waitForMosaic(); // 003C1F8C v74

};
