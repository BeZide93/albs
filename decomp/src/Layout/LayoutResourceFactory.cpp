#include "Layout/LayoutResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Library/LayoutResourceAccessor.hpp"
#include "Raw.hpp"
#include "Resource/DirectResource.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006D3B80[];
extern u8 data_006D7858[];

sead::Resource* LayoutResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* memory = operator new(0x9744, heap, alignment);
    void* resource = memory;
    if (resource) {
        __aeabi_memclr(memory, 0x9744);
        new (resource) sead::DirectResource();
        field<s32>(resource, 0x28) = (s32)((u8*)resource + 0x30);
        field<s32>(resource, 0x2C) = 128;
        field<u8>(field<s32>(resource, 0x28), 0x7F) = 0;
        field<u8>(field<s32>(resource, 0x28), 0x0) = 0;
        field<s32>(resource, 0x24) = (s32)data_006F5B80;
        field<u8>(resource, 0xB0) = 7;
        field<u8>(resource, 0xB1) = 0xFF;
        field<s32>(resource, 0x0) = (s32)data_006D3B80;
        new ((u8*)resource + 0xB4) nw::lyt::ArcResourceAccessor();
        field<s32>(resource, 0xB4) = (s32)data_006D7858;
        field<s32>(resource, 0x130) = 0;
        field<s32>(resource, 0x134) = 0;
        field<s32>(resource, 0x138) = 0;
        field<s32>(resource, 0x13C) = 0;
        field<s32>(resource, 0x140) = 0;
        if ((s32)((u8*)resource + 0x144) != 0) {
            field<s32>(resource, 0x134) = (s32)((u8*)resource + 0x144);
            s32 v6 = 0x180 - (0x19 >> 4);
            s32 v7 = 0;
            field<s32>(resource, 0x140) = 0x180;
            do {
                v6--;
                field<s32>(resource, v7 * 4 + 0x144) = (s32)((u8*)resource + v7 * 4 + 0x1A8);
                v7 += 0x19;
            } while (v6 != 0);
            field<s32>(resource, 0x96E0) = 0;
            field<s32>(resource, 0x138) = (s32)((u8*)resource + 0x144);
        }
        memory = resource;
    }
    return (sead::Resource*)memory;
}

LayoutResourceFactory::~LayoutResourceFactory()
{

}
