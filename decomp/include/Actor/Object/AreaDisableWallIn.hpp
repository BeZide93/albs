#pragma once

#include "Actor/Actor.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x424 bytes
class AreaDisableWallIn : public Actor
{
public:
    AreaDisableWallIn(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(AreaDisableWallIn, Actor);
    ~AreaDisableWallIn(); // 00327B28
    virtual void calc(); // 00327A78 v1C
    virtual void onPlayerInside(); // 00327A4C v4C
    void calcBox(); // 00327978

    sead::BoundBox3f mBox; // 40C
};

inline AreaDisableWallIn::~AreaDisableWallIn()
{

}
