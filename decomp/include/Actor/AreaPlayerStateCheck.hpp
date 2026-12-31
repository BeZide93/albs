#pragma once

#include "Actor/Actor.hpp"
#include "Actor/AreaPlayerStateCheckDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;

// Turns on its flag when the player dashes through it.
// 0x424 bytes
class AreaPlayerStateCheck : public Actor
{
public:
    AreaPlayerStateCheck(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(AreaPlayerStateCheck, Actor);
    ~AreaPlayerStateCheck(); // 0037DC18
    virtual void calc(); // 0037DBA0 v1C
    virtual sead::SafeString* getEventPlayerName(); // 00559FFC v48
    bool onTouch(ContactInfo* contact); // 0037DBD8

    CollisionShape* mShape; // 40C
    AreaPlayerStateCheckDelegate mTouchDelegate; // 410
    s32 mIsDone; // 420
};
