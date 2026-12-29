#pragma once

#include "Actor/ActorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Keeps two pieces of rising lava at random places, at least three places apart.
// 0x328 bytes
class TagCrossLavaGenerator : public ActorBase
{
public:
    TagCrossLavaGenerator(ActorParam* param) : ActorBase(param) {}
    SEAD_RTTI_OVERRIDE(TagCrossLavaGenerator, ActorBase);
    ~TagCrossLavaGenerator(); // 003A0238
    virtual void calc(); // 0039FF78 v1C

    s32 mLavaIds[2]; // 320
};
