#pragma once

#include "System/Heap.hpp"
#include "System/SafeString.hpp"

// 0x18 bytes
class CrossIcons : public sead::IDisposer
{
public:
    CrossIcons(); // 0019CEF0
    ~CrossIcons(); // 0019D018

    void* mBoxIcon; // 10
    void* mMessageIcon; // 14
};

extern sead::SafeString sCrossIconFolder;
extern sead::SafeString sCrossBoxIconFileName;
extern sead::SafeString sCrossMessageIconFileName;
