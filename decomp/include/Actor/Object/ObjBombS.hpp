#pragma once

#include "Actor/Object/ObjBombBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x704 bytes
class ObjBombS : public ObjBombBase
{
public:
    ObjBombS(ActorParam* param) : ObjBombBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjBombS, ObjBombBase);
    ~ObjBombS(); // 004E62CC

};
