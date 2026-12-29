#include "Effect/EffectSystemDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

EffectSystemDisposer::~EffectSystemDisposer()
{
    if (this == sEffectSystemDisposer) {
        sEffectSystemDisposer = NULL;
        sEffectSystem = NULL;
    }
}
