#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Event;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStatePreWall;
namespace xlink { class EventELink; }
namespace xlink { class HandleELink; }

// Refers to an effect as long as the event still has the same number.
// 0x8 bytes, as far as is known
class xlink::HandleELink
{
public:
    HandleELink(); // 004A3948
    bool isAlive(); // 005811E8
    void fade(); // 004A3788
    xlink::HandleELink* setMatrixFromNormal(sead::Vector3f* normal, sead::Vector3f* position, f32 scale); // 004A37EC
    void construct(); // 0027D458

    xlink::EventELink* mEvent; // 0
    s32 mId; // 4
};

// The change between walking and being a painting on the wall, in both directions.
// 0xcc bytes, as far as is known
class PlayerStatePreWall : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStatePreWall, PlayerState);
    PlayerStatePreWall(PlayerStateArg* arg); // 0038EFE8
    ~PlayerStatePreWall(); // 0038F074
    virtual void enter(PlayerStateChange* change); // 0038E13C v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0038EA34 v14
    virtual void onEventCalc(Event* event); // 0038E8C8 v18
    void requestCamera(bool isOut, bool isIn); // 0038E900

    u8 unk64[0xc];
    u8 unk70; // 70
    bool mHasEnteredWall; // 71
    bool mIsOutByInput; // 72
    u8 unk73[0x1];
    u16 unk74; // 74
    u16 unk76; // 76
    u16 unk78; // 78
    u8 unk7A[0x2];
    sead::Vector3f mWallNormal; // 7C
    sead::Vector3f mWallPosition; // 88
    s32 mWallActorId; // 94
    sead::Vector3f mCameraOffset; // 98
    bool mNeedsCamera; // A4
    bool mIsCameraOut; // A5
    bool mIsCameraIn; // A6
    u8 unkA7[0x1];
    xlink::HandleELink mEffect; // A8
    s32 mLandTimer; // B0
    sead::Vector3f mPrevOffset; // B4
    sead::Vector3f mOutOffset; // C0
};

void toggleCameraWallMode(); // 002916E8
bool turnAlongWall(s32* outAngle, s32 wallAngle, s32 angle); // 0051D188
void hermiteAngle(s32* out, s32 from, s32 to, f32 startSlope, f32 endSlope, f32 rate); // 0051D1C0
