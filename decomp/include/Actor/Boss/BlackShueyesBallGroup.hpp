#pragma once

#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesTriangleJointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class BlackShueyesBallGroup;
class Collider;
class CollisionShape;
class EnemyBlackShueyes;
struct S_0032C84C_A4;
struct S_0032C84C_A8;

// 0x62 bytes, as far as is known
struct S_0032C84C_A8
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// Three balls of the boss and the triangle of light between them.
// 0xd8 bytes, as far as is known
class BlackShueyesBallGroup
{
public:
    BlackShueyesBallGroup(EnemyBlackShueyes* owner, bool isMain); // 0032CE78
    void shootBalls(); // 0032CBB8
    void updateTriangle(); // 0032CCC4
    void destroyBalls(); // 0032CD88
    void getBallPosition(sead::Vector3f* outPosition, s32 ball); // 0032C750
    void cancelAttack(); // 0032C7F8
    void startTriangleAttack(); // 0032C84C
    void calcTrianglePoint(sead::Vector3f* outPoint); // 0032C920

    EnemyBlackShueyes* mOwner; // 0
    sead::Vector3f mPositions[3]; // 4
    s32 mBallIds[3]; // 28
    BlackShueyesBallFormation mFormation; // 34
    CollisionShape* mTriangleShape; // A4
    Collider* mTriangleCollider; // A8
    ActorModel* mTriangleModel; // AC
    BlackShueyesTriangleJointCallback mJointCallback; // B0
    s32 mCalculatedMask; // C8
    s32 mTriangleTimer; // CC
    s32 mShotBallNum; // D0
    bool mIsMain; // D4
    u8 unkD5[0x3];
};

// 0x30 bytes, as far as is known
struct S_0032C84C_A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x1c];
    s32 unk2C; // 2C
};
