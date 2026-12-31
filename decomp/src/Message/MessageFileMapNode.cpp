#include "Message/MessageFileMapNode.hpp"

#include "Field/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void MessageFileMapNode::erase()
{
    sead::StrTreeMap* map = mMap;
    field<s32>(this, 0x0) = (s32)map->mFreeNodes;
    map->mFreeNodes = (sead::StrTreeMapNode*)this;
    map->mSize--;
}
