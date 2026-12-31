#include "Sound/ResourceBuffer.hpp"

#include "Effect/SystemELink.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_004A72B4();
extern u8 data_006F7FD8[];

xlink::ResourceBuffer* xlink::ResourceBuffer::initializeForSound(xlink::SystemSLink* system, sead::Heap* heap, s32 resourceNum)
{
    mSystem = (xlink::SystemELink*)system;
    field<s32>(this, 0x0) = (s32)data_006F7FD8;
    mResourceNum = resourceNum;
    void* p = operator new[](resourceNum << 2, heap, 4);
    mResources = (void**)p;
    __aeabi_memclr(p, resourceNum << 2);
    return this;
}

xlink::SystemSLink::SystemSLink(sead::Heap* heap)
{
    mUserResources.mStartEnd.mNext = &mUserResources.mStartEnd;
    mUserResources.mCount = 0;
    mUserResources.mStartEnd.mPrev = &mUserResources.mStartEnd;
    mCallback = NULL;
    mEventNum = 0x100;
    mUserResourcesOffset = 0;
    void* p = operator new[](0x4808, heap, 4);
    if (p) {
        field<s32>(p, 0x0) = 0x48;
        field<s32>(p, 0x4) = 0x100;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_004A72B4, 0x48, 0x100);
        p = (u8*)p + 0x8;
    }
    mEvents = (xlink::EventSLink*)p;
    mNextEvent = 0;
    void* p3 = operator new(16, heap, 4);
    if (p3) ((xlink::ResourceBuffer*)p3)->initializeForSound(this, heap, 16);
    mResourceBuffer = (xlink::ResourceBuffer*)p3;
}
