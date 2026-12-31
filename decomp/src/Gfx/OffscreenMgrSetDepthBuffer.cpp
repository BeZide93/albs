#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"

#include "Gfx/RenderStateCommands.hpp"
#include "Types.hpp"

void OffscreenMgr::setDepthBuffer(sead::RenderBuffer* renderBuffer, s32 width, s32 height)
{
    renderBuffer->mDepthFormat = 0;
    renderBuffer->mDepthAddress = (s32)mDepthBuffer;
    renderBuffer->mDepthWidth = width;
    renderBuffer->mDepthHeight = height;
}
