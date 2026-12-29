#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class ArrowIcon;
struct S_00168260;
struct S_00168260_C;
struct S_00168260_C_10;
struct S_00168260_C_10_0;
struct S_00254ECC;
struct S_00254ECC_14;

// 0x38 bytes, as far as is known
struct S_00168260_C
{
    u8 unk0[0x10];
    S_00168260_C_10* unk10; // 10
    u8 unk14[0x21];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x14 bytes, as far as is known
struct S_00168260_C_10_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_00254ECC_14
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00168260_C_10
{
    S_00168260_C_10_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00168260
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00168260_C* unkC; // C
};

// 0x18 bytes, as far as is known
struct S_00254ECC
{
    u8 unk0[0x14];
    S_00254ECC_14* unk14; // 14
};

// The arrow below a text that says that it goes on; touching it closes it.
// 0x44 bytes
class ArrowIcon : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(ArrowIcon, InOutWidget);
    ArrowIcon(AnimLayout* parent, const sead::SafeString& partName); // 00254EFC
    virtual void startIn(); // 002313C4 v14
    virtual void startWait(); // 00254E90 v24
    virtual void updateWait(); // 00254E18 v28
    virtual void onHidden(); // 00254ED8 v34

    LayoutAnim mLoopAnim; // 38
};

void func_00231444(LayoutAnim* a0); // 00231444
