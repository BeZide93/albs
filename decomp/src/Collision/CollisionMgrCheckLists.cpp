#include "Collision/CollisionMgrCheckLists.hpp"

#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool CollisionMgr::checkLists(CollisionLists* lists, sead::BoundBox3f* correction, s32 layer, HitQuery* query)
{
    CollisionLists* collisionLists = lists;
    s32 isHit = 0;
    mIsCheckStopped = false;
    CollisionLists* collisionLists2 = collisionLists;
    sead::ListImpl* listImpl = &collisionLists->mColliders[layer];
    if ((u32)layer < 0xF) {
        collisionLists = (CollisionLists*)listImpl;
        collisionLists2 = (CollisionLists*)listImpl;
    }
    sead::ListNode* node = collisionLists->mColliders[0].mStartEnd.mNext;
    CollisionLists* collisionLists3 = collisionLists2;
    while ((s32)node != (s32)collisionLists3) {
        s32 collider = field<s32>(node, 0x8);
        if (query->mOwnerId != field<s32>(collider, 0x14) && field<u8>(collider, 0x61) != 0) {
            sead::Vector3f* colliderCorrection = query->mCorrection;
            if (colliderCorrection) colliderCorrection = &correction->mMin;
            s32 isColliderHit = vcall<s32>(collider, 0x10, (s32)colliderCorrection, (s32)query);
            bool isCheckStopped = mIsCheckStopped;
            if (isColliderHit != 0) isHit = 1;
            if (isCheckStopped) return isHit;
        }
        node = node->mNext;
    }
    if (!mIsCheckStopped && checkGlobalList(correction, layer, query)) isHit = 1;
    return isHit;
}

bool CollisionMgr::checkGlobalList(sead::BoundBox3f* correction, s32 layer, HitQuery* query)
{
    s32 isHit = 0;
    mIsCheckStopped = false;
    CollisionLists* collisionLists = &mGlobalLists;
    sead::ListImpl* listImpl = &mGlobalLists.mColliders[layer];
    if ((u32)layer < 0xF) {
        collisionLists = (CollisionLists*)listImpl;
    } else {
        listImpl = &mGlobalLists.mColliders[0];
    }
    sead::ListNode* node = listImpl->mStartEnd.mNext;
    while ((s32)node != (s32)collisionLists) {
        s32 collider = field<s32>(node, 0x8);
        if (query->mOwnerId != field<s32>(collider, 0x14) && field<u8>(collider, 0x61) != 0) {
            sead::Vector3f* colliderCorrection = query->mCorrection;
            if (colliderCorrection) colliderCorrection = &correction->mMin;
            s32 isColliderHit = vcall<s32>(collider, 0x10, (s32)colliderCorrection, (s32)query);
            bool isCheckStopped = mIsCheckStopped;
            if (isColliderHit != 0) isHit = 1;
            if (isCheckStopped) break;
        }
        node = node->mNext;
    }
    return isHit;
}
