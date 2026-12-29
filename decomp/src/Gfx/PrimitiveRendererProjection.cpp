#include "Gfx/PrimitiveRendererProjection.hpp"

#include "Gfx/DirectProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/Projection.hpp"

// The projection is a second argument that is only passed on.
void sead::PrimitiveRenderer::setProjection(const sead::Projection& projection)
{
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->setProjectionImpl((sead::DirectProjection*)&projection);
}
