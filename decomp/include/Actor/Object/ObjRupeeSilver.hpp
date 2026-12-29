#pragma once

#include "Actor/Object/RupeeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x558 bytes
class ObjRupeeSilver : public RupeeBase
{
public:
    SEAD_RTTI_OVERRIDE(ObjRupeeSilver, RupeeBase);
    ObjRupeeSilver(ActorParam* param); // 0028BAD0
    ~ObjRupeeSilver(); // 0028BC4C

};
