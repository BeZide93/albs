#include "Net/FileSelectShadowLinkListCreate.hpp"

#include "Heap/Heap.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/FileSelectShadowLinkListDisposer.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006DAF94[];
extern u8 data_006EF6DC[];

ShadowLinkList* FileSelectShadowLinkList::createInstance(sead::Heap* heap)
{
    if (!sFileSelectShadowLinks) {
        void* p = operator new[](0x518, heap, 4);
        void* p2 = p;
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x504);
        if (iDisposer) new (iDisposer) FileSelectShadowLinkListDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sFileSelectShadowLinksDisposer = iDisposer;
        if (p2) {
            p2 = new (p2) ShadowLinkList();
            field<s32>(p2, 0x0) = (s32)data_006DAF94;
            field<s32>(p2, 0x514) = (s32)new CrossMgr((ShadowLinkList*)p2, NULL, true);
        }
        sFileSelectShadowLinks = (ShadowLinkList*)p2;
    }
    return sFileSelectShadowLinks;
}
