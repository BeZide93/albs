#pragma once

#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace xlink { class TriggerStateELink; }

// What a trigger of an object's actions has started.
// 0x10 bytes, as far as is known
class xlink::TriggerStateELink
{
public:
    TriggerStateELink(); // 004A1D4C

    sead::Matrix34f* mBoneMatrix; // 0
    xlink::HandleELink mHandle; // 4
    bool mIsStarted; // C
    u8 unkD[0x3];
};
