#include "Collision/CollisionMgrRemoveCollider.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ColliderTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void CollisionMgr::removeCollider(Collider* collider)
{
    S_C_006ED898_5C* s_C_006ED898_5C = collider->unk5C;
    if (s_C_006ED898_5C) {
        collider->unk5C = NULL;
        collider->unk50.erase();
        s_C_006ED898_5C->unk8--;
    }
    sead::ListImpl* list = collider->mList;
    sead::ListNode* listNode = &collider->mListNode;
    if (list) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        listNode = (sead::ListNode*)(list->mCount - 1);
        list->mCount = (s32)listNode;
    }
}

void CollisionMgr::visitBodyPolygons(CollisionBody* body, sead::Vector3f* center, KclPolygonDelegate* delegate, f32 radius, f32 reach, s32 attributeMask, bool isCacheUsed)
{
    sead::Vector3f localPoint;
    sead::BoundBox3f localBox;
    sead::Vector3f localCenter;
    sead::Vector3f corner2;
    sead::Vector3f localCornerZ;
    sead::Vector3f shapeCenter;
    sead::Vector3f cornerZ;
    sead::Vector3f localCorner;
    sead::Vector3f vector2;
    f32 localRadius;
    sead::Vector3f boxMax;
    sead::Vector3f corner;
    sead::BoundBox3f box;
    sead::Vector3f boxMin;
    sead::Vector3f vector;
    if (body->mIsEnabled && body->hasModel()) {
        f32 x = center->x;
        KclShape* kclShape = body->mKclShape;
        if (kclShape->mMin.x <= x + reach) {
            f32 z = center->z;
            if (kclShape->mMin.z <= z + reach && kclShape->mMax.x >= x - reach && kclShape->mMax.z >= z - reach) {
                f32 y = center->y;
                if (kclShape->mMin.y <= y + reach && y - reach <= kclShape->mMax.y) {
                    sCheckedBody = body;
                    if (!isCacheUsed) {
                        if (!body->mModel) {
                            if (!(kclShape->getSphereRadius() > radius)) {
                                box.mMin.x = 3.40282347e38f;
                                box.mMin.y = 3.40282347e38f;
                                box.mMin.z = 3.40282347e38f;
                                box.mMax.x = -3.40282347e38f;
                                box.mMax.y = -3.40282347e38f;
                                box.mMax.z = -3.40282347e38f;
                                f32 x2 = center->x;
                                f32 y2 = center->y;
                                f32 z2 = center->z;
                                corner.x = x2;
                                corner.y = y2;
                                corner.z = z2;
                                corner.x = x2 + radius;
                                box.merge(&corner);
                                corner.x = corner.x - radius * 2.0f;
                                box.merge(&corner);
                                f32 y3 = center->y;
                                f32 z3 = center->z;
                                cornerZ.x = center->x;
                                cornerZ.y = y3;
                                cornerZ.z = z3;
                                cornerZ.z = z3 + radius;
                                box.merge(&cornerZ);
                                cornerZ.z = cornerZ.z - radius * 2.0f;
                                box.merge(&cornerZ);
                                vector.setSub(*(sead::Vector3f*)&box, kclShape->mPosition);
                                boxMin = vector;
                                vector2.setSub(box.mMax, kclShape->mPosition);
                                boxMax = vector2;
                                kclShape->visitPolygonsInBox(&boxMin, &boxMax, attributeMask, delegate);
                            } else {
                                corner2.setSub(*center, kclShape->mPosition);
                                shapeCenter = corner2;
                                kclShape->visitPolygonsAt(&shapeCenter, attributeMask, delegate);
                            }
                        } else {
                            localRadius = radius;
                            ((TransformedKclShape*)kclShape)->toLocalLength(&localRadius, radius);
                            f32 sphereRadius3 = kclShape->getSphereRadius();
                            if (!(sphereRadius3 > localRadius)) {
                                ((TransformedKclShape*)kclShape)->toLocalPosition(&localCenter, center);
                                localBox.mMin.x = 3.40282347e38f;
                                localBox.mMin.y = 3.40282347e38f;
                                localBox.mMin.z = 3.40282347e38f;
                                localBox.mMax.x = -3.40282347e38f;
                                localBox.mMax.y = -3.40282347e38f;
                                localBox.mMax.z = -3.40282347e38f;
                                f32 x39 = localCenter.x;
                                f32 y4 = localCenter.y;
                                f32 z4 = localCenter.z;
                                localCorner.x = x39;
                                localCorner.y = y4;
                                localCorner.z = z4;
                                localCorner.x = x39 + radius;
                                localBox.merge(&localCorner);
                                localCorner.x = localCorner.x - radius * 2.0f;
                                localBox.merge(&localCorner);
                                f32 y5 = localCenter.y;
                                f32 z5 = localCenter.z;
                                localCornerZ.x = localCenter.x;
                                localCornerZ.y = y5;
                                localCornerZ.z = z5;
                                localCornerZ.z = z5 + radius;
                                localBox.merge(&localCornerZ);
                                localCornerZ.z = localCornerZ.z - radius * 2.0f;
                                localBox.merge(&localCornerZ);
                                kclShape->visitPolygonsInBox((sead::Vector3f*)&localBox, &localBox.mMax, attributeMask, delegate);
                            } else {
                                ((TransformedKclShape*)kclShape)->toLocalPosition(&localPoint, center);
                                kclShape->visitPolygonsAt(&localPoint, attributeMask, delegate);
                            }
                        }
                    } else if (kclShape->mPolygonCache[0] != 0) {
                        kclShape->visitCachedPolygons(delegate, attributeMask);
                    }
                    sCheckedBody = NULL;
                }
            }
        }
    }
}
