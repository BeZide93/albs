#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/MapBlockTouchDelegate.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class MapBlock;
struct S_MapBlock_488;

// 0x4 bytes, as far as is known
struct S_MapBlock_488
{
    u8 unk0[0x4];
};

// One red or blue block with a model of the map's own, which sinks or rises like those of MassBlockColorBase.
// 0x4b8 bytes
class MapBlock : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(MapBlock, InteractActor);
    MapBlock(ActorParam* param); // 004D1114
    ~MapBlock(); // 004D1420
    virtual void postCalc(s32 result); // 004D0C60 v20
    void updateBlock(); // 004D0C80
    void onTouch(s32* actorId, bool isTouching); // 004D0EB4
    void updatePosition(); // 004D0F4C
    void setColorRate(f32 rate); // 004D1064

    ActorModel* mModel; // 478
    CollisionBody* mCollisionBody; // 47C
    u8 unk480[0x4];
    f32 mOffsetY; // 484
    s32 mMoveFrameNum; // 488
    f32 mHeight; // 48C
    f32 mMoveSpeed; // 490
    f32 mRatePerFrame; // 494
    s32 mMoveFrames; // 498
    s32 mColorMaterial; // 49C
    MassBlockColorState mState; // 4A0
    bool mIsInverted; // 4A1
    bool mIsLiftingPlayer; // 4A2
    u8 unk4A3[0x5];
    MapBlockTouchDelegate mTouchDelegate; // 4A8
};

f32 getColorBlockHeight(); // 00359D8C
