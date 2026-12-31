#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Layout/LayoutAllocator.hpp"

sead::PrimitiveRenderer::~PrimitiveRenderer()
{
    deleteObject(mRenderer);
}
