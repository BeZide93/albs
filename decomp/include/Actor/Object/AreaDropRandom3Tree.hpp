#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropRandom3Tree : public AreaDropBase
{
public:
    AreaDropRandom3Tree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropRandom3Tree, AreaDropBase);
    ~AreaDropRandom3Tree(); // 0036D990
    virtual sead::SafeString* getEventPlayerName(); // 00557E74 v48
    virtual void drop(); // 0036D864 v4C

};
