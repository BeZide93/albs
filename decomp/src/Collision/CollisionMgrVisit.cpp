#include "Collision/CollisionMgrVisit.hpp"

#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_00709D4C[];
extern s32 data_00709D50;
extern sead::PtrArrayImpl sPolygonCells;
extern void** sPolygonCellPtrs;
extern void* sPolygonCellBuffer[100];
extern sead::PtrArrayImpl sShapeCells;
extern CollisionShape* data_0073463C;
extern void* sShapeCellBuffer[100];

void CollisionMgr::visitPolygons(sead::Vector3f* center, KclPolygonDelegate* delegate, s32 attributeMask, f32 radius, f32 reach, s32 layerMask, bool isCacheUsed)
{
    sead::Vector3f extent;
    sead::Vector3f rangeMin;
    s32 rangeMax[9];
    f32 x16;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 x;
    s32 lists;
    s32 layer;
    s32 v;
    sead::ListImpl* listImpl;
    s32 cellIndex;
    s32 ptrNum;
    s32 foundNum;
    void* cell;
    s32 node;
    s32 listsOffset;
    s32 layerOffset;
    s32 v13;
    s32 v14;
    s32 endNode;
    s32 listsNode;
L0_0:;
    field<f32>(rangeMax, 0x1C) = radius;
    field<f32>(rangeMax, 0x20) = reach;
    field<f32>(rangeMax, 0xC) = x16;
    field<f32>(rangeMax, 0x10) = x17;
    field<f32>(rangeMax, 0x14) = x18;
    field<f32>(rangeMax, 0x18) = x19;
    extent.x = reach;
    extent.y = reach;
    extent.z = reach;
    rangeMin.setSub(*center, extent);
    ((sead::Vector3f*)rangeMax)->setAdd(*center, extent);
    if (((s32&)data_00709D4C & 1) != 0) goto L25;
    goto L18;
L25:;
    layer = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L74;
    goto L2D;
L18:;
    v = __cxa_guard_acquire((s32*)data_00709D4C);
    if (v == 0) goto L25_180;
    goto L1C;
L25_180:;
    layer = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L74;
    goto L2D;
L1C:;
    sPolygonCells.mPtrNum = 0;
    sPolygonCells.mPtrNumMax = 0;
    sPolygonCellPtrs = NULL;
    sPolygonCells.setBuffer(0x64, (void*)sPolygonCellBuffer);
    layer = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L74;
L2D:;
    sPolygonCells.mPtrNum = 0;
    collectCells(&rangeMin, (sead::Vector3f*)rangeMax, &sPolygonCells, layer);
    ptrNum = sPolygonCells.mPtrNum;
    cellIndex = 0;
    if (ptrNum <= 0) goto L55;
L3A:;
    foundNum = sPolygonCells.mPtrNum;
    cell = (u32)foundNum > (u32)cellIndex ? sPolygonCellPtrs[cellIndex] : NULL;
    node = field<s32>((u32)foundNum > (u32)cellIndex ? sPolygonCellPtrs[cellIndex] : NULL, 0x4);
    if ((u32)node == (u32)(s32)cell) goto L52;
L47:;
    visitBodyPolygons((CollisionBody*)field<s32>(node, 0x8), center, delegate, radius, reach, attributeMask, isCacheUsed);
    node = field<s32>(node, 0x4);
    if ((u32)node != (u32)(s32)cell) goto L47;
L52:;
    cellIndex++;
    if (cellIndex < ptrNum) goto L3A;
L55:;
    listsOffset = field<s32>(listImpl, 0xC);
    layerOffset = layer * 3;
    lists = (s32)((u8*)listImpl->mStartEnd.mNext + -listsOffset);
L70:;
    if (lists != (s32)((u8*)listImpl + -field<s32>(listImpl, 0xC))) goto L5A;
    goto L74;
L5A:;
    v13 = layer;
    v14 = lists + 0xB4;
    if ((u32)v13 < 6) goto L5C_1;
    goto L5D;
L5C_1:;
    v14 = v14 + (layerOffset << 2);
L5D:;
    endNode = lists + 0xB4;
    listsNode = field<s32>(v14, 0x4);
    if ((u32)v13 < 6) goto L5F_1;
    goto L60;
L5F_1:;
    endNode = endNode + (layerOffset << 2);
L60:;
    if (listsNode == endNode) goto L6D;
L62:;
    visitBodyPolygons((CollisionBody*)field<s32>(listsNode, 0x8), center, delegate, radius, reach, attributeMask, isCacheUsed);
    listsNode = field<s32>(listsNode, 0x4);
    if (listsNode != endNode) goto L62;
L6D:;
    lists = field<s32>(lists, listsOffset + 0x4) - listsOffset;
    goto L70;
L74:;
    layer++;
    if (layer < 6) goto L29_740;
    goto L77;
L29_740:;
    if ((layerMask & lsl(1, layer)) == 0) goto L74;
    goto L2D;
L77:;
}

