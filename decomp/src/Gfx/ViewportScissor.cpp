#include "Gfx/FrameBuffer.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void sead::Viewport::applyScissor()
{
    sead::Vector2f position;
    sead::Vector2f size;
    f32 x;
    sead::FrameBuffer* sCurrentFrameBuffer2 = sCurrentFrameBuffer;
    if (sCurrentFrameBuffer2) {
        getOnFrameBufferPos(&position, sCurrentFrameBuffer2);
        getOnFrameBufferSize(&size, sCurrentFrameBuffer2);
        sead::Graphics* sGraphics2 = sGraphics;
        sGraphics2->setScissorImpl(position.x, position.y, size.x, size.y);
    }
}
