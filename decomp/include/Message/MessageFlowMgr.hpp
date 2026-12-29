#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class FlowPlayer;
namespace sead { class Heap; }

// Has the heap that flowcharts are made in, and the flowchart that is playing.
// 0x1c bytes
class MessageFlowMgr : public sead::IDisposer
{
public:
    MessageFlowMgr(); // 002CB12C
    ~MessageFlowMgr(); // 002CB15C
    void initialize(sead::Heap* heap); // 002CB0C0
    void update(); // 002CB118

    sead::Heap* mHeap; // 10
    FlowPlayer* mPlayer; // 14
    u8 unk18; // 18
    u8 unk19[0x3];
};
