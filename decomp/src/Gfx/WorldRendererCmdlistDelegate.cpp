#include "Gfx/WorldRendererCmdlistDelegate.hpp"

#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void WorldRendererCmdlistDelegate::invoke(s32 request)
{
    WorldRenderer* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, request);
    }
}
