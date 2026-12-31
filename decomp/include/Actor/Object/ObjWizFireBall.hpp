#pragma once

#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class ObjWizFireBall : public ObjEnemyFireBall
{
public:
    ObjWizFireBall(ActorParam* param) : ObjEnemyFireBall(param) {}
    SEAD_RTTI_OVERRIDE(ObjWizFireBall, ObjEnemyFireBall);
    ~ObjWizFireBall(); // 0028BC50

};
