#include "Heap/Heap.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Resource/ResourceMgrDisposer.hpp"
#include "System/Heap.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006F5080[];

void sead::ResourceMgr::createInstance(sead::Heap* heap)
{
    if (!sResourceMgr) {
        void* p = operator new[](0x38, heap, 4);
        void* p2 = p;
        if (!p2) {
            sResourceMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) sead::ResourceMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sResourceMgrDisposer = (sead::IDisposer*)p;
            new (p2) sead::ResourceMgr();
            p = p2;
        }
        sResourceMgr = (sead::ResourceMgr*)p;
    }
}
