#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/RoomChangeEventParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool CollisionMgr::checkHitInRoom(HitQuery* query, s32 layerMask)
{
    sead::BoundBox3f totalCorrection;
    s16 room;
    MapRoom* mapRoom;
    s32 j;
    s32 i;
    sead::Vector3f* correction;
    sead::Vector3f* correction2;
L0_0:;
    totalCorrection.set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    s32 isHit = 0;
    Actor* actor = sActorMgr->mTable.findById(query->mOwnerId);
    if (!actor) goto L1A;
L17:;
    room = actor->mRoom;
    if (room >= 0) goto L1F;
L1A:;
    room = sMapMgr->mRooms->mCurrentRoom;
L1F:;
    if (room < 0) goto L2D;
    goto L23;
L2D:;
    i = 0;
    if ((layerMask & lsl(1, i)) == 0) goto L39;
    goto L30;
L23:;
    mapRoom = &sMapMgr->mRooms->mRooms[room];
    if (&mapRoom->mCollisionLists) goto L2B_1;
    goto L2D_230;
L2B_1:;
    j = 0;
    if ((layerMask & lsl(1, j)) == 0) goto L49;
L3F:;
    isHit = isHit | checkLists(&mapRoom->mCollisionLists, &totalCorrection, j, query);
    if (mIsCheckStopped) goto L4C;
L49:;
    j++;
    if (j < 0xF) goto L3D_490;
    goto L4C;
L3D_490:;
    if ((layerMask & lsl(1, j)) == 0) goto L49;
    goto L3F;
L2D_230:;
    i = 0;
    if ((layerMask & lsl(1, i)) == 0) goto L39;
L30:;
    isHit |= checkGlobalList(&totalCorrection, i, query);
    if (mIsCheckStopped) goto L4C;
L39:;
    i++;
    if (i < 0xF) goto L2E_390;
    goto L4C;
L2E_390:;
    if ((layerMask & lsl(1, i)) == 0) goto L39;
    goto L30;
L4C:;
    if (isHit != 0) goto L4D_1;
    goto L57;
L4D_1:;
    correction = query->mCorrection;
    if (!correction) goto L57;
L50:;
    correction->setAdd(*correction, *(sead::Vector3f*)&totalCorrection);
    correction2 = query->mCorrection;
    correction2->setAdd(*correction2, totalCorrection.mMax);
L57:;
    return isHit;
}
