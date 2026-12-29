#pragma once

#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class ObjWizIceBall : public ObjEnemyFireBall
{
public:
    ObjWizIceBall(ActorParam* param) : ObjEnemyFireBall(param) {}
    SEAD_RTTI_OVERRIDE(ObjWizIceBall, ObjEnemyFireBall);
    ~ObjWizIceBall(); // 00254E14

};
