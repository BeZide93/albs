#pragma once

#include "Event/CameraEvent.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ExpHeap; }

// While the player holds up a new item.
// 0x10c bytes
class GetDemoEvent : public CameraEvent
{
public:
    SEAD_RTTI_OVERRIDE(GetDemoEvent, CameraEvent);
    GetDemoEvent(); // 001B687C
    ~GetDemoEvent(); // 001B6904
    virtual void start(); // 001B6840 v10
    virtual void end(); // 001B681C v20

    sead::ExpHeap* mModelHeap; // 108
};
