#pragma once

#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ShadowLinkResultEvent;

// Keeps the shadow Link in view after the battle, or goes back to the player after a second.
// 0x38 bytes
class ShadowLinkResultCamera : public sead::IDisposer
{
public:
    ShadowLinkResultCamera(ShadowLinkResultEvent* event); // 003288A0
    ~ShadowLinkResultCamera(); // 00328910
    void startReturn(); // 00328724
    void update(); // 00328738
    void changeState(u8 state); // 00328624
    void start(); // 00328634
    bool isDone(); // 0054F4E0

    ShadowLinkResultEvent* mEvent; // 10
    u8 mState; // 14
    u8 unk15[0x3];
    s32 mFrame; // 18
    sead::Vector3f mShadowLinkPosition; // 1C
    s32 mReturnTimer; // 28
    bool mHasReturned; // 2C
    u8 unk2D[0x3];
    CameraRequest mRequest; // 30
};
