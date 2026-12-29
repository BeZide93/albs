#pragma once

#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class FaderDrawInfo;
class FaderNone;
struct S_C_006D6AA0_0;
struct S_C_006D6AA0_17C;
struct S_C_006D6AA0_1D4;
struct S_C_006D6AA0_5C;
namespace sead { class TaskConstructArg; }

// 0x180 bytes, as far as is known
struct S_C_006D6AA0_5C
{
    u8 unk0[0x130];
    sead::MethodTreeNode unk130; // 130
};

// 0x4 bytes, as far as is known
struct S_C_006D6AA0_1D4
{
    u8 unk0[0x4];
};

// 0x60 bytes, as far as is known
struct S_C_006D6AA0_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
    s32 unk48; // 48
    u8 unk4C[0xc];
    s32 unk58; // 58
    s32 unk5C; // 5C
};

// 0x4 bytes, as far as is known
struct S_C_006D6AA0_17C
{
    s32* unk0; // 0
};

// 0x1ec bytes, as far as is known
class FaderNone : public FaderBase
{
public:
    FaderNone(sead::TaskConstructArg* arg, const char* name) : FaderBase(arg, name) {}
    SEAD_RTTI_OVERRIDE(FaderNone, FaderBase);
    ~FaderNone(); // 0025D870
    virtual void startFade(); // 0025D85C v68
    virtual void drawFade(FaderDrawInfo* info); // 0025D86C v6C

};
