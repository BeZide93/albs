#include "Gfx/PrimitiveRendererDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "System/Heap.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

sead::PrimitiveRendererDisposer::~PrimitiveRendererDisposer()
{
    if (this == sPrimitiveRendererDisposer) {
        sPrimitiveRendererDisposer = NULL;
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        (((sead::IDisposer*)sPrimitiveRenderer2))->~IDisposer();
        sPrimitiveRenderer = NULL;
    }
}
