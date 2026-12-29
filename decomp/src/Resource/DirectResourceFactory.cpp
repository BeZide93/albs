#include "Resource/DirectResourceFactory.hpp"

#include "Heap/Heap.hpp"
#include "Resource/DirectResource.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::Resource* sead::DirectResourceFactory::newResource(sead::Heap* heap, s32 alignment)
{
    return (sead::Resource*)new (heap, alignment) sead::DirectResource();
}

sead::DirectResourceFactory::~DirectResourceFactory()
{

}
