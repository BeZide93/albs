#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;

// 0x20 bytes, as far as is known
class EnemyIronSoldierChainLink
{
public:
    EnemyIronSoldierChainLink(); // 003819D0

    sead::Vector3f mPosition; // 0
    ActorModel* mModel; // C
    u8 unk10[0x4];
    sead::Vector3f mScale; // 14
};
