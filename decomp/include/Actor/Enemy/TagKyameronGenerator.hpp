#pragma once

#include "Actor/ActorBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
struct S_0038F58C;
struct S_TagKyameronGenerator_32C;
class TagKyameronGenerator;

// 0x4 bytes, as far as is known
struct S_TagKyameronGenerator_32C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0038F58C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// Makes an EnemyKyameron every three seconds.
// 0x334 bytes
class TagKyameronGenerator : public ActorBase
{
public:
    TagKyameronGenerator(ActorParam* param) : ActorBase(param), mTimer(0), mFollowsSurface(false) {}
    SEAD_RTTI_OVERRIDE(TagKyameronGenerator, ActorBase);
    ~TagKyameronGenerator(); // 0038F6D8
    virtual void init(); // 002188FC v14
    virtual void calc(); // 0038F694 v1C
    virtual void postCalc(s32 result); // 0038F544 v20
    void updateSpawnHeight(); // 0038F58C
    static void spawnFirstKyameron(sead::Vector3f* position, s16 direction, s32 flags); // 00218910
    static void spawnKyameron(sead::Vector3f* position, s16 direction, s16 flags); // 00218A04

    sead::Vector3f mSpawnPosition; // 320
    s32 mTimer; // 32C
    bool mFollowsSurface; // 330
    u8 unk331[0x3];
};
