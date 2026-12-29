#pragma once

#include "Actor/Object/ObjBoomerangBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x52c bytes
class ObjBoomerang : public ObjBoomerangBase
{
public:
    ObjBoomerang(ActorParam* param) : ObjBoomerangBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjBoomerang, ObjBoomerangBase);
    ~ObjBoomerang(); // 001CCEB8

};
