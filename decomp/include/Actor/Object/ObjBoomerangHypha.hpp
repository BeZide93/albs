#pragma once

#include "Actor/Object/ObjBoomerangBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x52c bytes
class ObjBoomerangHypha : public ObjBoomerangBase
{
public:
    ObjBoomerangHypha(ActorParam* param) : ObjBoomerangBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjBoomerangHypha, ObjBoomerangBase);
    ~ObjBoomerangHypha(); // 0033A9E0

};
