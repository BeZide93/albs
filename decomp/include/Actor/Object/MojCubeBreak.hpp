#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojCubeBreakDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojCubeBreak;
struct S_001BF634;
struct S_001BF634_2C;

// 0x30 bytes, as far as is known
struct S_001BF634
{
    u8 unk0[0x2c];
    S_001BF634_2C* unk2C; // 2C
};

// 0x2 bytes, as far as is known
struct S_001BF634_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// Block that a bomb or a rolling boulder breaks; it stays broken if it has a flag.
// 0x42c bytes
class MojCubeBreak : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojCubeBreak, Actor);
    MojCubeBreak(ActorParam* param); // 001BF7C0
    ~MojCubeBreak(); // 001BF97C
    virtual void calc(); // 001BF78C v1C
    virtual bool isInRange(); // 001BF6DC v34
    bool onHit(ContactInfo* contact); // 001BF634
    void breakApart(); // 001BF70C

    ActorModel* mModel; // 40C
    CollisionShape* mBodyShape; // 410
    CollisionShape* mHitShape; // 414
    CollisionBody* mCollisionBody; // 418
    MojCubeBreakDelegate mHitDelegate; // 41C
};
