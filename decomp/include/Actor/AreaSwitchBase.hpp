#pragma once

#include "Actor/Actor.hpp"
#include "Actor/AreaSwitchContactDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;

// An area that turns its first flags on and its second ones off when the player comes in.
// 0x424 bytes
class AreaSwitchBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(AreaSwitchBase, Actor);
    AreaSwitchBase(ActorParam* param); // 00261468
    ~AreaSwitchBase(); // 0026153C
    virtual void calc(); // 0026142C v1C
    virtual sead::SafeString* getEventPlayerName(); // 00539F18 v48
    virtual bool onPlayerTouch(); // 0026137C v4C
    void onContact(ContactInfo* contact); // 0026145C

    CollisionShape* mShape; // 40C
    AreaSwitchContactDelegate mOwnContactDelegate; // 410
    s8 mOnFlagNum; // 420
    s8 mOffFlagNum; // 421
    bool mIsReusable; // 422
    bool mIsPlayerInside; // 423
};

inline AreaSwitchBase::~AreaSwitchBase()
{

}
