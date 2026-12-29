#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerObject;

// The arrow on Link's bow.
// 0x60 bytes, as far as is known
class PlayerArrow : public PlayerPart
{
public:
    PlayerArrow();
    SEAD_RTTI_OVERRIDE(PlayerArrow, PlayerPart);
    virtual void loadModel(); // 0038B0D0 v08
    virtual void calc(PlayerObject* player); // 0038B15C v10

    PlayerPart* mBow; // 1C
    s32 mArrowJoint; // 20
    sead::Vector3f mPosition; // 24
    u8 unk30[0x30];
};
