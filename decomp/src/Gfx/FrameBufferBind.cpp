#include "Gfx/FrameBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"

void sead::FrameBuffer::bind()
{
    vcall<void>(this, 0x1C);
    sCurrentFrameBuffer = this;
}
