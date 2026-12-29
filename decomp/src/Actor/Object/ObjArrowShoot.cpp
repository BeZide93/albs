#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjArrow::shoot(sead::Vector3f* position, s32 angle, s16 kind, s32 ownerId, f32 speed, s16 model)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjArrow);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    if (kind == 0) ((ActorParam*)param)->mRoom = -1;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mArgs[0] = kind;
    ((ActorParam*)param)->mArgs[1] = model;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mFloatArg = speed;
    ((ActorParam*)param)->mParentId = ownerId;
    if (kind == 0) field<s32>(((ActorParam*)param), 0x2C0) |= 1;
    sActorMgr->requestSpawn(((ActorParam*)param));
}
