#include "Camera/CameraWorldToCamera.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"

// The camera is a second argument that is only passed on.
void sead::PrimitiveRenderer::setCamera(const sead::Camera& camera)
{
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->setCameraImpl((sead::Camera*)&camera);
}
