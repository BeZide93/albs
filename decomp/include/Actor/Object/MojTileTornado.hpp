#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojTileTornadoDelegate.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "Actor/Object/TileTornadoKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojTileTornado;
struct S_MojTileTornado_418;
struct S_MojTileTornado_43C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MojTileTornado_418
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojTileTornado_43C
{
    u8 unk0[0x4];
};

// A floor tile that the wind of the tornado rod tears out: it shakes, rises while circling the player, and breaks when it hits a wall or falls. Something may lie under it.
// 0x484 bytes
class MojTileTornado : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Shake = 1,
        cState_Rise = 2,
        cState_Fall = 3,
    };

    SEAD_RTTI_OVERRIDE(MojTileTornado, Actor);
    MojTileTornado(ActorParam* param); // 002810A0
    ~MojTileTornado(); // 00281774
    virtual void calc(); // 00280BB8 v1C
    virtual void postCalc(s32 result); // 002806D4 v20
    void enterWait(); // 00280904
    void executeWait(); // 0028109C
    void enterShake(); // 00280908
    void executeShake(); // 00280640
    void enterRise(); // 00280900
    void executeRise(); // 00280E64
    void enterFall(); // 002808CC
    void executeFall(); // 00280D30
    void updateScale(); // 00280948
    void uncover(); // 002809C4
    s32 onHit(ContactInfo* contact); // 00280B64

    ActorModel* mModel; // 40C
    CollisionShape* mShape; // 410
    Shadow* mShadow; // 414
    StateMachine<MojTileTornado> mStateMachine; // 418
    Timer mShakeTimer; // 43C
    HitInfo* mHitInfo; // 448
    s32 mSpinSpeed; // 44C
    s32 mOrbitSpeed; // 450
    TileTornadoKind mKind; // 454
    RupeeKind mRupeeKind; // 455
    u8 unk456[0x2];
    sead::Vector3f mScale; // 458
    sead::Vector3f mTilePosition; // 464
    s32 mSwitchId; // 470
    MojTileTornadoDelegate mHitDelegate; // 474
};

extern s32 cActorId_ObjTornade;
extern s32 cActorId_MojSwitchStep;
extern s32 sTileTornadoOrbitAccel;
extern s32 sTileTornadoOrbitSpeedMax;
extern s32 sTileTornadoSpinAccel;
extern s32 sTileTornadoSpinSpeedMax;
extern s32 sTileTornadoSpinBrake;
