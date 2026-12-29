#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Types.hpp"

void WorldRenderer::setFar(f32 far)
{
    mFar = far;
    mCameras[0]->mFar = far;
}
