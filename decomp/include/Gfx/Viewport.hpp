#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class FrameBuffer; }
namespace sead { class Viewport; }

// 0x18 bytes, as far as is known
class sead::Viewport
{
public:
    virtual void vf00();
    Viewport(const sead::Viewport& other) : mMin(other.mMin), mMax(other.mMax), mDevicePosture(other.mDevicePosture) {}
    Viewport(sead::FrameBuffer* frameBuffer); // 004A064C
    Viewport(); // 004A06A0
    void setByFrameBuffer(sead::FrameBuffer* frameBuffer); // 004A05A0
    void getOnFrameBufferPos(sead::Vector2f* dst, sead::FrameBuffer* frameBuffer); // 00580AE8
    void getOnFrameBufferSize(sead::Vector2f* dst, sead::FrameBuffer* frameBuffer); // 00580C50
    void apply(); // 00580CE4
    void applyScissor(sead::FrameBuffer* frameBuffer); // 00580A38
    void applyScissor(); // 00580A88

    sead::Vector2f mMin; // 4
    sead::Vector2f mMax; // C
    u8 mDevicePosture; // 14
    u8 unk15[0x3];
};
