#pragma once

#include "Actor/Object/ObjBoomerangBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x52c bytes
class ObjBoomerangRental : public ObjBoomerangBase
{
public:
    ObjBoomerangRental(ActorParam* param) : ObjBoomerangBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjBoomerangRental, ObjBoomerangBase);
    ~ObjBoomerangRental(); // 0035DFD0

};
