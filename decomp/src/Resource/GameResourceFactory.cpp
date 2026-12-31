#include "Resource/GameResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/DirectResource.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006C7C18[];

GameResourceFactory::~GameResourceFactory()
{

}

sead::Resource* GameResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* resource = operator new(0xB4, heap, alignment);
    if (resource) {
        new (resource) sead::DirectResource();
        field<s32>(resource, 0x28) = (s32)((u8*)resource + 0x30);
        field<s32>(resource, 0x2C) = 128;
        field<u8>(field<s32>(resource, 0x28), 0x7F) = 0;
        field<u8>(field<s32>(resource, 0x28), 0x0) = 0;
        field<s32>(resource, 0x24) = (s32)data_006F5B80;
        field<u8>(resource, 0xB0) = 7;
        field<u8>(resource, 0xB1) = 0xFF;
        field<s32>(resource, 0x0) = (s32)data_006C7C18;
    }
    return (sead::Resource*)resource;
}
