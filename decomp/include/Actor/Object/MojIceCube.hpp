#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojIceCubeDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojIceCube;
struct S_MojIceCube_40C;
struct S_MojIceCube_418;

// 0x4 bytes, as far as is known
struct S_MojIceCube_40C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_MojIceCube_418
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Block of ice that fire melts; it stays gone.
// 0x45c bytes
class MojIceCube : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Melt = 1,
        cState_Erase = 2,
    };

    SEAD_RTTI_OVERRIDE(MojIceCube, Actor);
    MojIceCube(ActorParam* param); // 001390A4
    ~MojIceCube(); // 00139B20
    virtual void calc(); // 00138DDC v1C
    virtual void postCalc(s32 result); // 00138C94 v20
    void enterWait(); // 00138D94
    bool onHit(ContactInfo* contact); // 00138DC0
    void executeWait(); // 00138FE8
    void enterMelt(); // 00138D08
    void executeMelt(); // 00138F20
    void enterErase(); // 00138D98
    void executeErase(); // 00138C88

    StateMachine<MojIceCube> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionBody* mCollisionBody; // 434
    CollisionShape* mHitShape; // 438
    HitInfo* mHit; // 43C
    MojIceCubeDelegate mHitDelegate; // 440
    sead::Vector3f mScale; // 450
};
