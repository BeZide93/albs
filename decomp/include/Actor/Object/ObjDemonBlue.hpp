#pragma once

#include "Actor/Object/ObjDemonBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x510 bytes
class ObjDemonBlue : public ObjDemonBase
{
public:
    ObjDemonBlue();
    SEAD_RTTI_OVERRIDE(ObjDemonBlue, ObjDemonBase);
    ~ObjDemonBlue(); // 001CDDC4

};
