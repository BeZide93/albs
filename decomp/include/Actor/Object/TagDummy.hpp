#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x40c bytes
class TagDummy : public Actor
{
public:
    TagDummy(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(TagDummy, Actor);
    ~TagDummy(); // 004EC9F4

};
