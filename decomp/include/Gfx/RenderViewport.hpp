#pragma once

#include "Gfx/Viewport.hpp"
#include "Library/Gfx/Scissor.hpp"
#include "Library/Gfx/Viewport.hpp"
#include "Types.hpp"

namespace sead { class FrameBuffer; }

// A viewport with the GPU's commands for it, made once.
// 0x4c bytes
class RenderViewport : public sead::Viewport
{
public:
    virtual void vf00();
    RenderViewport(sead::FrameBuffer* frameBuffer, bool isInMainMemory); // 0016E5A0

    u32* mCommands; // 18
    s32 mCommandNum; // 1C
    nn::gr::Viewport mViewport; // 20
    nn::gr::Scissor mScissor; // 30
};
