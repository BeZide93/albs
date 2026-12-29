#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void func_0049F7B8(sead::TaskCreateArg* a0, sead::TaskClassId* a1, s32 a2)
{
    new (a0) sead::TaskCreateArg(a1);
    field<s32>(a0, 0x68) = 0;
    a0->mFader = (sead::FaderTaskBase*)a2;
}
