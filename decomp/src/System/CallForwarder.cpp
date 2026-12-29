#include "System/CallForwarder.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void CallForwarder::vf0C(void* memory)
{
    S_C_006D1A70_4* s_C_006D1A70_4 = unk4;
    vcall<void>(s_C_006D1A70_4, 0x1C, memory);
}

void* CallForwarder::vf08(s32 size, s32 alignment)
{
    S_C_006D1A70_4* s_C_006D1A70_4 = unk4;
    return vcall<void*>(s_C_006D1A70_4, 0x18, size, alignment);
}

CallForwarder::CallForwarder()
{
    unk4 = NULL;
}
