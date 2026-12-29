#pragma once

#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4f4 bytes
class MojDoorWallHideDokuro : public MojDoorWallHideBase
{
public:
    MojDoorWallHideDokuro(ActorParam* param) : MojDoorWallHideBase(param) {}
    SEAD_RTTI_OVERRIDE(MojDoorWallHideDokuro, MojDoorWallHideBase);
    ~MojDoorWallHideDokuro(); // 0039B5B8

};
