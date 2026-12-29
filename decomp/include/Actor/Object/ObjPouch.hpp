#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Shadow;

// 0x480 bytes
class ObjPouch : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(ObjPouch, InteractActor);
    ObjPouch(ActorParam* param); // 004E912C
    ~ObjPouch(); // 004E920C
    virtual s32 getAction(ActionInfo* info); // 0058761C v4C
    virtual s32 startAction(ActionInfo* info); // 004E90F4 v50

    ActorModel* mModel; // 478
    Shadow* mShadow; // 47C
};
