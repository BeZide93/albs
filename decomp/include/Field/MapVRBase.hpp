#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;

// The parent of the backgrounds that are drawn behind everything (the sky, the Tower of Hera's surroundings).
// 0x410 bytes, as far as is known
class MapVRBase : public Actor
{
public:
    MapVRBase(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(MapVRBase, Actor);
    ~MapVRBase(); // 005059A0
    ActorModel* createModel(ActorParam* param, s32 modelIndex, s32 flags); // 0050574C

    f32 mHeight; // 40C
};

inline MapVRBase::~MapVRBase()
{

}
