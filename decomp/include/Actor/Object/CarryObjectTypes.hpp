#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/ThrowGuide.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;

// Base of what the player can lift, carry and throw: pots, bombs, stones, bushes, cuccos.
// 0x4f4 bytes, as far as is known
class CarryObject : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(CarryObject, InteractActor);
    CarryObject(ActorParam* param, bool keepsVelocity); // 001E4B08
    ~CarryObject(); // 001E4BBC
    virtual bool preCalc(); // 001E46CC v18
    virtual void postCalc(s32 result); // 001E47F4 v20
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 001E461C v24
    virtual s32 getAction(ActionInfo* info); // 0052F888 v4C
    virtual s32 startAction(ActionInfo* info); // 001E4694 v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual bool onLift(s32 carrierId); // 001E4AE4 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 001E4A5C v5C
    virtual f32 getCarrySpeedRate(); // 0052F8C4 v60
    virtual void onCarriedRoomLeave(); // 001E48F4 v64
    virtual void vf68(); // 001E48D0 v68
    virtual s32 vf6C(); // 0052F8D0 v6C
    s32 func_00521054(); // 00521054
    void setLiftAction(u8 action); // 001E48F8

    ActorModel* mModel; // 478
    s32 unk47C; // 47C
    ThrowGuide mThrowGuide; // 480
    u8 mLiftAction; // 4CC
    u8 unk4CD[0x3];
    sead::Vector3f mShadowPosition; // 4D0
    s32 mCarrierId; // 4DC
    f32 mCarrierBlend; // 4E0
    u32 mThrowFrames; // 4E4
    f32 mThrowStartRate; // 4E8
    f32 mThrowEndRate; // 4EC
    bool mIsVisible; // 4F0
    bool mIsCarried; // 4F1
    bool mCanLift; // 4F2
    u8 unk4F3[0x1];
};

inline CarryObject::~CarryObject()
{

}
