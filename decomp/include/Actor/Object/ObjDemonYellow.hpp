#pragma once

#include "Actor/Object/ObjDemonBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x510 bytes
class ObjDemonYellow : public ObjDemonBase
{
public:
    ObjDemonYellow();
    SEAD_RTTI_OVERRIDE(ObjDemonYellow, ObjDemonBase);
    ~ObjDemonYellow(); // 00287658

};
