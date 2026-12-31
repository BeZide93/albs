#pragma once

#include "Scene/ColorFade.hpp"
#include "Types.hpp"

class FilterFade;
struct S_C_006E801C_0;

// 0x14 bytes, as far as is known
struct S_C_006E801C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// A ColorFade that lets the filters move on while the screens are covered.
// 0x38 bytes, as far as is known
class FilterFade : public ColorFade
{
public:
    virtual bool update(); // 0039FE14 v08
};
