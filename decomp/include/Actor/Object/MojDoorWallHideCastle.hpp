#pragma once

#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4f4 bytes
class MojDoorWallHideCastle : public MojDoorWallHideBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorWallHideCastle, MojDoorWallHideBase);
    MojDoorWallHideCastle(ActorParam* param); // 0039B020
    ~MojDoorWallHideCastle(); // 0039B590

};
