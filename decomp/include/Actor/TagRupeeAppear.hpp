#pragma once

#include "Actor/ActorBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// When its flag goes on, a rupee flies to where it stands; a smaller one if the second flag was on already.
// 0x330 bytes
class TagRupeeAppear : public ActorBase
{
public:
    TagRupeeAppear(ActorParam* param) : ActorBase(param) {}
    SEAD_RTTI_OVERRIDE(TagRupeeAppear, ActorBase);
    ~TagRupeeAppear(); // 002999E8
    virtual void calc(); // 00299940 v1C

    sead::Vector3f mRupeePosition; // 320
    bool mHasAppeared; // 32C
    u8 unk32D[0x3];
};
