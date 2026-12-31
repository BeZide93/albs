#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class AreaBellReject;

// While one of these is there, the bell can't call the witch.
// 0x40c bytes
class AreaBellReject : public Actor
{
public:
    AreaBellReject(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(AreaBellReject, Actor);
    ~AreaBellReject(); // 002611B8
    virtual bool preCalc(); // 00261158 v18

};

bool isPlayerInBellReject(s32 a1, s32 a2, s32 a3, s32 a4); // 00261160
