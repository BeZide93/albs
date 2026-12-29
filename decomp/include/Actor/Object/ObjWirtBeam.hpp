#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjWirtBeamDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ObjWirtBeam;
struct S_ObjWirtBeam_40C;
struct S_ObjWirtBeam_438;
struct S_ObjWirtBeam_43C;
struct S_ObjWirtBeam_440;

// 0x4 bytes, as far as is known
struct S_ObjWirtBeam_40C
{
    u8 unk0[0x4];
};

// 0x62 bytes, as far as is known
struct S_ObjWirtBeam_43C
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x62 bytes, as far as is known
struct S_ObjWirtBeam_438
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x4 bytes, as far as is known
struct S_ObjWirtBeam_440
{
    u8 unk0[0x4];
};

// The beam from the eye of Arrghus (Wart in Japanese): a laser, then a hot spot in the water, then a pillar of water.
// 0x49c bytes
class ObjWirtBeam : public Actor
{
public:
    enum State {
        cState_Laser = 0,
        cState_HeatPoint = 1,
        cState_WaterPillar = 2,
        cState_Erase = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjWirtBeam, Actor);
    ObjWirtBeam(ActorParam* param); // 00198058
    ~ObjWirtBeam(); // 001986D8
    virtual void calc(); // 00197F1C v1C
    virtual f32* getMatrix(); // v4C
    virtual sead::Vector3f* getScale(); // v50
    void executeLaser(); // 00197BC8
    bool onLaserHit(); // 00197C08
    void enterLaser(); // 00197C4C
    void updateShapes(); // 00197CA0
    void enterHeatPoint(); // 00197EC0
    void executeHeatPoint(); // 00197C18
    void enterWaterPillar(); // 00197EEC
    void executeWaterPillar(); // 00197C70
    void enterErase(); // 00197C48
    void executeErase(); // 00197BBC

    StateMachine<ObjWirtBeam> mStateMachine; // 40C
    CollisionShape* mPillarShape; // 430
    CollisionShape* mLaserShape; // 434
    Collider* mPillarCollider; // 438
    Collider* mLaserCollider; // 43C
    Timer mTimer; // 440
    sead::Vector3f mScale; // 44C
    sead::Matrix34f mMatrix; // 458
    ObjWirtBeamDelegate mHitDelegate; // 488
    bool mIsHit; // 498
    u8 unk499[0x3];
};
