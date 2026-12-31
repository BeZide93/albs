#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/SystemELink.hpp"
#include "Heap/Heap.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Raw.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_004A3734();
extern u8 data_006F7E34[];

xlink::ResourceBuffer* xlink::ResourceBuffer::initialize(xlink::SystemELink* system, sead::Heap* heap, s32 resourceNum)
{
    mSystem = system;
    field<s32>(this, 0x0) = (s32)data_006F7E34;
    mResourceNum = resourceNum;
    void* p = operator new[](resourceNum << 2, heap, 4);
    mResources = (void**)p;
    __aeabi_memclr(p, resourceNum << 2);
    return this;
}

xlink::SystemELink::SystemELink(nw::eft::System* effectSystem, sead::Heap* heap, s32 a3, s32 eventNum)
{
    mUserResources.mStartEnd.mNext = &mUserResources.mStartEnd;
    mUserResources.mCount = 0;
    mUserResources.mStartEnd.mPrev = &mUserResources.mStartEnd;
    mEffectSystem = effectSystem;
    mGroupNames = NULL;
    mCallback = NULL;
    unk3C = 0;
    unk30 = 0;
    mErrorMgr = NULL;
    mEventNum = eventNum;
    mUserResourcesOffset = 0;
    void* p = operator new[]((eventNum << 6) + 8, heap, 4);
    if (p) {
        field<s32>(p, 0x0) = 64;
        field<s32>(p, 0x4) = eventNum;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_004A3734, 64, eventNum);
        p = (u8*)p + 0x8;
    }
    mEvents = (xlink::EventELink*)p;
    mNextEvent = 0;
    void* p3 = operator new(16, heap, 4);
    if (p3) ((xlink::ResourceBuffer*)p3)->initialize(this, heap, 16);
    mResourceBuffer = (xlink::ResourceBuffer*)p3;
}
