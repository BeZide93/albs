#include "System/SystemStart.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/Applet.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "System/SystemInitialize.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void sead::initializeSystem(sead::SystemInitializeArg* arg)
{
    sead::initializeSystemManagers(*arg);
}

void sead::initializeSystemManagers(const sead::SystemInitializeArg& arg)
{
    sead::Heap* heap;
    sead::Heap* heap4;
    sead::initializeSystem(arg);
    s32* r0_2 = &sRootHeapNum;
    s32 v3 = *r0_2;
    if (v3 != 0) r0_2 = (s32*)r0_2[2];
    s32 v4 = v3 != 0 ? *r0_2 : 0;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(vcall<s32>(v4, 0x3C, 4), sead::SafeString("sead::SystemManagers"), (sead::Heap*)v4, 1, false);
    sead::ExpHeap* expHeap2 = sead::ExpHeap::tryCreate(expHeap->getMaxAllocatableSize(4), sead::SafeString("sead::ResourceMgr"), expHeap, 1, false);
    if (!expHeap2) {
        heap = (sead::Heap*)1;
    } else {
        heap = sHeapMgr->setCurrentHeap(expHeap2);
    }
    sead::ResourceMgr::createInstance(expHeap2);
    expHeap2->adjust();
    sead::Heap* heap2 = heap;
    if ((u32)(s32)heap != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    sead::ExpHeap* expHeap3 = sead::ExpHeap::tryCreate(expHeap->getMaxAllocatableSize(4), sead::SafeString("sead::FileDeviceMgr"), expHeap, 1, false);
    if (!expHeap3) {
        heap4 = (sead::Heap*)1;
    } else {
        heap4 = sHeapMgr->setCurrentHeap(expHeap3);
    }
    sead::FileDeviceMgr::createInstance(expHeap3);
    expHeap3->adjust();
    sead::Heap* heap5 = heap4;
    if ((u32)(s32)heap4 != (u32)1) sHeapMgr->setCurrentHeap(heap5);
    expHeap->adjust();
}
