#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/KMapArea.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class KMap;
struct S_00461274;
struct S_C_006F2244_74;

// 0x7c bytes, as far as is known
struct S_00461274
{
    u8 unk0[0xf];
    u8 unkF; // F
    u8 unk10[0x6c];
};

// 0x4 bytes, as far as is known
struct S_C_006F2244_74
{
    u8 unk0[0x4];
};

// Numbers on the area map: how many Maiamais each area still has.
// 0x16c bytes, as far as is known
class KMap : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(KMap, LayoutWindow);
    KMap(); // 00461274
    virtual void startIn(); // 00461048 v14
    virtual void updateWait(); // 0046100C v28
    void updateNumbers(bool isAnimated); // 004610A0

    s32 mAreaNum; // 74
    s32 mShownTotal; // 78
    KMapArea mAreas[10]; // 7C
};
