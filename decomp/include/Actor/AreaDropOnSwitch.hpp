#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropOnSwitch : public AreaDropBase
{
public:
    AreaDropOnSwitch(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropOnSwitch, AreaDropBase);
    ~AreaDropOnSwitch(); // 002E1174
    virtual sead::SafeString* getEventPlayerName(); // 00548258 v48
    virtual void drop(); // 002E1170 v4C

};
