#pragma once

#include "Actor/Object/ObjRentalItem.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;
class Animator;

// The bee or the fairy that a shop shows.
// 0x4d4 bytes
class ObjDisplay : public ObjRentalItem
{
public:
    SEAD_RTTI_OVERRIDE(ObjDisplay, ObjRentalItem);
    ObjDisplay(ActorParam* param); // 00246E74
    ~ObjDisplay(); // 00246FA8
    virtual void calc(); // 00246E3C v1C

    Animator* mAnimator; // 4D0
};

extern sead::SafeString sObjRentalItemAnimNames[2];
