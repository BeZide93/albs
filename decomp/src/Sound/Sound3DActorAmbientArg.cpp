#include "Sound/Sound3DActorAmbientArg.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void func_0058F414(s32 a0, s32 a1)
{
    copy<3>((void*)a1, (void*)(a0 + 16));
    s32 v = field<s32>(a0, 0x1C);
    s32 v2 = field<s32>(a0, 0x20);
    field<s32>(a1, 0x14) = field<s32>(a0, 0x24);
    field<s32>(a1, 0xC) = v;
    field<s32>(a1, 0x10) = v2;
    field<s32>(a1, 0x1C) = field<s32>(a0, 0xC);
}
