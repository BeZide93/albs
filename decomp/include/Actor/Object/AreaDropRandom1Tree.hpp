#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x448 bytes
class AreaDropRandom1Tree : public AreaDropBase
{
public:
    AreaDropRandom1Tree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropRandom1Tree, AreaDropBase);
    ~AreaDropRandom1Tree(); // 0036D78C
    virtual sead::SafeString* getEventPlayerName(); // 00557BB4 v48
    virtual void drop(); // 0036D71C v4C

};
