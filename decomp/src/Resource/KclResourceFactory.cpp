#include "Resource/KclResourceFactory.hpp"

#include "Collision/KclResource.hpp"
#include "Heap/Heap.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::Resource* KclResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    return (sead::Resource*)new (heap, alignment) KclResource();
}

KclResourceFactory::~KclResourceFactory()
{

}
