#pragma once

#include "Actor/Object/MapleBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4c8 bytes
class ObjMaple : public MapleBase
{
public:
    ObjMaple(ActorParam* param) : MapleBase(param) {}
    SEAD_RTTI_OVERRIDE(ObjMaple, MapleBase);
    ~ObjMaple(); // 004E90F0
    sead::Vector3f* updateBroomPosition(); // 001D4948

};
