#pragma once

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x7c4 bytes
class TagHolocaustOnEventChecker : public TagHolocaustChecker
{
public:
    TagHolocaustOnEventChecker(ActorParam* param) : TagHolocaustChecker(param) {}
    SEAD_RTTI_OVERRIDE(TagHolocaustOnEventChecker, TagHolocaustChecker);
    ~TagHolocaustOnEventChecker(); // 003C029C
    virtual void postCalc(s32 result); // 003C027C v20

};
