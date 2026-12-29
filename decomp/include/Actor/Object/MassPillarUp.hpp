#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class MassPillarUp;
class MassPillarUpUnit;

// 0x1c bytes, as far as is known
class MassPillarUpUnit
{
public:
    MassPillarUpUnit(); // 001BCC50

    bool mIsUp; // 0
    u8 unk1[0x3];
    sead::Vector3f mPosition; // 4
    sead::Vector3f mScale; // 10
};

// Pillars that come up from the ground when the player gets near: then a MojPillarUp is made in the place.
// 0x624 bytes
class MassPillarUp : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassPillarUp, MassBase);
    MassPillarUp(ActorParam* param); // 001BCE54
    ~MassPillarUp(); // 001BCF50
    virtual void calc(); // 001BCC5C v1C

    sead::Buffer<MassPillarUpUnit> mUnits; // 61C
};
