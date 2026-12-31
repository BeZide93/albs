#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropRandom2Tree : public AreaDropBase
{
public:
    AreaDropRandom2Tree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropRandom2Tree, AreaDropBase);
    ~AreaDropRandom2Tree(); // 0036D860
    virtual sead::SafeString* getEventPlayerName(); // 00557D14 v48
    virtual void drop(); // 0036D790 v4C

};
