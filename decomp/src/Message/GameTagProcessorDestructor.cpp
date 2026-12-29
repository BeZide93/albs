#include "Message/GameTagProcessorDestructor.hpp"

#include "Library/FontTagProcessor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006DC714[];
extern u8 data_006DC738[];

s32 func_0058E960(sead::IDisposer* a0)
{
    field<s32>(a0, -0x4) = (s32)data_006DC714;
    field<s32>(a0, 0x0) = (s32)data_006DC738;
    a0->sead::IDisposer::~IDisposer();
    (((nw::font::TagProcessorBase*)(nw::font::TagProcessorBase*)((u8*)a0 + -0x4)))->nw::font::TagProcessorBase::~TagProcessorBase();
    return (s32)((u8*)a0 + -0x4);
}
