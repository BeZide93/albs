#pragma once

#include "Actor/TalkActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x788 bytes
class NpcAttention : public TalkActor
{
public:
    NpcAttention(ActorParam* param, u8 action) : TalkActor(param, action) {}
    SEAD_RTTI_OVERRIDE(NpcAttention, TalkActor);
    ~NpcAttention(); // 001CA008
    virtual void calc(); // 001CA004 v1C
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0052BC58 v60

};
