#pragma once

#include "System/Heap.hpp"

class MessageFile;

// The message file that the playing message flow takes its texts from.
// 0x14 bytes
class FlowMessageFile : public sead::IDisposer
{
public:
    FlowMessageFile(); // 0050D454
    ~FlowMessageFile(); // 0050D47C

    MessageFile* mFile; // 10
};
