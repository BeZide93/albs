#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Area/AreaGroundColor_40C.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;

// Gives the actors inside it another material for the color of the ground.
// 0x428 bytes
class AreaGroundColor : public Actor, public AreaGroundColor_40C
{
public:
    AreaGroundColor(ActorParam* param); // 0029F124
    ~AreaGroundColor(); // 0029F1EC
    virtual void calc(); // 0029F0D8 v1C
    virtual void postCalc(s32 result); // 0029F0D4 v20
    virtual sead::SafeString* getEventPlayerName(); // 005420C0 v48
    virtual void onContact(ContactInfo* contact); // v4C

    ContactListenerDelegate mListenerDelegate; // 410
    CollisionShape* mShape; // 420
    s32 mTargetKind; // 424
};
