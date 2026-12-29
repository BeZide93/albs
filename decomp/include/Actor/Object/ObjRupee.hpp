#pragma once

#include "Actor/Object/RupeeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;
class Animator;

// 0x55c bytes
class ObjRupee : public RupeeBase
{
public:
    SEAD_RTTI_OVERRIDE(ObjRupee, RupeeBase);
    ObjRupee(ActorParam* param); // 004E9234
    ~ObjRupee(); // 004E9530

    Animator* mColorAnimator; // 558
};
