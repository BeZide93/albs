#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// What takes the player elsewhere when they step on it.
// 0x40c bytes, as far as is known
class WarpHoleBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(WarpHoleBase, Actor);
    WarpHoleBase(ActorParam* param) : Actor(param) {} // 002E117C
    ~WarpHoleBase(); // 002E119C
    virtual void onPlayerLand() = 0; // v4C
    virtual void onPlayerGo() = 0; // v50

};

inline WarpHoleBase::~WarpHoleBase()
{

}
