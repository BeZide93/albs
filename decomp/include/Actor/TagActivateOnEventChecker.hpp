#pragma once

#include "Actor/TagActivateChecker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x940 bytes
class TagActivateOnEventChecker : public TagActivateChecker
{
public:
    TagActivateOnEventChecker(ActorParam* param) : TagActivateChecker(param) {}
    SEAD_RTTI_OVERRIDE(TagActivateOnEventChecker, TagActivateChecker);
    ~TagActivateOnEventChecker(); // 003BB76C
    virtual void postCalc(s32 result); // 004ECEDC v20

};
