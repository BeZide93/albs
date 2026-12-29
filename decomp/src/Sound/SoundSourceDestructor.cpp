#include "Sound/SoundSourceDestructor.hpp"

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006CE070[];

s32 func_0058E918(S_0058E918* a0)
{
    field<s32>(a0, -0x4) = (s32)data_006CE070;
    a0->unk0 = (s32)data_006CE0A4;
    S_0058E918_10* s_0058E918_10 = a0->unk10;
    vcall<void>(s_0058E918_10, 0x14);
    (((sead::IDisposer*)(sead::IDisposer*)a0))->sead::IDisposer::~IDisposer();
    return (s32)((u8*)a0 + -0x4);
}
