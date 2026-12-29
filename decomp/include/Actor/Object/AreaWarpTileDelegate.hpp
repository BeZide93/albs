#pragma once

#include "Types.hpp"

class AreaWarpTile;
class ContactInfo;

// 0x10 bytes, as far as is known
class AreaWarpTileDelegate
{
public:
    AreaWarpTileDelegate() {}
    AreaWarpTileDelegate(AreaWarpTile* owner, bool (AreaWarpTile::*function)(ContactInfo*)) : mOwner(owner) { (bool (AreaWarpTile::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683310 v00

    AreaWarpTile* mOwner; // 4
    s32 mFunction[2]; // 8
};
