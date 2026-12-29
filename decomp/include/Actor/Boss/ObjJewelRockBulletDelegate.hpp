#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjJewelRockBullet;

// 0x10 bytes, as far as is known
class ObjJewelRockBulletDelegate
{
public:
    ObjJewelRockBulletDelegate() {}
    ObjJewelRockBulletDelegate(ObjJewelRockBullet* owner, bool (ObjJewelRockBullet::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjJewelRockBullet::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685D78 v00

    ObjJewelRockBullet* mOwner; // 4
    s32 mFunction[2]; // 8
};
