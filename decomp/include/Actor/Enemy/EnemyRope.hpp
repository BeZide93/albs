#pragma once

#include "Actor/Enemy/EnemyRopeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa30 bytes
class EnemyRope : public EnemyRopeBase
{
public:
    EnemyRope(ActorParam* param) : EnemyRopeBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyRope, EnemyRopeBase);
    ~EnemyRope(); // 00500C30

};
