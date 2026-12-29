#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Remembers whether cracked ice or a pillar of sand lies ahead.
bool EnemyShadowLink::onSweepContact(ContactInfo* contact)
{
    f32 x;
    f32 y;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MassTileIce) {
            Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo(MassTileIce::getRuntimeTypeInfoStatic());
            if (actor2) actor2 = actor;
            if (actor2) {
                s32 otherUserData = contact->mOtherUserData;
                s32 v2 = field<s32>(actor2, 0x61C);
                s32 tile = (u32)v2 > (u16)otherUserData ? field<s32>(actor2, 0x620) + ((u16)otherUserData * 0xF << 2) : field<s32>(actor2, 0x620);
                if (field<u8>(tile, 0x34) != 1) {
                    s32 sameTile = (u32)v2 > (u16)otherUserData ? field<s32>(actor2, 0x620) + ((u16)otherUserData * 0xF << 2) : field<s32>(actor2, 0x620);
                    if (field<u8>(sameTile, 0x34) != 2) goto L53;
                }
                mIsIceAhead = true;
                s32 v5 = field<s32>(actor2, 0x61C);
                s32 v6 = (u16)contact->mOtherUserData;
                s32 v7 = (u32)v5 > (u32)v6 ? field<s32>(actor2, 0x620) + (v6 * 0xF << 2) : field<s32>(actor2, 0x620);
                if (field<s32>(v7, 0x24) != 0) {
                    s32 v8 = field<s32>(actor2, 0x620);
                    if ((u32)v5 > (u32)v6) v8 = v8 + (v6 * 0xF << 2);
                    sead::Vector3f* kclPosition = ((CollisionBody*)field<s32>(v8, 0x24))->getKclPosition();
                    f32 x5 = kclPosition->x;
                    y = kclPosition->y;
                    mIceAheadPosition.z = kclPosition->z;
                    mIceAheadPosition.x = x5;
                    mIceAheadPosition.y = y;
                }
            }
        }
    L53:;
        s32 actorId2 = actor->getActorId();
        if (actorId2 == cActorId_ObjSandPillar && contact->mNormal.y > 0.6f && mPosition.y <= mStartPosition.y + 1.0f) mIsSandPillarAhead = true;
    }
    return false;
}
