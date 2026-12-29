#pragma once

#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class ObjMedusaBall : public ObjEnemyFireBall
{
public:
    ObjMedusaBall(ActorParam* param) : ObjEnemyFireBall(param) {}
    SEAD_RTTI_OVERRIDE(ObjMedusaBall, ObjEnemyFireBall);
    ~ObjMedusaBall(); // 0024DEAC

};