void CollisionMgr::visitShapes(sead::Vector3f* center, CollisionShapeDelegate* delegate, s32 attributeMask, f32 radius, f32 a5, s32 layerMask)
{
    sead::Vector3f extent;
    sead::Vector3f rangeMin;
    sead::Vector3f rangeMax;
    f32 z;
    f32 y;
    CollisionShape* shape;
    f32 x;
    s32 v23;
    s32 endNode;
    s32 cell;
    CollisionShapeSphere sphere;
    sphere.mPosition.x = center->x;
    sphere.mPosition.y = center->y;
    sphere.mPosition.z = center->z;
    sphere.mRadius = radius;
    if ((data_00709D50 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709D50) != 0) {
        sShapeCells.mPtrNum = 0;
        sShapeCells.mPtrNumMax = 0;
        data_0073463C = NULL;
        sShapeCells.setBuffer(0x64, (void*)sShapeCellBuffer);
    }
    extent.x = radius;
    extent.y = radius;
    extent.z = radius;
    rangeMin.setSub(*center, extent);
    rangeMax.setAdd(*center, extent);
    s32 layer = 0;
    do {
        if ((layerMask & lsl(1, layer)) != 0) {
            sShapeCells.mPtrNum = 0;
            collectCells(&rangeMin, &rangeMax, &sShapeCells, layer);
            s32 ptrNum2 = sShapeCells.mPtrNum;
            for (s32 i = 0; i < ptrNum2; i++) {
                shape = (CollisionShape*)sShapeCells.mPtrNum;
                CollisionShape* collisionShape = shape;
                s32 v5 = i;
                if ((u32)(s32)collisionShape > (u32)v5) shape = data_0073463C;
                if ((u32)(s32)collisionShape <= (u32)v5) {
                    endNode = 0;
                    cell = 0;
                } else {
                    endNode = field<s32>(shape, i * 4);
                    shape = data_0073463C;
                    cell = field<s32>(shape, i * 4);
                }
                s32 node = field<s32>(cell, 0x4);
                while (node != endNode) {
                    s32 body = field<s32>(node, 0x8);
                    shape = (CollisionShape*)field<u8>(body, 0x44);
                    if (shape) {
                        shape = (CollisionShape*)field<s32>(body, 0x18);
                        if (shape && (attributeMask & lsl(1, shape->mAttribute & 0x1F)) != 0) {
                            f32 x17 = sphere.mPosition.x;
                            if (shape->mMin.x <= x17 + radius) {
                                z = sphere.mPosition.z;
                                if (shape->mMin.z <= z + radius) {
                                    sead::Vector3f* vector3f = &shape->mMax;
                                    if (shape->mMax.x >= x17 - radius && vector3f->z >= z - radius) {
                                        y = sphere.mPosition.y;
                                        if (shape->mMin.y <= y + radius && y - radius <= vector3f->y) {
                                            sCheckedBody = (CollisionBody*)body;
                                            if (checkShapes(&sphere, shape, NULL)) vcall<void>(delegate, 0x0, field<s32>(body, 0x18), body + 32);
                                            shape = (CollisionShape*)&sCollisionMgr;
                                            shape->mPosition.y = 0.0f;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    node = field<s32>(node, 0x4);
                }
            }
            s32 activeListsOffset = mActiveListsOffset;
            s32 lists = (s32)((u8*)mActiveLists.mStartEnd.mNext + -activeListsOffset);
            s32 layerOffset = layer * 3;
            while (lists != (s32)((u8*)this + -mActiveListsOffset + 0xBF3C)) {
                s32 listsEndNode = lists + 0xB4;
                s32 v16 = layer;
                if ((u32)v16 < 6) {
                    shape = (CollisionShape*)layerOffset;
                    listsEndNode = listsEndNode + (layerOffset << 2);
                }
                s32 v17 = lists + 0xB4;
                if ((u32)v16 < 6) v17 = v17 + ((s32)shape << 2);
                s32 listsNode = field<s32>(v17, 0x4);
                while (listsNode != listsEndNode) {
                    s32 listsBody = field<s32>(listsNode, 0x8);
                    shape = (CollisionShape*)field<u8>(listsBody, 0x44);
                    if (shape) {
                        shape = (CollisionShape*)field<s32>(listsBody, 0x18);
                        if (shape && (attributeMask & lsl(1, shape->mAttribute & 0x1F)) != 0) {
                            f32 x26 = sphere.mPosition.x;
                            if (shape->mMin.x <= x26 + radius) {
                                f32 z2 = sphere.mPosition.z;
                                if (shape->mMin.z <= z2 + radius) {
                                    sead::Vector3f* vector3f2 = &shape->mMax;
                                    if (shape->mMax.x >= x26 - radius && vector3f2->z >= z2 - radius) {
                                        f32 y2 = sphere.mPosition.y;
                                        if (shape->mMin.y <= y2 + radius && y2 - radius <= vector3f2->y) {
                                            sCheckedBody = (CollisionBody*)listsBody;
                                            if (checkShapes(&sphere, shape, NULL)) vcall<void>(delegate, 0x0, field<s32>(listsBody, 0x18), listsBody + 32);
                                            shape = (CollisionShape*)&sCollisionMgr;
                                            shape->mPosition.y = 0.0f;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    listsNode = field<s32>(listsNode, 0x4);
                }
                lists = field<s32>(lists, activeListsOffset + 0x4) - activeListsOffset;
            }
        }
        v23 = layer + 1;
        layer++;
    } while (v23 < 6);
}
