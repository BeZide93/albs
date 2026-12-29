#include "Actor/Enemy/TagKyameronGenerator.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

void TagKyameronGenerator::init()
{
    TagKyameronGenerator::spawnFirstKyameron(&mSpawnPosition, mArgs[0], mFollowsSurface);
}

void TagKyameronGenerator::spawnKyameron(sead::Vector3f* position, s16 direction, s16 flags)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyKyameron);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[1] = direction;
    ((ActorParam*)param)->mArgs[2] = flags;
    ((ActorParam*)param)->mPosition.z = z;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void TagKyameronGenerator::postCalc(s32 result)
{
    if (mFollowsSurface == 1 && result == 0 && sEventMgr->mCurrent) updateSpawnHeight();
    ActorBase::postCalc(result);
}

void TagKyameronGenerator::updateSpawnHeight()
{
    s32 end[3];
    s32 correction[3];
    s32 query[11];
    sead::Vector3f start;
    s32 x;
    start = mSpawnPosition;
    s32 y = bits(mSpawnPosition.y);
    s32 z = bits(mSpawnPosition.z);
    field<s32>(end, 0x0) = bits(mSpawnPosition.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    start.y += 10.0f;
    field<f32>(end, 0x4) = flt(y) - 10.0f;
    x = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    field<s32>(correction, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(correction, 0x0) = x;
    field<s32>(correction, 0x4) = y2;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 128;
    field<s32>(query, 0x0) = (s32)correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) mSpawnPosition.y = field<f32>(end, 0x4) + field<f32>(correction, 0x4) + 0.01f;
}

void TagKyameronGenerator::calc()
{
    mTimer++;
    if (0xB4 <= mTimer) {
        TagKyameronGenerator::spawnKyameron(&mSpawnPosition, mArgs[0], mFollowsSurface);
        mTimer = 0;
    }
}

TagKyameronGenerator::~TagKyameronGenerator()
{

}
