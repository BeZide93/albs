#include "Resource/ModelResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::Resource* ModelResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    void* p = operator new(0x120, heap, alignment);
    if (!p) return (sead::Resource*)p;
    return new (p) ModelResource();
}

ModelResourceFactory::~ModelResourceFactory()
{

}
