#pragma once

#include "Actor/AreaChangeBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class AreaChangeScene;
class CollisionBody;
class CollisionShape;
struct S_AreaChangeScene_46C;
class StageLocation;

// 0x1c bytes, as far as is known
struct S_AreaChangeScene_46C
{
    s32 unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
};

// Takes the player to another stage: a door, stairs, the edge of a map or a fissure.
// 0x484 bytes
class AreaChangeScene : public AreaChangeBase
{
public:
    SEAD_RTTI_OVERRIDE(AreaChangeScene, AreaChangeBase);
    AreaChangeScene(ActorParam* param); // 0029E9F0
    ~AreaChangeScene(); // 0029EE14
    virtual void calc(); // 00151514 v1C
    virtual void postCalc(s32 result); // 0029E798 v20
    virtual void onPlayerTouch(); // 0029E5E0 v4C
    virtual f32* getMatrix(); // v50
    void updateFissureEffect(); // 0029E7B0
    bool getDestination(StageLocation* outLocation); // 0052138C
    s32 requestChange(); // 005416A0

    u8 unk424[0xc];
    sead::Matrix34f mMatrix; // 430
    sead::Vector3f mDirection; // 460
    CollisionBody* mGroundBody; // 46C
    CollisionShape* mGroundShape; // 470
    xlink::HandleELink mEffect; // 474
    s32 mLinkedActorId; // 47C
    bool mHasLinkedActor; // 480
    bool mShowsEffect; // 481
    u16 mFindTimer; // 482
};
