#include "Library/EffectEmitterSetFind.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Effect/EffectSystem.hpp"
#include "Effect/Emitter.hpp"
#include "Library/Effect/ResEmitterSetData.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

s32 nw::eft::System::findEmitterSet(const char* name, s32 resource)
{
    nw::eft::Resource* resources = mResources[resource];
    if (!resources) return -1;
    return resources->findEmitterSet(name);
}

s32 nw::eft::Resource::findEmitterSet(const char* name)
{
    s32 i = 0;
    if (mHeader->mEmitterSetNum > 0) {
        while (func_0010FBAC(name, &mNameTable[mEmitterSets[i].mHeader->mNameOffset]) != 0) {
            i++;
            if (mHeader->mEmitterSetNum <= i) return -1;
        }
        return i;
    }
    return -1;
}
