#include "Actor/Enemy/TagKyameronGeneratorSpawn.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyKyameron.hpp"
#include "Actor/Enemy/TagKyameronGenerator.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

// The first one is made at once and starts without the appear animation.
void TagKyameronGenerator::spawnFirstKyameron(sead::Vector3f* position, s16 direction, s32 flags)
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
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[2] = flags | 2;
    sActorMgr->spawn(((ActorParam*)param), 0);
}

void EnemyKyameron::enterReaction()
{

}
