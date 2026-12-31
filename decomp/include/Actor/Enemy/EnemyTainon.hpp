#pragma once

#include "Actor/Enemy/EnemyTainonBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// Has nothing of its own; everything is in its base class.
// 0x914 bytes
class EnemyTainon : public EnemyTainonBase
{
public:
    EnemyTainon(ActorParam* param) : EnemyTainonBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyTainon, EnemyTainonBase);
    ~EnemyTainon(); // 00164AF0

};
