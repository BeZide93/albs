#include "Resource/CtpkResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/DirectResource.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006D3C04[];

sead::Resource* CtpkResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* resource = operator new(0xC4, heap, alignment);
    void* memory = resource;
    if (memory) {
        __aeabi_memclr(resource, 0xC4);
        resource = memory;
        new (resource) sead::DirectResource();
        field<s32>(resource, 0x28) = (s32)((u8*)resource + 0x30);
        field<s32>(resource, 0x2C) = 128;
        field<u8>(field<s32>(resource, 0x28), 0x7F) = 0;
        field<u8>(field<s32>(resource, 0x28), 0x0) = 0;
        field<s32>(resource, 0x24) = (s32)data_006F5B80;
        field<u8>(resource, 0xB0) = 7;
        field<u8>(resource, 0xB1) = 0xFF;
        field<s32>(resource, 0x0) = (s32)data_006D3C04;
        field<s32>(resource, 0xB4) = 0;
        field<s32>(resource, 0xB8) = 0;
        field<s32>(resource, 0xBC) = 0;
        field<s32>(resource, 0xC0) = 0;
    }
    return (sead::Resource*)resource;
}

CtpkResourceFactory::~CtpkResourceFactory()
{

}
