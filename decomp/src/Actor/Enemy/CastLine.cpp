#include "Actor/Enemy/CastLine.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 data_00695164;
extern f32 data_00695168;
extern u8 data_006F49E0[];

bool castLine(EnemyBase* enemy, sead::Vector3f* start, sead::Vector3f* end, LineHit* hit, u8 a4, s32 a5, s32 a6)
{
    s32 query[11];
    s32 collector[17];
    s32 isHit;
    f32 y;
    f32 z;
    f32 x = data_00695164;
    f32 x2 = data_00695168;
    field<s32>(collector, 0x4) = (s32)collector;
    field<f32>(collector, 0x8) = x;
    field<f32>(collector, 0xC) = x2;
    field<s32>(collector, 0x0) = (s32)data_006F49E0;
    field<s32>(collector, 0x10) = a5;
    copy<3>((void*)((s32)collector + 0x14), start);
    copy<3>((void*)((s32)collector + 32), start);
    field<f32>(collector, 0x2C) = 0.0f;
    field<f32>(collector, 0x30) = 1.0f;
    field<f32>(collector, 0x34) = 0.0f;
    field<u8>(collector, 0x3C) = 0;
    field<u8>(collector, 0x3D) = a4;
    field<s32>(collector, 0x38) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x7F;
    field<s32>(query, 0x4) = (s32)collector;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)end;
    if (!sCollisionMgr->checkLine((SweepQuery*)query, a6) || field<u8>(collector, 0x3C) == 0) {
        isHit = 0;
    } else {
        if (hit) {
            hit->mPosition.x = field<f32>(collector, 0x20);
            hit->mPosition.y = field<f32>(collector, 0x24);
            hit->mPosition.z = field<f32>(collector, 0x28);
            hit->mNormal.x = field<f32>(collector, 0x2C);
            hit->mNormal.y = field<f32>(collector, 0x30);
            hit->mNormal.z = field<f32>(collector, 0x34);
            hit->mRate = 1.0f;
            hit->mActorId = field<s32>(collector, 0x38);
            f32 x7 = start->x;
            f32 endX = end->x;
            if (x7 != endX || start->y != end->y || start->z != end->z) {
                f32 x9 = x7 - field<f32>(collector, 0x20);
                y = start->y;
                z = start->z;
                f32 x10 = y - field<f32>(collector, 0x24);
                f32 x11 = z - field<f32>(collector, 0x28);
                f32 x12 = y - end->y;
                f32 x13 = z - end->z;
                hit->mRate = __builtin_sqrtf(x9 * x9 + x10 * x10 + x11 * x11) / __builtin_sqrtf((x7 - endX) * (x7 - endX) + x12 * x12 + x13 * x13);
            }
        }
        isHit = 1;
    }
    return isHit;
}
