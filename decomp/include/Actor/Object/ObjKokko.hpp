#pragma once

#include "Actor/Object/Kokko.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x640 bytes
class ObjKokko : public Kokko
{
public:
    ObjKokko(ActorParam* param) : Kokko(param) {}
    SEAD_RTTI_OVERRIDE(ObjKokko, Kokko);
    ~ObjKokko(); // 004E90EC

};
