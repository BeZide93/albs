#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class PullSwitchBase;
struct S_0052FDCC;

// 0xc bytes, as far as is known
struct S_0052FDCC
{
    sead::SafeString* unk0; // 0
    sead::SafeString* unk4; // 4
    f32 unk8; // 8
};

// Base of the handles that the player takes hold of and pulls toward +z.
// 0x4b0 bytes, as far as is known
class PullSwitchBase : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(PullSwitchBase, InteractActor);
    PullSwitchBase(ActorParam* param); // 001E5F14
    ~PullSwitchBase(); // 001E5F9C
    virtual s32 getAction(ActionInfo* info); // 0052FE8C v4C
    virtual s32 startAction(ActionInfo* info); // 001E5B2C v50
    virtual s32 getHoldFrames(); // 0052FE10 v54
    virtual bool isAtStart(); // 001E5EDC v58
    virtual void getPullPosition(sead::Vector3f* outPosition, s32* outAngle); // 0052FFD0 v5C
    virtual bool onPullEnd(); // 001E5D38 v60
    virtual bool canPull(); // 001E5B88 v64
    void setup(u8 kind, f32 x, f32 y, f32 z, f32 length, f32 speed); // 001E5B90
    void moveToEnd(); // 001E5CEC
    void getHandlePosition(sead::Vector3f* out); // 0052FDCC
    void getMove(sead::Vector3f* out); // 0052FE18
    bool isHeldByPlayer(); // 0052FDE8
    bool isReturned(); // 001E5B38
    void moveBack(); // 001E5DA8
    void moveForward(); // 001E5BE4
    void setPullSpeed(f32 speed); // 001E5B70
    void setHandleZ(f32 z); // 001E5EAC
    bool isPlayerLeft(); // 0052FE5C
    void getHandleOffset(sead::Vector3f* out); // 00530064
    bool isNearEnd(); // 0053007C
    static bool isPullStarting(); // 00530280

    sead::Vector3f mHandlePosition; // 478
    sead::Vector3f mPrevHandlePosition; // 484
    sead::Vector3f mHandleStartPosition; // 490
    sead::Vector3f mEndPosition; // 49C
    f32 mMinFacingCos; // 4A8
    bool mIsFixed; // 4AC
    u8 unk4AD[0x3];
};

inline PullSwitchBase::~PullSwitchBase()
{

}
