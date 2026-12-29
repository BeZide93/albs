#include "Resource/ArchiveResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Resource/ArchiveResource.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::Resource* ArchiveResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    s32 resource;
    void* memory = operator new(0x138, heap, alignment);
    if (memory) {
        new (memory) ArchiveResource();
        if (memory) {
            resource = (s32)((u8*)memory + 0x10);
            return (sead::Resource*)resource;
        }
    }
    resource = 0;
    return (sead::Resource*)resource;
}
