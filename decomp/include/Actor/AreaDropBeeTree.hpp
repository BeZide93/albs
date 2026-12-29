#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// When something hits the tree, a bee comes out.
// 0x448 bytes
class AreaDropBeeTree : public AreaDropBase
{
public:
    AreaDropBeeTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropBeeTree, AreaDropBase);
    ~AreaDropBeeTree(); // 0029EE9C
    virtual sead::SafeString* getEventPlayerName(); // 00541AD8 v48
    virtual void drop(); // 0029EE64 v4C

};
