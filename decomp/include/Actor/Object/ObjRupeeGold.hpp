#pragma once

#include "Actor/Object/RupeeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The gold rupee, worth 300; it is shown off when it is taken.
// 0x558 bytes
class ObjRupeeGold : public RupeeBase
{
public:
    SEAD_RTTI_OVERRIDE(ObjRupeeGold, RupeeBase);
    ObjRupeeGold(ActorParam* param); // 001D865C
    ~ObjRupeeGold(); // 001D87D8

};
