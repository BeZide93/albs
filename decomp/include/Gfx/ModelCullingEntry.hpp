#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;

// One model that is looked at as a whole.
// 0x38 bytes, as far as is known
class ModelCullingEntry
{
public:
    ModelCullingEntry(); // 003A40D0

    sead::Matrix34f mMatrix; // 0
    ActorModel* mModel; // 30
    bool mIsUsed; // 34
    bool mIsHidden; // 35
    bool mIsReleased; // 36
    u8 unk37[0x1];
};
