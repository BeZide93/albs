#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerBoomerang;
class PlayerStateArg;
class PlayerStateChange;

// Holds the boomerang ready and throws it.
// 0x74 bytes, as far as is known
class PlayerStateBoomerang : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateBoomerang, PlayerState);
    PlayerStateBoomerang(PlayerStateArg* arg); // 0038B648
    ~PlayerStateBoomerang(); // 0038B66C
    virtual void enter(PlayerStateChange* change); // 0038B424 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0038B4C0 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0055B768 v24
    bool showsBoomerang(); // 0055B76C

    u8 unk64[0xc];
    PlayerBoomerang* mBoomerang; // 70
};
