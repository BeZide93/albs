#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjEnemyFireBall;

// 0x10 bytes, as far as is known
class ObjEnemyFireBallDelegate
{
public:
    ObjEnemyFireBallDelegate() {}
    ObjEnemyFireBallDelegate(ObjEnemyFireBall* owner, bool (ObjEnemyFireBall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjEnemyFireBall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006856A4 v00

    ObjEnemyFireBall* mOwner; // 4
    s32 mFunction[2]; // 8
};
