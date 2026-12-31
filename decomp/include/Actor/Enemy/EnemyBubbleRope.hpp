#pragma once

#include "Actor/Enemy/EnemyRopeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa30 bytes
class EnemyBubbleRope : public EnemyRopeBase
{
public:
    EnemyBubbleRope(ActorParam* param) : EnemyRopeBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyBubbleRope, EnemyRopeBase);
    ~EnemyBubbleRope(); // 0029FBC4

};
