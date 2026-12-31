#pragma once

#include "Actor/Object/ObjBombBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x704 bytes
class ObjBombIce : public ObjBombBase
{
public:
    ObjBombIce(ActorParam* param) : ObjBombBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjBombIce, ObjBombBase);
    ~ObjBombIce(); // 0013C568

};
