#include "Effect/EffectMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

EffectMgrDisposer::~EffectMgrDisposer()
{
    if (this == sEffectMgrDisposer) {
        sEffectMgrDisposer = NULL;
        sEffectMgr = NULL;
    }
}
