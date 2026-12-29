#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Types.hpp"

void WorldRenderer::setNear(f32 near)
{
    mNear = near;
    mCameras[0]->mNear = near;
}
