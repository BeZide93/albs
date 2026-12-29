#include "Event/FlowPlayer.hpp"
#include "Heap/Heap.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

MessageFlowMgr::MessageFlowMgr()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mHeap = NULL;
    mPlayer = NULL;
    unk18 = 0;
}

MessageFlowMgr::~MessageFlowMgr()
{
    FlowPlayer* player = mPlayer;
    unk18 = 1;
    if (player) player->mHasFlowchart = false;
    sead::Heap* heap = mHeap;
    heap->destroy();
}
