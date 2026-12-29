#pragma once

#include "Actor/Object/ObjDemonBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x510 bytes
class ObjDemonPurple : public ObjDemonBase
{
public:
    ObjDemonPurple();
    SEAD_RTTI_OVERRIDE(ObjDemonPurple, ObjDemonBase);
    ~ObjDemonPurple(); // 00287654

};
