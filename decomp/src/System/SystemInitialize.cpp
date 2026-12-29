#include "System/SystemInitialize.hpp"

#include "Heap/Arena.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Library/Applet.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/HeapFunctions.hpp"
#include "System/SafeString.hpp"
#include "System/SystemStart.hpp"
#include "System/TaskRoot.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

void sead::initializeSystem(const sead::SystemInitializeArg& arg)
{
    sead::Arena* arena = arg.mArena;
    if (!arena) {
        sead::HeapMgr::initialize(arg.mHeapSize);
    } else {
        sead::HeapMgr::initialize(arena);
    }
    s32* r0 = &sRootHeapNum;
    s32 v5 = *r0;
    if (v5 != 0) r0 = (s32*)r0[2];
    s32 v6 = v5 != 0 ? *r0 : 0;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("sead::ThreadMgr"), (sead::Heap*)v6, 1, false);
    createThreadMgr(expHeap);
    sThreadMgr->init(expHeap);
    expHeap->adjust();
    sead::createGlobalRandom((sead::Heap*)v6);
}
