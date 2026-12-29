#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Shadow;

// Maple's broom, lying about.
// 0x41c bytes
class ObjMapleBroom : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjMapleBroom, Actor);
    ObjMapleBroom(ActorParam* param); // 0024BBD8
    ~ObjMapleBroom(); // 0024BCCC
    virtual void calc(); // 0024BBD4 v1C

    ActorModel* mModel; // 40C
    Shadow* mShadow; // 410
    s32 mAngleX; // 414
    s32 mAngleZ; // 418
};
