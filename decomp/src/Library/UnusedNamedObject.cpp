#include "Library/UnusedNamedObject.hpp"

#include "Raw.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "Scene/ColorSet.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

extern u8 data_006F67E4[];

// An object with an empty name of up to 128 characters; nothing uses it after it is made.
S_004941D0* func_004941D0(S_004941D0* a0)
{
    a0->unk0 = (s32)data_006F67E4;
    a0->unk4.mStringTop = (const char*)&a0->unk10;
    a0->unk4.mBufferSize = 128;
    field<s32>(a0, 0x4) = (s32)data_006F7088;
    ((char*)a0->unk4.mStringTop)[127] = 0;
    field<s32>(a0, 0x4) = (s32)data_006F6B40;
    a0->unk4.copy(" \t\r\n");
    field<s32>(a0, 0x4) = (s32)data_006F5B80;
    return a0;
}

void func_004942CC(S_004942CC* a0)
{
    a0->unk0 = (s32)data_006F67E4;
}
