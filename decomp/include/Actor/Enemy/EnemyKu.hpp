#pragma once

#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The one in Lorule.
// 0xaa0 bytes
class EnemyKu : public EnemyZoraBase
{
public:
    EnemyKu(ActorParam* param) : EnemyZoraBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyKu, EnemyZoraBase);
    ~EnemyKu(); // 004B9270

};
