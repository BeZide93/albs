#pragma once

#include "Types.hpp"

class WorldRenderer;

// Is called by the framework when the graphics chip is done with a list of commands.
// 0x10 bytes, as far as is known
class WorldRendererCmdlistDelegate
{
public:
    WorldRendererCmdlistDelegate(WorldRenderer* owner, void (WorldRenderer::*function)(s32)) : mOwner(owner) { (void (WorldRenderer::*&)(s32))mFunction = function; }
    WorldRendererCmdlistDelegate() {}
    virtual void invoke(s32 request); // 0068B328 v00

    WorldRenderer* mOwner; // 4
    s32 mFunction[2]; // 8
};
