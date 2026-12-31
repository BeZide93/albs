#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropBombTree : public AreaDropBase
{
public:
    AreaDropBombTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropBombTree, AreaDropBase);
    ~AreaDropBombTree(); // 002E0508
    virtual sead::SafeString* getEventPlayerName(); // 00547F08 v48
    virtual void drop(); // 002E050C v4C

};
