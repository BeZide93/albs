#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropAppleTree : public AreaDropBase
{
public:
    AreaDropAppleTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropAppleTree, AreaDropBase);
    ~AreaDropAppleTree(); // 00327B2C
    virtual sead::SafeString* getEventPlayerName(); // 0054EE38 v48
    virtual void drop(); // 002E081C v4C

};
