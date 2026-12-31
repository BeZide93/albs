#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropFairyTree : public AreaDropBase
{
public:
    AreaDropFairyTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropFairyTree, AreaDropBase);
    ~AreaDropFairyTree(); // 00327B80
    virtual sead::SafeString* getEventPlayerName(); // 0054EF98 v48
    virtual void drop(); // 00327B30 v4C

};
