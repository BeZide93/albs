#include "Layout/LayoutTextureMapNode.hpp"

#include "Field/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void LayoutTextureMapNode::erase()
{
    sead::StrTreeMap* map = mMap;
    field<s32>(this, 0x0) = (s32)map->mFreeNodes;
    map->mFreeNodes = (sead::StrTreeMapNode*)this;
    map->mSize--;
}
