#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropRupeeTree : public AreaDropBase
{
public:
    AreaDropRupeeTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropRupeeTree, AreaDropBase);
    ~AreaDropRupeeTree(); // 00327BBC
    virtual sead::SafeString* getEventPlayerName(); // 0054F0F8 v48
    virtual void drop(); // 00327B84 v4C

};
