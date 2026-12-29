#pragma once

#include "Types.hpp"

class ActorModel;

// 0xc bytes, as far as is known
class EnemyPart
{
public:
    EnemyPart(); // 004FD414

    ActorModel* mModel; // 0
    u8 mFlags; // 4
    u8 unk5[0x3];
    f32 mAlpha; // 8
};
