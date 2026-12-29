#include "Gfx/WorldRendererDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Types.hpp"

WorldRendererDisposer::~WorldRendererDisposer()
{
    if (this == sWorldRendererDisposer) {
        sWorldRendererDisposer = NULL;
        WorldRenderer* sWorldRenderer2 = sWorldRenderer;
        sWorldRenderer2->~WorldRenderer();
        sWorldRenderer = NULL;
    }
}
