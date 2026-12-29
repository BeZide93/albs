#pragma once

#include "Actor/Object/Kokko.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x640 bytes
class ObjHonekko : public Kokko
{
public:
    ObjHonekko(ActorParam* param) : Kokko(param) {}
    SEAD_RTTI_OVERRIDE(ObjHonekko, Kokko);
    ~ObjHonekko(); // 001D3CC0

};
