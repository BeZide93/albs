#include "Collision/SweepQuery.hpp"

#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ReactionNames.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/KclResource.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/KclTriangle.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern bool sKclIsCaching;

bool KclShape::checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query)
{
    s32 bc4[42];
    s32 checkFunction;
    s32 checkAdjust;
    u16 nextPrism;
    f32 x;
    copy<8>((void*)((s32)bc4 + 0xC), query);
    copy<7>((void*)((s32)bc4 + 0x2C), &query->mStart);
    if (query->mUsesCachedPolygons && !mHasSeveralSweeps) {
        ((sead::Vector3f*)((s32)bc4 + 0x48))->setAdd(*query->mEnd, query->mOrigin);
        f32 toCenterX = mSweepCenter.x - field<f32>(bc4, 0x48);
        f32 toCenterY = mSweepCenter.y - field<f32>(bc4, 0x4C);
        f32 toCenterZ = mSweepCenter.z - field<f32>(bc4, 0x50);
        f32 maxDistance = mSweepRadius - query->mRadius;
        if (toCenterX * toCenterX + toCenterY * toCenterY + toCenterZ * toCenterZ > maxDistance * maxDistance) field<u8>(bc4, 0x34) = 0;
    }
    ((sead::Vector3f*)((s32)bc4 + 0x60))->setSub(*query->mStart, mPosition);
    ((sead::Vector3f*)bc4)->setSub(*query->mEnd, mPosition);
    ((sead::Vector3f*)((s32)bc4 + 0x60))->setAdd(*(sead::Vector3f*)((s32)bc4 + 0x60), query->mOrigin);
    ((sead::Vector3f*)bc4)->setAdd(*(sead::Vector3f*)bc4, query->mOrigin);
    ((sead::Vector3f*)((s32)bc4 + 0x6C))->setSub(mPosition, mPrevPosition);
    ((sead::Vector3f*)((s32)bc4 + 0x60))->setAdd(*(sead::Vector3f*)((s32)bc4 + 0x60), *(sead::Vector3f*)((s32)bc4 + 0x6C));
    field<s32>(bc4, 0x28) = (s32)bc4;
    field<s32>(bc4, 0x2C) = (s32)bc4 + 0x60;
    f32 radiusBits = query->mRadius;
    sKclSphereCenter.x = field<f32>(bc4, 0x0);
    sKclSphereCenter.y = field<f32>(bc4, 0x4);
    f32 centerZ = field<f32>(bc4, 0x8);
    sKclSphereRadius = radiusBits;
    sKclSphereCenter.z = centerZ;
    sKclIsHit = false;
    sKclIsTouched = false;
    sKclIsStopped = false;
    data_0073083C = 3.40282347e38f;
    sKclSphereQuery = (SphereSweepQuery*)((s32)bc4 + 0xC);
    sKclCorrection = correction;
    sKclModel = NULL;
    sKclThickness = sKclMinThickness;
    sKclMovement.setSub(*(sead::Vector3f*)field<s32>(bc4, 0x28), *(sead::Vector3f*)field<s32>(bc4, 0x2C));
    sKclMoveLength = field<f32>(bc4, 0x30);
    s32 start = field<s32>(bc4, 0x2C);
    f32 startX = field<f32>(start, 0x0);
    f32 startY = field<f32>(start, 0x4);
    sKclSphereStart.z = field<f32>(start, 0x8);
    sKclSphereStart.x = startX;
    sKclSphereStart.y = startY;
    mPrismList = NULL;
    if (field<u8>(bc4, 0x35) != 0) {
        checkFunction = data_00694750;
        checkAdjust = data_00694754;
    } else {
        checkFunction = data_00694758;
        checkAdjust = data_0069475C;
    }
    field<s32>(bc4, 0x54) = checkFunction;
    field<s32>(bc4, 0x58) = checkAdjust;
    field<s32>(bc4, 0x4C) = (s32)data_006F7BD8;
    field<s32>(bc4, 0x50) = (s32)this;
    if (field<u8>(bc4, 0x34) == 0) {
        f32 sphereRadius = sKclSphereRadius;
        if (!(sphereRadius > mData->mSphereRadius)) {
            visitPolygonsAt(&sKclSphereCenter, field<s32>(bc4, 0x20), (KclPolygonDelegate*)((s32)bc4 + 0x4C));
        } else {
            ((sead::Vector3f*)((s32)bc4 + 0x84))->setMul(sead::Vector3f::ones, sphereRadius);
            copy<3>((void*)((s32)bc4 + 0x78), (void*)((s32)bc4 + 0x84));
            ((sead::Vector3f*)((s32)bc4 + 0x9C))->setAdd(sKclSphereCenter, *(sead::Vector3f*)((s32)bc4 + 0x78));
            ((sead::Vector3f*)((s32)bc4 + 0x90))->setSub(sKclSphereCenter, *(sead::Vector3f*)((s32)bc4 + 0x78));
            visitPolygonsInBox((sead::Vector3f*)((s32)bc4 + 0x90), (sead::Vector3f*)((s32)bc4 + 0x9C), field<s32>(bc4, 0x20), (KclPolygonDelegate*)((s32)bc4 + 0x4C));
        }
    } else {
        sKclCodeMask = field<s32>(bc4, 0x20);
        u16* polygonCacheList = mPolygonCacheList;
        u16* entry = &polygonCacheList[1];
        if (polygonCacheList[1] != 0) {
            do {
                KclPrism* kclPrism = &mData->mPrisms[*entry];
                mPrism = kclPrism;
                u16 attribute = kclPrism->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                    s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind == 8) goto L96;
                    } else if (slitKind == 9) {
                        goto L96;
                    }
                    vcall<void>(((s32)bc4 + 0x4C), 0x0, (s32)this);
                }
            L96:;
                nextPrism = entry[1];
                entry = &entry[1];
            } while (nextPrism != 0);
        }
    }
    return sKclIsHit;
}

bool KclShape::cachePolygons(SphereSweepQuery* queries, s32 queryNum)
{
    sead::Vector3f center;
    sKclIsCaching = true;
    mPolygonCacheEnd = &mPolygonCache[0];
    if (queryNum == 1) {
        mHasSeveralSweeps = false;
        f32 length = func_00115C54(&center, queries->mEnd, &queries->mOrigin);
        mSweepCenter = center;
        mSweepRadius = queries->mRadius;
        checkSphere(NULL, queries);
    } else {
        mHasSeveralSweeps = true;
        for (s32 i = 0; queryNum > i; i++) {
            checkSphere(NULL, &queries[i]);
        }
    }
    sKclIsCaching = false;
    *mPolygonCacheEnd = 0;
    s32 hasPolygons = mPolygonCache[0];
    if (hasPolygons != 0) hasPolygons = 1;
    return hasPolygons;
}

// Only the triangles that KclShape::cachePolygons collected before.
bool KclShape::visitCachedPolygons(KclPolygonDelegate* delegate, s32 codeMask)
{
    u16 nextPrism;
    sKclIsHit = false;
    sKclIsTouched = false;
    sKclIsStopped = false;
    data_0073083C = 3.40282347e38f;
    sKclCodeMask = codeMask;
    u16* polygonCacheList = mPolygonCacheList;
    u16* entry = &polygonCacheList[1];
    if (polygonCacheList[1] != 0) {
        do {
            KclPrism* kclPrism = &mData->mPrisms[*entry];
            mPrism = kclPrism;
            u16 attribute = kclPrism->mAttribute;
            if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                if ((u8)sIsSlitOn == 0) {
                    if (slitKind == 8) goto L2A;
                } else if (slitKind == 9) {
                    goto L2A;
                }
                delegate->invoke(this);
            }
        L2A:;
            nextPrism = entry[1];
            entry = &entry[1];
        } while (nextPrism != 0);
    }
    return sKclIsHit;
}

// The triangles near a point: a single cell of the octree.
void KclShape::visitPolygonsAt(sead::Vector3f* position, s32 codeMask, KclPolygonDelegate* delegate)
{
    sead::Vector3f corner2;
    sead::Vector3f fromCorner;
    sead::Vector3f corner;
    sead::Vector3f fromCorner2;
    u16 newPrism2;
    f32 x;
    u16 nextPrism;
    s32 cell;
    sKclCodeMask = codeMask;
    KclData* data = mData;
    s32 gridX = toInt(position->x - data->mMin.x);
    if ((data->mMaskX & gridX) == 0) {
        s32 gridY = toInt(position->y - data->mMin.y);
        if ((data->mMaskY & gridY) == 0) {
            s32 gridZ = toInt(position->z - data->mMin.z);
            if ((data->mMaskZ & gridZ) == 0) {
                s32* blocks = data->mBlocks;
                s32 blockShift = data->mBlockShift;
                s32 cellOffset = (lsl(lsr(gridZ, blockShift), data->mLayerShift) | lsl(lsr(gridY, blockShift), data->mRowShift) | lsr(gridX, blockShift)) << 2;
                for (;;) {
                    cell = field<s32>(blocks, cellOffset);
                    if (cell < 0) break;
                    blockShift--;
                    blocks = (s32*)((u8*)blocks + cell);
                    cellOffset = ((u32)(lsr(gridZ, blockShift) << 0x1F) >> 0x1D | (lsr(gridY, blockShift) & 1) << 1 | lsr(gridX, blockShift) & 1) << 2;
                }
                s32 prismList = (s32)((u8*)blocks + (cell & 0x7FFFFFFF));
                mPrismList = (u16*)prismList;
                if (!sKclIsCaching) {
                    s32 entry = prismList + 2;
                    if (field<u16>(prismList, 0x2) != 0) {
                        do {
                            KclPrism* kclPrism = &mData->mPrisms[field<u16>(entry, 0x0)];
                            mPrism = kclPrism;
                            u16 attribute = kclPrism->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                                s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind == 8) goto L182;
                                } else if (slitKind == 9) {
                                    goto L182;
                                }
                                delegate->invoke(this);
                            }
                        L182:;
                            nextPrism = field<u16>(entry, 0x2);
                            entry += 2;
                        } while (nextPrism != 0);
                    }
                } else {
                    f32 radius = sKclSphereRadius;
                    if (!mHasSeveralSweeps) {
                        u16 prismNumber = field<u16>(prismList, 0x2);
                        s32 entry2 = prismList + 2;
                        while (prismNumber != 0) {
                            KclData* data2 = mData;
                            KclPrism* kclPrism2 = &data2->mPrisms[(u16)prismNumber];
                            mPrism = kclPrism2;
                            u16 attribute2 = kclPrism2->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute2 & 0x1F)) != 0) {
                                s32 slitKind2 = (u32)(attribute2 & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind2 == 8) goto L15F;
                                } else if (slitKind2 == 9) {
                                    goto L15F;
                                }
                                u16 positionIndex = kclPrism2->mPositionIndex;
                                sead::Vector3f* prismPosition = &data2->mPositions[positionIndex];
                                corner.x = prismPosition->x;
                                corner.y = prismPosition->y;
                                corner.z = prismPosition->z;
                                fromCorner.setSub(sKclSphereCenter, corner);
                                f32 fromCornerX = fromCorner.x;
                                f32 fromCornerY = fromCorner.y;
                                f32 fromCornerZ = fromCorner.z;
                                sead::Vector3f* normals = data2->mNormals;
                                u16 edgeNormalIndexA = kclPrism2->mEdgeNormalIndexA;
                                sead::Vector3f* edgeNormalA = &normals[edgeNormalIndexA];
                                if (!(fromCornerX * edgeNormalA->x + fromCornerY * edgeNormalA->y + fromCornerZ * edgeNormalA->z > radius)) {
                                    u16 edgeNormalIndexB = kclPrism2->mEdgeNormalIndexB;
                                    sead::Vector3f* edgeNormalB = &normals[edgeNormalIndexB];
                                    if (!(fromCornerX * edgeNormalB->x + fromCornerY * edgeNormalB->y + fromCornerZ * edgeNormalB->z > radius)) {
                                        u16 edgeNormalIndexC = kclPrism2->mEdgeNormalIndexC;
                                        sead::Vector3f* edgeNormalC = &normals[edgeNormalIndexC];
                                        if (!(fromCornerX * edgeNormalC->x + fromCornerY * edgeNormalC->y + fromCornerZ * edgeNormalC->z > kclPrism2->mHeight + radius)) {
                                            u16 normalIndex = kclPrism2->mNormalIndex;
                                            sead::Vector3f* normal = &normals[normalIndex];
                                            f32 depth = -(fromCornerZ * normal->z + (fromCornerX * normal->x + fromCornerY * normal->y));
                                            if (!(depth < -radius) && !(depth > radius) && bits(depth) != (s32)(s32)0xFF7FFFFF) {
                                                u16* polygonCacheEnd = mPolygonCacheEnd;
                                                u16 newPrism = field<u16>(entry2, 0x0);
                                                mPolygonCacheEnd = &polygonCacheEnd[1];
                                                *polygonCacheEnd = newPrism;
                                                if ((u32)mPolygonCacheEnd >= (u32)&mPolygonCacheEnd) {
                                                    mPolygonCacheEnd = &mPolygonCacheEnd[-1];
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        L15F:;
                            prismNumber = field<u16>(entry2, 0x2);
                            entry2 += 2;
                        }
                    } else {
                        u16 prismNumber2 = field<u16>(prismList, 0x2);
                        s32 entry3 = prismList + 2;
                        while (prismNumber2 != 0) {
                            KclData* data3 = mData;
                            KclPrism* kclPrism3 = &data3->mPrisms[(u16)prismNumber2];
                            mPrism = kclPrism3;
                            u16 attribute3 = kclPrism3->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute3 & 0x1F)) != 0) {
                                s32 slitKind3 = (u32)(attribute3 & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind3 == 8) goto LD2;
                                } else if (slitKind3 == 9) {
                                    goto LD2;
                                }
                                u16 positionIndex2 = kclPrism3->mPositionIndex;
                                sead::Vector3f* prismPosition2 = &data3->mPositions[positionIndex2];
                                corner2.x = prismPosition2->x;
                                corner2.y = prismPosition2->y;
                                corner2.z = prismPosition2->z;
                                fromCorner2.setSub(sKclSphereCenter, corner2);
                                f32 fromCornerX2 = fromCorner2.x;
                                f32 fromCornerY2 = fromCorner2.y;
                                f32 fromCornerZ2 = fromCorner2.z;
                                u16 edgeNormalIndexA2 = kclPrism3->mEdgeNormalIndexA;
                                sead::Vector3f* normals2 = data3->mNormals;
                                sead::Vector3f* edgeNormalA2 = &normals2[edgeNormalIndexA2];
                                if (!(fromCornerX2 * edgeNormalA2->x + fromCornerY2 * edgeNormalA2->y + fromCornerZ2 * edgeNormalA2->z > radius)) {
                                    u16 edgeNormalIndexB2 = kclPrism3->mEdgeNormalIndexB;
                                    sead::Vector3f* edgeNormalB2 = &normals2[edgeNormalIndexB2];
                                    if (!(fromCornerX2 * edgeNormalB2->x + fromCornerY2 * edgeNormalB2->y + fromCornerZ2 * edgeNormalB2->z > radius)) {
                                        u16 edgeNormalIndexC2 = kclPrism3->mEdgeNormalIndexC;
                                        sead::Vector3f* edgeNormalC2 = &normals2[edgeNormalIndexC2];
                                        if (!(fromCornerX2 * edgeNormalC2->x + fromCornerY2 * edgeNormalC2->y + fromCornerZ2 * edgeNormalC2->z > kclPrism3->mHeight + radius)) {
                                            u16 normalIndex2 = kclPrism3->mNormalIndex;
                                            sead::Vector3f* normal2 = &normals2[normalIndex2];
                                            f32 depth2 = -(fromCornerZ2 * normal2->z + (fromCornerX2 * normal2->x + fromCornerY2 * normal2->y));
                                            if (!(depth2 < -radius) && !(depth2 > radius) && bits(depth2) != (s32)(s32)0xFF7FFFFF) {
                                                u16* polygonCacheEnd2 = mPolygonCacheEnd;
                                                u16* cached = &mPolygonCacheList[1];
                                                if (cached != polygonCacheEnd2) {
                                                    u16 number = field<u16>(entry3, 0x0);
                                                    do {
                                                        if (number == *cached) goto LCA;
                                                        cached = &cached[1];
                                                    } while (cached != polygonCacheEnd2);
                                                }
                                                newPrism2 = field<u16>(entry3, 0x0);
                                                mPolygonCacheEnd = &polygonCacheEnd2[1];
                                                *polygonCacheEnd2 = newPrism2;
                                            LCA:;
                                                u16* polygonCacheEnd3 = mPolygonCacheEnd;
                                                if ((u32)polygonCacheEnd3 >= (u32)&mPolygonCacheEnd) {
                                                    mPolygonCacheEnd = &polygonCacheEnd3[-1];
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        LD2:;
                            prismNumber2 = field<u16>(entry3, 0x2);
                            entry3 += 2;
                        }
                    }
                }
            }
        }
    }
}

void KclShape::visitPolygonsInBox(sead::Vector3f* min, sead::Vector3f* max, s32 codeMask, KclPolygonDelegate* delegate)
{
    sead::Vector3f fromCorner4;
    sead::Vector3f fromCorner3;
    sead::Vector3f corner4;
    sead::Vector3f fromCorner2;
    sead::Vector3f corner2;
    sead::Vector3f fromCorner;
    sead::Vector3f corner3;
    sead::Vector3f corner;
    u16** cacheEnd2;
    u16 newPrism2;
    u16* polygonCacheEnd3;
    u16* newCacheEnd;
    u16** cacheEnd;
    u16 newPrism4;
    sKclCodeMask = codeMask;
    KclData* data = mData;
    f32 originX = data->mMin.x;
    f32 y = data->mMin.y;
    f32 originZ = data->mMin.z;
    f32 maxOffsetX = max->x - originX;
    s32 gridEndX = ~data->mMaskX;
    s32 minX = toInt(min->x - originX);
    f32 minOffsetY = min->y - y;
    if (minX < 0) minX = 0;
    s32 minY = toInt(minOffsetY);
    f32 minOffsetZ = min->z - originZ;
    if (minY < 0) minY = 0;
    s32 minZ = toInt(minOffsetZ);
    if (minZ < 0) minZ = 0;
    s32 maxX = toInt(maxOffsetX + 1.0f);
    f32 maxOffsetY = max->y - y;
    if (gridEndX < maxX) maxX = gridEndX;
    s32 gridEndY = ~data->mMaskY;
    s32 maxY = toInt(maxOffsetY + 1.0f);
    f32 maxOffsetZ = max->z - originZ;
    if (gridEndY < maxY) maxY = gridEndY;
    s32 gridEndZ = ~data->mMaskZ;
    s32 maxZ = toInt(maxOffsetZ + 1.0f);
    if (gridEndZ < maxZ) maxZ = gridEndZ;
    if (minX >= maxX || minY >= maxY || minZ >= maxZ) return;
    s32 blockShift = data->mBlockShift;
    s32* blocks = data->mBlocks;
    s32 firstBlockY = lsr(minY, blockShift);
    s32 lastBlockY = lsr(maxY, blockShift);
    s32 firstBlockZ = lsr(minZ, blockShift);
    s32 lastBlockX = lsr(maxX, blockShift);
    s32 lastBlockZ = lsr(maxZ, blockShift);
    s32 blockX = lsr(minX, blockShift);
    s32 firstMinX = lsl(minX, 0x1F - blockShift);
    s32 firstMinY = lsl(minY, 0x1F - blockShift);
    s32 firstMinZ = lsl(minZ, 0x1F - blockShift);
    s32 lastMaxX = lsl(maxX, 0x1F - blockShift);
    s32 lastMaxZ = lsl(maxZ, 0x1F - blockShift);
    s32 lastMaxY = lsl(maxY, 0x1F - blockShift);
    s32 firstBlockX = blockX;
    while ((u32)blockX <= (u32)lastBlockX) {
        s32 blockY = firstBlockY;
        while ((u32)blockY <= (u32)lastBlockY) {
            s32 blockZ = firstBlockZ;
            while ((u32)blockZ <= (u32)lastBlockZ) {
                KclData* data2 = mData;
                s32 cellMinX = blockX == firstBlockX ? firstMinX : 0;
                s32 cellMinY = blockY == firstBlockY ? firstMinY : 0;
                s32 cellMinZ = blockZ == firstBlockZ ? firstMinZ : 0;
                s32 cellMaxX = blockX == lastBlockX ? lastMaxX : -1;
                s32 cellMaxY = blockY == lastBlockY ? lastMaxY : -1;
                s32 cellOffset = (lsl(blockZ, data2->mLayerShift) | lsl(blockY, data2->mRowShift) | blockX) << 2;
                s32 cellMaxZ = blockZ == lastBlockZ ? lastMaxZ : -1;
                if ((cellMinX | cellMinY | cellMinZ) == 0 && (cellMaxX & cellMaxY & cellMaxZ) == -1) {
                    s32 cell = field<s32>(blocks, cellOffset);
                    if ((cell & (s32)0x80000000) == 0) {
                        visitCell((s32)((u8*)blocks + cell), 0, delegate);
                        visitCell((s32)((u8*)blocks + cell), 4, delegate);
                        visitCell((s32)((u8*)blocks + cell), 8, delegate);
                        visitCell((s32)((u8*)blocks + cell), 0xC, delegate);
                        visitCell((s32)((u8*)blocks + cell), 16, delegate);
                        visitCell((s32)((u8*)blocks + cell), 0x14, delegate);
                        visitCell((s32)((u8*)blocks + cell), 0x18, delegate);
                        visitCell((s32)((u8*)blocks + cell), 0x1C, delegate);
                        goto L4AC;
                    }
                    s32 prismList = (s32)((u8*)blocks + (cell & 0x7FFFFFFF));
                    if (!sKclIsCaching) {
                        if (sKclIsStopped) goto L4AC;
                        u16 prismNumber = field<u16>(prismList, 0x2);
                        s32 entry = prismList + 2;
                        if (prismNumber == 0) goto L4AC;
                        for (;;) {
                            KclData* data3 = mData;
                            KclPrism* kclPrism = &data3->mPrisms[(u16)prismNumber];
                            mPrism = kclPrism;
                            u16 attribute = kclPrism->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                                s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind == 8) goto L255;
                                } else if (slitKind == 9) {
                                    goto L255;
                                }
                                KclResource* resource = mResource;
                                s32 prismIndex = (s32)((u8*)kclPrism + -(s32)data3->mPrisms) >> 4;
                                sead::ListNode* node = (u32)resource->mPrismNodeNum > (u32)prismIndex ? &resource->mPrismNodes[prismIndex] : resource->mPrismNodes;
                                if (!node->mNext && !node->mPrev) {
                                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node + mVisitedPrisms.mOffset));
                                    mVisitedPrisms.mCount++;
                                    delegate->invoke(this);
                                    if (sKclIsStopped) goto L4AC;
                                }
                            }
                        L255:;
                            prismNumber = field<u16>(entry, 0x2);
                            entry += 2;
                            if (prismNumber == 0) goto L4AC;
                        }
                    }
                    u16 firstPrism = field<u16>(prismList, 0x2);
                    s32 entry2 = prismList + 2;
                    if (!mHasSeveralSweeps) {
                        f32 radius = sKclSphereRadius;
                        if (firstPrism == 0) goto L4AC;
                        for (;;) {
                            KclData* data4 = mData;
                            KclPrism* kclPrism2 = &data4->mPrisms[field<u16>(entry2, 0x0)];
                            mPrism = kclPrism2;
                            u16 attribute2 = kclPrism2->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute2 & 0x1F)) != 0) {
                                s32 slitKind2 = (u32)(attribute2 & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind2 == 8) goto L226;
                                } else if (slitKind2 == 9) {
                                    goto L226;
                                }
                                KclResource* resource2 = mResource;
                                s32 prismIndex2 = (s32)((u8*)kclPrism2 + -(s32)data4->mPrisms) >> 4;
                                sead::ListNode* node2 = (u32)resource2->mPrismNodeNum > (u32)prismIndex2 ? &resource2->mPrismNodes[prismIndex2] : resource2->mPrismNodes;
                                if (!node2->mNext && !node2->mPrev) {
                                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node2 + mVisitedPrisms.mOffset));
                                    mVisitedPrisms.mCount++;
                                    KclData* kclData = mData;
                                    KclPrism* kclPrism3 = mPrism;
                                    u16 positionIndex = kclPrism3->mPositionIndex;
                                    sead::Vector3f* prismPosition = &kclData->mPositions[positionIndex];
                                    corner.x = prismPosition->x;
                                    corner.y = prismPosition->y;
                                    corner.z = prismPosition->z;
                                    fromCorner.setSub(sKclSphereCenter, corner);
                                    f32 fromCornerX = fromCorner.x;
                                    f32 fromCornerY = fromCorner.y;
                                    f32 fromCornerZ = fromCorner.z;
                                    u16 edgeNormalIndexA = kclPrism3->mEdgeNormalIndexA;
                                    sead::Vector3f* normals = kclData->mNormals;
                                    sead::Vector3f* edgeNormalA = &normals[edgeNormalIndexA];
                                    if (!(fromCornerX * edgeNormalA->x + fromCornerY * edgeNormalA->y + fromCornerZ * edgeNormalA->z > radius)) {
                                        u16 edgeNormalIndexB = kclPrism3->mEdgeNormalIndexB;
                                        sead::Vector3f* edgeNormalB = &normals[edgeNormalIndexB];
                                        if (!(fromCornerX * edgeNormalB->x + fromCornerY * edgeNormalB->y + fromCornerZ * edgeNormalB->z > radius)) {
                                            u16 edgeNormalIndexC = kclPrism3->mEdgeNormalIndexC;
                                            sead::Vector3f* edgeNormalC = &normals[edgeNormalIndexC];
                                            if (!(fromCornerX * edgeNormalC->x + fromCornerY * edgeNormalC->y + fromCornerZ * edgeNormalC->z > kclPrism3->mHeight + radius)) {
                                                u16 normalIndex = kclPrism3->mNormalIndex;
                                                sead::Vector3f* normal = &normals[normalIndex];
                                                f32 depth = -(fromCornerZ * normal->z + (fromCornerX * normal->x + fromCornerY * normal->y));
                                                if (!(depth < -radius) && !(depth > radius) && bits(depth) + 0x800001 != 0) {
                                                    u16* polygonCacheEnd = mPolygonCacheEnd;
                                                    u16 newPrism = field<u16>(entry2, 0x0);
                                                    mPolygonCacheEnd = &polygonCacheEnd[1];
                                                    *polygonCacheEnd = newPrism;
                                                    if ((u32)mPolygonCacheEnd >= (u32)&mPolygonCacheEnd) break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        L226:;
                            u16 nextPrism = field<u16>(entry2, 0x2);
                            entry2 += 2;
                            if (nextPrism == 0) goto L4AC;
                        }
                        newCacheEnd = &mPolygonCacheEnd[-1];
                        cacheEnd = &mPolygonCacheEnd;
                        goto L224;
                    }
                    f32 radius2 = sKclSphereRadius;
                    if (firstPrism == 0) goto L4AC;
                    cacheEnd2 = &mPolygonCacheEnd;
                    for (;;) {
                        KclData* data5 = mData;
                        KclPrism* kclPrism4 = &data5->mPrisms[field<u16>(entry2, 0x0)];
                        mPrism = kclPrism4;
                        u16 attribute3 = kclPrism4->mAttribute;
                        if ((sKclCodeMask & lsl(1, attribute3 & 0x1F)) != 0) {
                            s32 slitKind3 = (u32)(attribute3 & 0xB000) >> 0xC;
                            if ((u8)sIsSlitOn == 0) {
                                if (slitKind3 == 8) goto L185;
                            } else if (slitKind3 == 9) {
                                goto L185;
                            }
                            KclResource* resource3 = mResource;
                            s32 prismIndex3 = (s32)((u8*)kclPrism4 + -(s32)data5->mPrisms) >> 4;
                            sead::ListNode* node3 = (u32)resource3->mPrismNodeNum > (u32)prismIndex3 ? &resource3->mPrismNodes[prismIndex3] : resource3->mPrismNodes;
                            if (!node3->mNext && !node3->mPrev) {
                                mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node3 + mVisitedPrisms.mOffset));
                                mVisitedPrisms.mCount++;
                                KclData* kclData2 = mData;
                                KclPrism* kclPrism5 = mPrism;
                                u16 positionIndex2 = kclPrism5->mPositionIndex;
                                sead::Vector3f* prismPosition2 = &kclData2->mPositions[positionIndex2];
                                corner2.x = prismPosition2->x;
                                corner2.y = prismPosition2->y;
                                corner2.z = prismPosition2->z;
                                fromCorner2.setSub(sKclSphereCenter, corner2);
                                f32 fromCornerX2 = fromCorner2.x;
                                f32 fromCornerY2 = fromCorner2.y;
                                f32 fromCornerZ2 = fromCorner2.z;
                                u16 edgeNormalIndexA2 = kclPrism5->mEdgeNormalIndexA;
                                sead::Vector3f* normals2 = kclData2->mNormals;
                                sead::Vector3f* edgeNormalA2 = &normals2[edgeNormalIndexA2];
                                if (!(fromCornerX2 * edgeNormalA2->x + fromCornerY2 * edgeNormalA2->y + fromCornerZ2 * edgeNormalA2->z > radius2)) {
                                    u16 edgeNormalIndexB2 = kclPrism5->mEdgeNormalIndexB;
                                    sead::Vector3f* edgeNormalB2 = &normals2[edgeNormalIndexB2];
                                    if (!(fromCornerX2 * edgeNormalB2->x + fromCornerY2 * edgeNormalB2->y + fromCornerZ2 * edgeNormalB2->z > radius2)) {
                                        u16 edgeNormalIndexC2 = kclPrism5->mEdgeNormalIndexC;
                                        sead::Vector3f* edgeNormalC2 = &normals2[edgeNormalIndexC2];
                                        if (!(fromCornerX2 * edgeNormalC2->x + fromCornerY2 * edgeNormalC2->y + fromCornerZ2 * edgeNormalC2->z > kclPrism5->mHeight + radius2)) {
                                            u16 normalIndex2 = kclPrism5->mNormalIndex;
                                            sead::Vector3f* normal2 = &normals2[normalIndex2];
                                            f32 depth2 = -(fromCornerZ2 * normal2->z + (fromCornerX2 * normal2->x + fromCornerY2 * normal2->y));
                                            if (!(depth2 < -radius2) && !(depth2 > radius2) && bits(depth2) + 0x800001 != 0) {
                                                u16* polygonCacheEnd2 = mPolygonCacheEnd;
                                                u16* cached = &mPolygonCacheList[1];
                                                if (cached != polygonCacheEnd2) {
                                                    u16 number = field<u16>(entry2, 0x0);
                                                    do {
                                                        if (number == *cached) goto L181;
                                                        cached = &cached[1];
                                                    } while (cached != polygonCacheEnd2);
                                                }
                                                newPrism2 = field<u16>(entry2, 0x0);
                                                *cacheEnd2 = &polygonCacheEnd2[1];
                                                *polygonCacheEnd2 = newPrism2;
                                            L181:;
                                                polygonCacheEnd3 = mPolygonCacheEnd;
                                                if ((u32)polygonCacheEnd3 >= (u32)cacheEnd2) break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    L185:;
                        u16 nextPrism2 = field<u16>(entry2, 0x2);
                        entry2 += 2;
                        if (nextPrism2 == 0) goto L4AC;
                    }
                } else {
                    if (cellMinX == -1 || cellMinY == -1 || cellMinZ == -1 || cellMaxX == 0 || cellMaxY == 0 || cellMaxZ == 0) goto L4AC;
                    s32 cell2 = field<s32>(blocks, cellOffset);
                    if ((cell2 & (s32)0x80000000) == 0) {
                        s32 v68 = cellMinX << 1;
                        s32 v69 = (s32)((u8*)blocks + cell2);
                        s32 v70 = v68 & (s32)0x80000000;
                        s32 children = v69;
                        if (v70 == 0) v69 = v68;
                        s32 doubledMinY = cellMinY << 1;
                        if (v70 != 0) {
                            v69 = -1;
                        } else {
                            v68 = 0;
                        }
                        s32 lowMinX = v69;
                        s32 v74 = doubledMinY & (s32)0x80000000;
                        s32 v75 = v74;
                        if (v75 == 0) v74 = doubledMinY;
                        s32 doubledMinZ = cellMinZ << 1;
                        if (v75 != 0) {
                            v74 = -1;
                        } else {
                            doubledMinY = 0;
                        }
                        s32 lowMinY = v74;
                        s32 v78 = doubledMinZ & (s32)0x80000000;
                        s32 v79 = v78;
                        if (v79 == 0) v78 = doubledMinZ;
                        s32 doubledMaxX = cellMaxX << 1;
                        if (v79 != 0) {
                            v78 = -1;
                        } else {
                            doubledMinZ = 0;
                        }
                        s32 lowMinZ = v78;
                        s32 v82 = doubledMaxX & (s32)0x80000000;
                        s32 highMinX = v68;
                        s32 lowMaxY = cellMaxY << 1;
                        if (v82 != 0) {
                            v82 = doubledMaxX;
                            doubledMaxX = -1;
                        }
                        s32 highMaxX = v82;
                        s32 v86 = lowMaxY & (s32)0x80000000;
                        s32 v87 = v86;
                        if (v87 != 0) v86 = lowMaxY;
                        s32 lowMaxZ = cellMaxZ << 1;
                        s32 highMaxY = v86;
                        if (v87 != 0) lowMaxY = -1;
                        s32 v90 = lowMaxZ & (s32)0x80000000;
                        s32 v91 = v90;
                        if (v91 != 0) v90 = lowMaxZ;
                        s32 lowMaxX = doubledMaxX;
                        s32 highMaxZ = v90;
                        s32 highMinY = doubledMinY;
                        s32 highMinZ = doubledMinZ;
                        if (v91 != 0) lowMaxZ = -1;
                        visitCellPartly(children, 0, delegate, lowMinX, lowMinY, lowMinZ, lowMaxX, lowMaxY, lowMaxZ);
                        visitCellPartly(children, 4, delegate, highMinX, lowMinY, lowMinZ, highMaxX, lowMaxY, lowMaxZ);
                        visitCellPartly(children, 8, delegate, lowMinX, highMinY, lowMinZ, lowMaxX, highMaxY, lowMaxZ);
                        visitCellPartly(children, 0xC, delegate, highMinX, highMinY, lowMinZ, highMaxX, highMaxY, lowMaxZ);
                        visitCellPartly(children, 16, delegate, lowMinX, lowMinY, highMinZ, lowMaxX, lowMaxY, highMaxZ);
                        visitCellPartly(children, 0x14, delegate, highMinX, lowMinY, highMinZ, highMaxX, lowMaxY, highMaxZ);
                        visitCellPartly(children, 0x18, delegate, lowMinX, highMinY, highMinZ, lowMaxX, highMaxY, highMaxZ);
                        visitCellPartly(children, 0x1C, delegate, highMinX, highMinY, highMinZ, highMaxX, highMaxY, highMaxZ);
                        goto L4AC;
                    }
                    s32 prismList2 = (s32)((u8*)blocks + (cell2 & 0x7FFFFFFF));
                    if (!sKclIsCaching) {
                        if (sKclIsStopped) goto L4AC;
                        u16 prismNumber2 = field<u16>(prismList2, 0x2);
                        s32 entry3 = prismList2 + 2;
                        if (prismNumber2 == 0) goto L4AC;
                        for (;;) {
                            KclData* data6 = mData;
                            KclPrism* kclPrism6 = &data6->mPrisms[(u16)prismNumber2];
                            mPrism = kclPrism6;
                            u16 attribute4 = kclPrism6->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute4 & 0x1F)) != 0) {
                                s32 slitKind4 = (u32)(attribute4 & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind4 == 8) goto L3F9;
                                } else if (slitKind4 == 9) {
                                    goto L3F9;
                                }
                                KclResource* resource4 = mResource;
                                s32 prismIndex4 = (s32)((u8*)kclPrism6 + -(s32)data6->mPrisms) >> 4;
                                sead::ListNode* prismNodes = resource4->mPrismNodes;
                                if ((u32)resource4->mPrismNodeNum > (u32)prismIndex4) prismNodes = &prismNodes[prismIndex4];
                                if (!prismNodes->mNext && !prismNodes->mPrev) {
                                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)prismNodes + mVisitedPrisms.mOffset));
                                    mVisitedPrisms.mCount++;
                                    delegate->invoke(this);
                                    if (sKclIsStopped) goto L4AC;
                                }
                            }
                        L3F9:;
                            prismNumber2 = field<u16>(entry3, 0x2);
                            entry3 += 2;
                            if (prismNumber2 == 0) goto L4AC;
                        }
                    }
                    if (!mHasSeveralSweeps) {
                        s32 entry4 = prismList2 + 2;
                        f32 radius3 = sKclSphereRadius;
                        if (field<u16>(prismList2, 0x2) == 0) goto L4AC;
                        for (;;) {
                            KclData* data7 = mData;
                            KclPrism* kclPrism7 = &data7->mPrisms[field<u16>(entry4, 0x0)];
                            mPrism = kclPrism7;
                            u16 attribute5 = kclPrism7->mAttribute;
                            if ((sKclCodeMask & lsl(1, attribute5 & 0x1F)) != 0) {
                                s32 slitKind5 = (u32)(attribute5 & 0xB000) >> 0xC;
                                if ((u8)sIsSlitOn == 0) {
                                    if (slitKind5 == 8) goto L3CA;
                                } else if (slitKind5 == 9) {
                                    goto L3CA;
                                }
                                KclResource* resource5 = mResource;
                                s32 prismIndex5 = (s32)((u8*)kclPrism7 + -(s32)data7->mPrisms) >> 4;
                                sead::ListNode* node4 = (u32)resource5->mPrismNodeNum > (u32)prismIndex5 ? &resource5->mPrismNodes[prismIndex5] : resource5->mPrismNodes;
                                if (!node4->mNext && !node4->mPrev) {
                                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node4 + mVisitedPrisms.mOffset));
                                    mVisitedPrisms.mCount++;
                                    KclData* kclData3 = mData;
                                    KclPrism* kclPrism8 = mPrism;
                                    u16 positionIndex3 = kclPrism8->mPositionIndex;
                                    sead::Vector3f* prismPosition3 = &kclData3->mPositions[positionIndex3];
                                    corner3.x = prismPosition3->x;
                                    corner3.y = prismPosition3->y;
                                    corner3.z = prismPosition3->z;
                                    fromCorner3.setSub(sKclSphereCenter, corner3);
                                    f32 fromCornerX3 = fromCorner3.x;
                                    f32 fromCornerY3 = fromCorner3.y;
                                    f32 fromCornerZ3 = fromCorner3.z;
                                    u16 edgeNormalIndexA3 = kclPrism8->mEdgeNormalIndexA;
                                    sead::Vector3f* normals3 = kclData3->mNormals;
                                    sead::Vector3f* edgeNormalA3 = &normals3[edgeNormalIndexA3];
                                    if (!(fromCornerX3 * edgeNormalA3->x + fromCornerY3 * edgeNormalA3->y + fromCornerZ3 * edgeNormalA3->z > radius3)) {
                                        u16 edgeNormalIndexB3 = kclPrism8->mEdgeNormalIndexB;
                                        sead::Vector3f* edgeNormalB3 = &normals3[edgeNormalIndexB3];
                                        if (!(fromCornerX3 * edgeNormalB3->x + fromCornerY3 * edgeNormalB3->y + fromCornerZ3 * edgeNormalB3->z > radius3)) {
                                            u16 edgeNormalIndexC3 = kclPrism8->mEdgeNormalIndexC;
                                            sead::Vector3f* edgeNormalC3 = &normals3[edgeNormalIndexC3];
                                            if (!(fromCornerX3 * edgeNormalC3->x + fromCornerY3 * edgeNormalC3->y + fromCornerZ3 * edgeNormalC3->z > kclPrism8->mHeight + radius3)) {
                                                u16 normalIndex3 = kclPrism8->mNormalIndex;
                                                sead::Vector3f* normal3 = &normals3[normalIndex3];
                                                f32 depth3 = -(fromCornerZ3 * normal3->z + (fromCornerX3 * normal3->x + fromCornerY3 * normal3->y));
                                                if (!(depth3 < -radius3) && !(depth3 > radius3) && bits(depth3) + 0x800001 != 0) {
                                                    u16* polygonCacheEnd4 = mPolygonCacheEnd;
                                                    u16 newPrism3 = field<u16>(entry4, 0x0);
                                                    mPolygonCacheEnd = &polygonCacheEnd4[1];
                                                    *polygonCacheEnd4 = newPrism3;
                                                    if ((u32)mPolygonCacheEnd >= (u32)&mPolygonCacheEnd) break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        L3CA:;
                            u16 nextPrism3 = field<u16>(entry4, 0x2);
                            entry4 += 2;
                            if (nextPrism3 == 0) goto L4AC;
                        }
                        newCacheEnd = &mPolygonCacheEnd[-1];
                        cacheEnd = &mPolygonCacheEnd;
                        goto L224;
                    }
                    s32 entry5 = prismList2 + 2;
                    f32 radius4 = sKclSphereRadius;
                    if (field<u16>(prismList2, 0x2) == 0) goto L4AC;
                    cacheEnd2 = &mPolygonCacheEnd;
                    for (;;) {
                        KclData* data8 = mData;
                        KclPrism* kclPrism9 = &data8->mPrisms[field<u16>(entry5, 0x0)];
                        mPrism = kclPrism9;
                        u16 attribute6 = kclPrism9->mAttribute;
                        if ((sKclCodeMask & lsl(1, attribute6 & 0x1F)) != 0) {
                            s32 slitKind6 = (u32)(attribute6 & 0xB000) >> 0xC;
                            if ((u8)sIsSlitOn == 0) {
                                if (slitKind6 == 8) goto L324;
                            } else if (slitKind6 == 9) {
                                goto L324;
                            }
                            KclResource* resource6 = mResource;
                            s32 prismIndex6 = (s32)((u8*)kclPrism9 + -(s32)data8->mPrisms) >> 4;
                            sead::ListNode* node5 = (u32)resource6->mPrismNodeNum > (u32)prismIndex6 ? &resource6->mPrismNodes[prismIndex6] : resource6->mPrismNodes;
                            if (!node5->mNext && !node5->mPrev) {
                                mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node5 + mVisitedPrisms.mOffset));
                                mVisitedPrisms.mCount++;
                                KclData* kclData4 = mData;
                                KclPrism* kclPrism10 = mPrism;
                                u16 positionIndex4 = kclPrism10->mPositionIndex;
                                sead::Vector3f* prismPosition4 = &kclData4->mPositions[positionIndex4];
                                corner4.x = prismPosition4->x;
                                corner4.y = prismPosition4->y;
                                corner4.z = prismPosition4->z;
                                fromCorner4.setSub(sKclSphereCenter, corner4);
                                f32 fromCornerX4 = fromCorner4.x;
                                f32 fromCornerY4 = fromCorner4.y;
                                f32 fromCornerZ4 = fromCorner4.z;
                                u16 edgeNormalIndexA4 = kclPrism10->mEdgeNormalIndexA;
                                sead::Vector3f* normals4 = kclData4->mNormals;
                                sead::Vector3f* edgeNormalA4 = &normals4[edgeNormalIndexA4];
                                if (!(fromCornerX4 * edgeNormalA4->x + fromCornerY4 * edgeNormalA4->y + fromCornerZ4 * edgeNormalA4->z > radius4)) {
                                    u16 edgeNormalIndexB4 = kclPrism10->mEdgeNormalIndexB;
                                    sead::Vector3f* edgeNormalB4 = &normals4[edgeNormalIndexB4];
                                    if (!(fromCornerX4 * edgeNormalB4->x + fromCornerY4 * edgeNormalB4->y + fromCornerZ4 * edgeNormalB4->z > radius4)) {
                                        u16 edgeNormalIndexC4 = kclPrism10->mEdgeNormalIndexC;
                                        sead::Vector3f* edgeNormalC4 = &normals4[edgeNormalIndexC4];
                                        if (!(fromCornerX4 * edgeNormalC4->x + fromCornerY4 * edgeNormalC4->y + fromCornerZ4 * edgeNormalC4->z > kclPrism10->mHeight + radius4)) {
                                            u16 normalIndex4 = kclPrism10->mNormalIndex;
                                            sead::Vector3f* normal4 = &normals4[normalIndex4];
                                            f32 depth4 = -(fromCornerZ4 * normal4->z + (fromCornerX4 * normal4->x + fromCornerY4 * normal4->y));
                                            if (!(depth4 < -radius4) && !(depth4 > radius4) && bits(depth4) + 0x800001 != 0) {
                                                u16* polygonCacheEnd5 = mPolygonCacheEnd;
                                                u16* cached2 = &mPolygonCacheList[1];
                                                if (cached2 != polygonCacheEnd5) {
                                                    u16 number2 = field<u16>(entry5, 0x0);
                                                    do {
                                                        if (number2 == *cached2) goto L31D;
                                                        cached2 = &cached2[1];
                                                    } while (cached2 != polygonCacheEnd5);
                                                }
                                                newPrism4 = field<u16>(entry5, 0x0);
                                                *cacheEnd2 = &polygonCacheEnd5[1];
                                                *polygonCacheEnd5 = newPrism4;
                                            L31D:;
                                                polygonCacheEnd3 = mPolygonCacheEnd;
                                                if ((u32)polygonCacheEnd3 >= (u32)cacheEnd2) break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    L324:;
                        u16 nextPrism4 = field<u16>(entry5, 0x2);
                        entry5 += 2;
                        if (nextPrism4 == 0) goto L4AC;
                    }
                }
                cacheEnd = cacheEnd2;
                newCacheEnd = &polygonCacheEnd3[-1];
            L224:;
                *cacheEnd = newCacheEnd;
            L4AC:;
                blockZ++;
            }
            blockY++;
        }
        blockX++;
    }
    ((sead::ListImpl*)&mVisitedPrisms)->clear();
}

void KclShape::updateBounds()
{
    KclResource* resource = mResource;
    mMin = resource->mMin;
    mMax.x = resource->mMax.x;
    mMax.y = resource->mMax.y;
    f32 maxZ = resource->mMax.z;
    mMax.z = maxZ;
    f32 positionX = mPosition.x;
    f32 positionY = mPosition.y;
    f32 positionZ = mPosition.z;
    mMin.x += positionX;
    mMin.y += positionY;
    mMin.z += positionZ;
    mMax.x += positionX;
    mMax.y += positionY;
    mMax.z = maxZ + positionZ;
}

// The delegate's function for checkLine: lets the query's delegate know when the line goes through mPrism from its front.
void KclShape::checkLineTriangle(KclShape* shape)
{
    s32 be0[39];
    s32 wantsCorrection;
    s32 hitPosition;
    ContactDelegate* contactDelegate2;
    s32 v13;
    s32 prism;
    s32 data;
    u16 normalIndex2;
    s32 normal2;
    u16 attribute;
    CollisionModel* model;
    f32 x33;
    ContactDelegate* contactDelegate3;
    bool isAccepted;
    SphereSweepQuery* query = sKclLineQuery;
    field<s32>(be0, 0x68) = 0;
    field<s32>(be0, 0x6C) = 0;
    field<s32>(be0, 0x70) = 0;
    field<f32>(be0, 0x80) = 1.0f;
    ((KclTriangle*)((s32)be0 + 0x68))->set(mData, mPrism);
    field<s32>(be0, 0x80) = bits(sKclThickness);
    if (sKclCorrection) {
        wantsCorrection = 1;
    } else {
        wantsCorrection = 0;
        if (!query->mContactDelegate) {
            hitPosition = 0;
            goto L17;
        }
    }
    hitPosition = (s32)be0 + 0x84;
L17:;
    u16 normalIndex = field<u16>(field<s32>(be0, 0x6C), 0x6);
    s32 normal = field<s32>(field<s32>(be0, 0x68), 0x4) + normalIndex * 0xC;
    ((sead::Vector3f*)be0)->setSub(sKclLineStart, *(sead::Vector3f*)((s32)be0 + 0x74));
    f32 startX = field<f32>(be0, 0x0);
    f32 startY = field<f32>(be0, 0x4);
    f32 startZ = field<f32>(be0, 0x8);
    ((sead::Vector3f*)((s32)be0 + 0x1C))->setSub(sKclLineEnd, *(sead::Vector3f*)((s32)be0 + 0x74));
    f32 normalX = field<f32>(normal, 0x0);
    f32 normalY = field<f32>(normal, 0x4);
    f32 normalZ = field<f32>(normal, 0x8);
    f32 endX = field<f32>(be0, 0x1C);
    f32 endY = field<f32>(be0, 0x20);
    f32 endZ = field<f32>(be0, 0x24);
    f32 startHeight = startX * normalX + startY * normalY + startZ * normalZ;
    f32 x19 = endX * normalX + endY * normalY + endZ * normalZ;
    if (startHeight > x19) {
        f32 oldStartX = startX;
        startX = endX;
        f32 oldStartY = startY;
        f32 oldStartZ = startZ;
        startY = endY;
        startZ = endZ;
        endX = oldStartX;
        f32 oldStartHeight = startHeight;
        startHeight = x19;
        endY = oldStartY;
        endZ = oldStartZ;
        x19 = oldStartHeight;
    }
    if (startHeight > 0.0f) {
        sKclIsTouched = 0 | sKclIsTouched;
        if ((0 & 1) == 0) return;
    } else if (x19 < 0.0f) {
        sKclIsTouched = 0 | sKclIsTouched;
        if ((0 & 1) == 0) return;
    } else {
        f32 heightChange = x19 - startHeight;
        if (heightChange >= -0.001f && heightChange <= 0.001f) {
            sKclIsTouched = 0 | sKclIsTouched;
            if ((0 & 1) == 0) return;
        } else {
            f32 rate = -startHeight / heightChange;
            f32 hitZ = startZ + (endZ - startZ) * rate;
            f32 hitX = startX + (endX - startX) * rate;
            f32 hitY = startY + (endY - startY) * rate;
            field<f32>(be0, 0x1C) = hitX;
            field<f32>(be0, 0x20) = hitY;
            field<f32>(be0, 0x24) = hitZ;
            u16 edgeNormalIndexA = field<u16>(field<s32>(be0, 0x6C), 0x8);
            s32 normals = field<s32>(field<s32>(be0, 0x68), 0x4);
            u16 edgeNormalIndexC = field<u16>(field<s32>(be0, 0x6C), 0xC);
            s32 edgeNormalA = normals + edgeNormalIndexA * 0xC;
            u16 edgeNormalIndexB = field<u16>(field<s32>(be0, 0x6C), 0xA);
            s32 edgeNormalB = normals + edgeNormalIndexB * 0xC;
            s32 edgeNormalC = normals + edgeNormalIndexC * 0xC;
            if (hitX * field<f32>(edgeNormalA, 0x0) + hitY * field<f32>(edgeNormalA, 0x4) + hitZ * field<f32>(edgeNormalA, 0x8) > 0.001f) {
                sKclIsTouched = 0 | sKclIsTouched;
                if ((0 & 1) == 0) return;
            } else if (hitX * field<f32>(edgeNormalB, 0x0) + hitY * field<f32>(edgeNormalB, 0x4) + hitZ * field<f32>(edgeNormalB, 0x8) > 0.001f) {
                sKclIsTouched = 0 | sKclIsTouched;
                if ((0 & 1) == 0) return;
            } else if (hitX * field<f32>(edgeNormalC, 0x0) + hitY * field<f32>(edgeNormalC, 0x4) + hitZ * field<f32>(edgeNormalC, 0x8) > field<f32>(field<s32>(be0, 0x6C), 0x0) + 0.001f) {
                sKclIsTouched = 0 | sKclIsTouched;
                if ((0 & 1) == 0) return;
            } else {
                if (hitPosition != 0) {
                    ((sead::Vector3f*)((s32)be0 + 4))->setAdd(*(sead::Vector3f*)((s32)be0 + 0x1C), *(sead::Vector3f*)((s32)be0 + 0x74));
                    copy<3>((void*)hitPosition, (void*)((s32)be0 + 4));
                }
                sKclIsTouched = 1 | sKclIsTouched;
                if ((1 & 1) == 0) return;
            }
        }
    }
    ContactDelegate* contactDelegate = query->mContactDelegate;
    if (wantsCorrection == 0) {
        contactDelegate2 = contactDelegate;
        v13 = 0;
        if ((u32)(s32)contactDelegate2 == (u32)v13) goto L128;
    } else {
        contactDelegate2 = contactDelegate;
        v13 = 0;
        if ((u32)(s32)contactDelegate2 == (u32)v13) goto L111;
    }
    field<s32>(be0, 0x20) = (s32)data_006F0F80;
    field<f32>(be0, 0x3C) = 0.0f;
    field<u16>(be0, 0x0) = 0x1F;
    field<s32>(be0, 0x0) = 0x1F;
    attribute = field<u16>(be0, 0x0);
    field<s32>(be0, 0x44) = 0;
    field<u16>(be0, 0x40) = attribute;
    field<u8>(be0, 0x58) = 0;
    prism = field<s32>(be0, 0x6C);
    field<s32>(be0, 0x54) = 0;
    data = field<s32>(be0, 0x68);
    field<s32>(be0, 0x48) = 0;
    field<s32>(be0, 0x50) = 0;
    normalIndex2 = field<u16>(prism, 0x6);
    normal2 = field<s32>(data, 0x4) + normalIndex2 * 0xC;
    field<s32>(be0, 0x24) = field<s32>(normal2, 0x0);
    field<s32>(be0, 0x28) = field<s32>(normal2, 0x4);
    field<s32>(be0, 0x2C) = field<s32>(normal2, 0x8);
    field<u16>(be0, 0x40) = (0x1F & ~mAttributeOverride) == 0 ? field<u16>(field<s32>(be0, 0x6C), 0xE) : mAttributeOverride;
    field<s32>(be0, 0x30) = field<s32>(be0, 0x84);
    field<s32>(be0, 0x34) = field<s32>(be0, 0x88);
    field<s32>(be0, 0x38) = field<s32>(be0, 0x8C);
    field<s32>(be0, 0x48) = mOwnerId;
    model = sKclModel;
    if (!model) {
        x33 = func_00115C54((void*)((s32)be0 + 0x30), (void*)((s32)be0 + 0x30), &shape->mPosition);
    } else {
        if ((model->mFlags & 6) != 0) {
            transformVector((sead::Vector3f*)((s32)be0 + 16), &model->mNormalMatrix, (sead::Vector3f*)((s32)be0 + 0x24));
            f32 worldNormalX = field<f32>(be0, 0x10);
            f32 worldNormalY = field<f32>(be0, 0x14);
            f32 worldNormalZ = field<f32>(be0, 0x18);
            f32 length = __builtin_sqrtf(worldNormalX * worldNormalX + worldNormalY * worldNormalY + worldNormalZ * worldNormalZ);
            if (length > 0.0f) {
                f32 scale = 1.0f / length;
                field<f32>(be0, 0x24) = worldNormalX * scale;
                field<f32>(be0, 0x28) = worldNormalY * scale;
                field<f32>(be0, 0x2C) = worldNormalZ * scale;
            }
            if (length != 0.0f) field<f32>(be0, 0x3C) = field<f32>(be0, 0x3C) / length;
            transformVector((sead::Vector3f*)((s32)be0 + 0x30), &model->mMatrix, (sead::Vector3f*)((s32)be0 + 0x30));
        }
        x33 = func_00115C54((void*)((s32)be0 + 0x30), (void*)((s32)be0 + 0x30), &model->mShape->mPosition);
    }
    contactDelegate3 = query->mContactDelegate;
    isAccepted = contactDelegate3->invoke((ContactInfo*)((s32)be0 + 32));
    if (!isAccepted) {
        if (!sCollisionMgr->mIsCheckStopped) return;
        sKclIsStopped = true;
        return;
    }
L111:;
    if (wantsCorrection != 0) {
        ((sead::Vector3f*)((s32)be0 + 0xC))->setSub(*(sead::Vector3f*)((s32)be0 + 0x84), sKclLineEnd);
        copy<3>(be0, (void*)((s32)be0 + 0xC));
        CollisionModel* model2 = sKclModel;
        if (model2 && (model2->mFlags & 6) != 0) transformVector((sead::Vector3f*)be0, &model2->mNormalMatrix, (sead::Vector3f*)be0);
        sKclCorrection->merge((sead::Vector3f*)be0);
    }
L128:;
    if (sCollisionMgr->mIsCheckStopped) sKclIsStopped = true;
    sKclIsHit = true;
}

// An entry of the octree that the box may cover only in part. min is 0 if the box begins before the cell and -1 if it begins behind it, max is -1 if it ends behind the cell and 0 if it ends before it; anything else is where in the cell that is, the highest bit first.
void KclShape::visitCellPartly(s32 cells, s32 offset, KclPolygonDelegate* delegate, s32 minX, s32 minY, s32 minZ, s32 maxX, s32 maxY, s32 maxZ)
{
    sead::Vector3f fromCorner3;
    sead::Vector3f fromCorner4;
    sead::Vector3f corner3;
    sead::Vector3f fromCorner;
    sead::Vector3f corner4;
    sead::Vector3f fromCorner2;
    sead::Vector3f corner;
    sead::Vector3f corner2;
    u16 newPrism2;
    u16* polygonCacheEnd3;
    u16** cacheEnd;
    f32 x;
    u16** cacheEnd2;
    u16 newPrism4;
    s32 lowMinX;
    bool isCaching = sKclIsCaching;
    f32 radius = sKclSphereRadius;
    u16* prismNumber = (u16*)sKclIsStopped;
    if ((minX | minY | minZ) == 0 && (maxX & maxY & maxZ) == -1) {
        s32 cell = field<s32>(cells, offset);
        if ((cell & (s32)0x80000000) == 0) {
            visitCell(cells + cell, 0, delegate);
            visitCell(cells + cell, 4, delegate);
            visitCell(cells + cell, 8, delegate);
            visitCell(cells + cell, 0xC, delegate);
            visitCell(cells + cell, 16, delegate);
            visitCell(cells + cell, 0x14, delegate);
            visitCell(cells + cell, 0x18, delegate);
            visitCell(cells + cell, 0x1C, delegate);
            return;
        }
        s32 prismList = (cell & 0x7FFFFFFF) + cells;
        if (!isCaching) {
            if (prismNumber) return;
            prismNumber = (u16*)field<u16>(prismList, 0x2);
            s32 entry = prismList + 2;
            if (!prismNumber) return;
            for (;;) {
                KclData* data = mData;
                KclPrism* kclPrism = &data->mPrisms[(u16)(s32)prismNumber];
                mPrism = kclPrism;
                u16 attribute = kclPrism->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                    s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind == 8) goto L1C4;
                    } else if (slitKind == 9) {
                        goto L1C4;
                    }
                    KclResource* resource = mResource;
                    s32 prismIndex = (s32)((u8*)kclPrism + -(s32)data->mPrisms) >> 4;
                    sead::ListNode* node = (u32)resource->mPrismNodeNum > (u32)prismIndex ? &resource->mPrismNodes[prismIndex] : resource->mPrismNodes;
                    if (!node->mNext && !node->mPrev) {
                        mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node + mVisitedPrisms.mOffset));
                        mVisitedPrisms.mCount++;
                        delegate->invoke(this);
                        prismNumber = (u16*)sKclIsStopped;
                        if (prismNumber) return;
                    }
                }
            L1C4:;
                prismNumber = (u16*)field<u16>(entry, 0x2);
                entry += 2;
                if (!prismNumber) return;
            }
        }
        if (mHasSeveralSweeps) {
            prismNumber = (u16*)field<u16>(prismList, 0x2);
            s32 v30 = prismList + 2;
            if (!prismNumber) return;
            cacheEnd2 = &mPolygonCacheEnd;
            for (;;) {
                KclData* data3 = mData;
                KclPrism* kclPrism3 = &data3->mPrisms[(u16)(s32)prismNumber];
                mPrism = kclPrism3;
                u16 attribute3 = kclPrism3->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute3 & 0x1F)) != 0) {
                    s32 slitKind2 = (u32)(attribute3 & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind2 == 8) goto LFA;
                    } else if (slitKind2 == 9) {
                        goto LFA;
                    }
                    KclResource* resource3 = mResource;
                    s32 prismIndex2 = (s32)((u8*)kclPrism3 + -(s32)data3->mPrisms) >> 4;
                    sead::ListNode* node2 = (u32)resource3->mPrismNodeNum > (u32)prismIndex2 ? &resource3->mPrismNodes[prismIndex2] : resource3->mPrismNodes;
                    if (!node2->mNext && !node2->mPrev) {
                        mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node2 + mVisitedPrisms.mOffset));
                        mVisitedPrisms.mCount++;
                        KclPrism* kclPrism4 = mPrism;
                        KclData* kclData2 = mData;
                        u16 positionIndex2 = kclPrism4->mPositionIndex;
                        sead::Vector3f* positions2 = kclData2->mPositions;
                        s32 positionWord = positionIndex2 * 3;
                        s32 prismPosition = (s32)((u8*)positions2 + positionWord * 4);
                        corner.x = field<f32>(positions2, positionWord * 4);
                        corner.y = field<f32>(prismPosition, 0x4);
                        corner.z = field<f32>(prismPosition, 0x8);
                        fromCorner.setSub(sKclSphereCenter, corner);
                        f32 fromCornerX = fromCorner.x;
                        f32 fromCornerY = fromCorner.y;
                        f32 fromCornerZ = fromCorner.z;
                        u16 edgeNormalIndexA2 = kclPrism4->mEdgeNormalIndexA;
                        sead::Vector3f* normals2 = kclData2->mNormals;
                        sead::Vector3f* edgeNormalA = &normals2[edgeNormalIndexA2];
                        if (!(fromCornerX * edgeNormalA->x + fromCornerY * edgeNormalA->y + fromCornerZ * edgeNormalA->z > radius)) {
                            u16 edgeNormalIndexB2 = kclPrism4->mEdgeNormalIndexB;
                            sead::Vector3f* edgeNormalB = &normals2[edgeNormalIndexB2];
                            if (!(fromCornerX * edgeNormalB->x + fromCornerY * edgeNormalB->y + fromCornerZ * edgeNormalB->z > radius)) {
                                u16 edgeNormalIndexC2 = kclPrism4->mEdgeNormalIndexC;
                                sead::Vector3f* edgeNormalC = &normals2[edgeNormalIndexC2];
                                if (!(fromCornerX * edgeNormalC->x + fromCornerY * edgeNormalC->y + fromCornerZ * edgeNormalC->z > kclPrism4->mHeight + radius)) {
                                    u16 normalIndex2 = kclPrism4->mNormalIndex;
                                    sead::Vector3f* normal = &normals2[normalIndex2];
                                    s32 depth = bits(-(fromCornerZ * normal->z + (fromCornerX * normal->x + fromCornerY * normal->y)));
                                    if (!(flt(depth) < -radius) && !(flt(depth) > radius) && depth + 0x800001 != 0) {
                                        u16* polygonCacheEnd2 = mPolygonCacheEnd;
                                        u16* cached = &mPolygonCacheList[1];
                                        if (cached != polygonCacheEnd2) {
                                            u16 number = field<u16>(v30, 0x0);
                                            do {
                                                if (number == *cached) goto LF7;
                                                cached = &cached[1];
                                            } while (cached != polygonCacheEnd2);
                                        }
                                        newPrism2 = field<u16>(v30, 0x0);
                                        *cacheEnd2 = &polygonCacheEnd2[1];
                                        *polygonCacheEnd2 = newPrism2;
                                    LF7:;
                                        polygonCacheEnd3 = mPolygonCacheEnd;
                                        if ((u32)polygonCacheEnd3 >= (u32)cacheEnd2) goto L287;
                                    }
                                }
                            }
                        }
                    }
                }
            LFA:;
                prismNumber = (u16*)field<u16>(v30, 0x2);
                v30 += 2;
                if (!prismNumber) return;
            }
        }
        prismNumber = (u16*)field<u16>(prismList, 0x2);
        s32 entry2 = prismList + 2;
        if (!prismNumber) return;
        cacheEnd = &mPolygonCacheEnd;
        for (;;) {
            KclData* data2 = mData;
            KclPrism* kclPrism2 = &data2->mPrisms[(u16)(s32)prismNumber];
            mPrism = kclPrism2;
            u16 attribute2 = kclPrism2->mAttribute;
            if ((sKclCodeMask & lsl(1, attribute2 & 0x1F)) != 0) {
                s32 slitKind3 = (u32)(attribute2 & 0xB000) >> 0xC;
                if ((u8)sIsSlitOn == 0) {
                    if (slitKind3 == 8) goto L197;
                } else if (slitKind3 == 9) {
                    goto L197;
                }
                KclResource* resource2 = mResource;
                s32 prismIndex3 = (s32)((u8*)kclPrism2 + -(s32)data2->mPrisms) >> 4;
                sead::ListNode* node3 = (u32)resource2->mPrismNodeNum > (u32)prismIndex3 ? &resource2->mPrismNodes[prismIndex3] : resource2->mPrismNodes;
                if (!node3->mNext && !node3->mPrev) {
                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node3 + mVisitedPrisms.mOffset));
                    mVisitedPrisms.mCount++;
                    KclPrism* prism = mPrism;
                    KclData* kclData = mData;
                    u16 positionIndex = prism->mPositionIndex;
                    sead::Vector3f* positions = kclData->mPositions;
                    s32 positionWord2 = positionIndex * 3;
                    s32 prismPosition2 = (s32)((u8*)positions + positionWord2 * 4);
                    corner2.x = field<f32>(positions, positionWord2 * 4);
                    corner2.y = field<f32>(prismPosition2, 0x4);
                    corner2.z = field<f32>(prismPosition2, 0x8);
                    fromCorner2.setSub(sKclSphereCenter, corner2);
                    f32 fromCornerX2 = fromCorner2.x;
                    f32 fromCornerY2 = fromCorner2.y;
                    u16 edgeNormalIndexA = prism->mEdgeNormalIndexA;
                    sead::Vector3f* normals = kclData->mNormals;
                    f32 fromCornerZ2 = fromCorner2.z;
                    sead::Vector3f* edgeNormalA2 = &normals[edgeNormalIndexA];
                    if (!(fromCornerX2 * edgeNormalA2->x + fromCornerY2 * edgeNormalA2->y + fromCornerZ2 * edgeNormalA2->z > radius)) {
                        u16 edgeNormalIndexB = prism->mEdgeNormalIndexB;
                        sead::Vector3f* edgeNormalB2 = &normals[edgeNormalIndexB];
                        if (!(fromCornerX2 * edgeNormalB2->x + fromCornerY2 * edgeNormalB2->y + fromCornerZ2 * edgeNormalB2->z > radius)) {
                            u16 edgeNormalIndexC = prism->mEdgeNormalIndexC;
                            sead::Vector3f* edgeNormalC2 = &normals[edgeNormalIndexC];
                            if (!(fromCornerX2 * edgeNormalC2->x + fromCornerY2 * edgeNormalC2->y + fromCornerZ2 * edgeNormalC2->z > prism->mHeight + radius)) {
                                u16 normalIndex = prism->mNormalIndex;
                                sead::Vector3f* normal2 = &normals[normalIndex];
                                s32 depth2 = bits(-(fromCornerZ2 * normal2->z + (fromCornerX2 * normal2->x + fromCornerY2 * normal2->y)));
                                if (!(flt(depth2) < -radius) && !(flt(depth2) > radius) && depth2 + 0x800001 != 0) {
                                    u16* polygonCacheEnd = mPolygonCacheEnd;
                                    u16 newPrism = field<u16>(entry2, 0x0);
                                    *cacheEnd = &polygonCacheEnd[1];
                                    *polygonCacheEnd = newPrism;
                                    if ((u32)*cacheEnd >= (u32)cacheEnd) break;
                                }
                            }
                        }
                    }
                }
            }
        L197:;
            prismNumber = (u16*)field<u16>(entry2, 0x2);
            entry2 += 2;
            if (!prismNumber) return;
        }
    } else {
        if (minX == -1 || minY == -1 || minZ == -1 || maxX == 0 || maxY == 0 || maxZ == 0) return;
        s32 cell2 = field<s32>(cells, offset);
        if ((cell2 & (s32)0x80000000) == 0) {
            s32 highMinX = minX << 1;
            s32 highMinY = minY << 1;
            if ((highMinX & (s32)0x80000000) == 0) {
                lowMinX = highMinX;
                highMinX = 0;
            } else {
                lowMinX = -1;
            }
            s32 highMinZ = minZ << 1;
            s32 lowMinY = (highMinY & (s32)0x80000000) == 0 ? highMinY : -1;
            if ((highMinY & (s32)0x80000000) == 0) highMinY = 0;
            s32 lowMaxX = maxX << 1;
            s32 lowMinZ = (highMinZ & (s32)0x80000000) == 0 ? highMinZ : -1;
            if ((highMinZ & (s32)0x80000000) == 0) highMinZ = 0;
            s32 v46 = lowMaxX & (s32)0x80000000;
            s32 v47 = v46;
            if (v47 != 0) v46 = lowMaxX;
            s32 lowMaxY = maxY << 1;
            s32 highMaxX = v46;
            if (v47 != 0) lowMaxX = -1;
            s32 v50 = lowMaxY & (s32)0x80000000;
            s32 v51 = v50;
            if (v51 != 0) v50 = lowMaxY;
            s32 lowMaxZ = maxZ << 1;
            s32 highMaxY = v50;
            if (v51 != 0) lowMaxY = -1;
            s32 v54 = lowMaxZ & (s32)0x80000000;
            s32 v55 = v54;
            if (v55 != 0) v54 = lowMaxZ;
            s32 highMaxZ = v54;
            if (v55 != 0) lowMaxZ = -1;
            visitCellPartly(cells + cell2, 0, delegate, lowMinX, lowMinY, lowMinZ, lowMaxX, lowMaxY, lowMaxZ);
            visitCellPartly(cells + cell2, 4, delegate, highMinX, lowMinY, lowMinZ, highMaxX, lowMaxY, lowMaxZ);
            visitCellPartly(cells + cell2, 8, delegate, lowMinX, highMinY, lowMinZ, lowMaxX, highMaxY, lowMaxZ);
            visitCellPartly(cells + cell2, 0xC, delegate, highMinX, highMinY, lowMinZ, highMaxX, highMaxY, lowMaxZ);
            visitCellPartly(cells + cell2, 16, delegate, lowMinX, lowMinY, highMinZ, lowMaxX, lowMaxY, highMaxZ);
            visitCellPartly(cells + cell2, 0x14, delegate, highMinX, lowMinY, highMinZ, highMaxX, lowMaxY, highMaxZ);
            visitCellPartly(cells + cell2, 0x18, delegate, lowMinX, highMinY, highMinZ, lowMaxX, highMaxY, highMaxZ);
            visitCellPartly(cells + cell2, 0x1C, delegate, highMinX, highMinY, highMinZ, highMaxX, highMaxY, highMaxZ);
            return;
        }
        s32 prismList2 = (cell2 & 0x7FFFFFFF) + cells;
        if (!isCaching) {
            if (prismNumber) return;
            prismNumber = (u16*)field<u16>(prismList2, 0x2);
            s32 entry4 = prismList2 + 2;
            if (!prismNumber) return;
            for (;;) {
                KclData* data4 = mData;
                KclPrism* kclPrism5 = &data4->mPrisms[(u16)(s32)prismNumber];
                mPrism = kclPrism5;
                u16 attribute4 = kclPrism5->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute4 & 0x1F)) != 0) {
                    s32 slitKind4 = (u32)(attribute4 & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind4 == 8) goto L34E;
                    } else if (slitKind4 == 9) {
                        goto L34E;
                    }
                    KclResource* resource4 = mResource;
                    s32 prismIndex4 = (s32)((u8*)kclPrism5 + -(s32)data4->mPrisms) >> 4;
                    sead::ListNode* prismNodes = resource4->mPrismNodes;
                    if ((u32)resource4->mPrismNodeNum > (u32)prismIndex4) prismNodes = &prismNodes[prismIndex4];
                    if (!prismNodes->mNext && !prismNodes->mPrev) {
                        mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)prismNodes + mVisitedPrisms.mOffset));
                        mVisitedPrisms.mCount++;
                        delegate->invoke(this);
                        prismNumber = (u16*)sKclIsStopped;
                        if (prismNumber) return;
                    }
                }
            L34E:;
                prismNumber = (u16*)field<u16>(entry4, 0x2);
                entry4 += 2;
                if (!prismNumber) return;
            }
        }
        prismNumber = (u16*)field<u16>(prismList2, 0x2);
        s32 entry5 = prismList2 + 2;
        if (mHasSeveralSweeps) {
            if (!prismNumber) return;
            cacheEnd2 = &mPolygonCacheEnd;
            for (;;) {
                KclData* data6 = mData;
                KclPrism* kclPrism8 = &data6->mPrisms[(u16)(s32)prismNumber];
                mPrism = kclPrism8;
                u16 attribute6 = kclPrism8->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute6 & 0x1F)) != 0) {
                    s32 slitKind5 = (u32)(attribute6 & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind5 == 8) goto L28A;
                    } else if (slitKind5 == 9) {
                        goto L28A;
                    }
                    KclResource* resource6 = mResource;
                    s32 prismIndex5 = (s32)((u8*)kclPrism8 + -(s32)data6->mPrisms) >> 4;
                    sead::ListNode* node4 = (u32)resource6->mPrismNodeNum > (u32)prismIndex5 ? &resource6->mPrismNodes[prismIndex5] : resource6->mPrismNodes;
                    if (!node4->mNext && !node4->mPrev) {
                        mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node4 + mVisitedPrisms.mOffset));
                        mVisitedPrisms.mCount++;
                        KclPrism* kclPrism9 = mPrism;
                        KclData* kclData4 = mData;
                        u16 positionIndex4 = kclPrism9->mPositionIndex;
                        sead::Vector3f* positions4 = kclData4->mPositions;
                        s32 positionWord3 = positionIndex4 * 3;
                        s32 prismPosition3 = (s32)((u8*)positions4 + positionWord3 * 4);
                        corner3.x = field<f32>(positions4, positionWord3 * 4);
                        corner3.y = field<f32>(prismPosition3, 0x4);
                        corner3.z = field<f32>(prismPosition3, 0x8);
                        fromCorner3.setSub(sKclSphereCenter, corner3);
                        f32 fromCornerX3 = fromCorner3.x;
                        f32 fromCornerY3 = fromCorner3.y;
                        f32 fromCornerZ3 = fromCorner3.z;
                        u16 edgeNormalIndexA4 = kclPrism9->mEdgeNormalIndexA;
                        sead::Vector3f* normals4 = kclData4->mNormals;
                        sead::Vector3f* edgeNormalA3 = &normals4[edgeNormalIndexA4];
                        if (!(fromCornerX3 * edgeNormalA3->x + fromCornerY3 * edgeNormalA3->y + fromCornerZ3 * edgeNormalA3->z > radius)) {
                            u16 edgeNormalIndexB4 = kclPrism9->mEdgeNormalIndexB;
                            sead::Vector3f* edgeNormalB3 = &normals4[edgeNormalIndexB4];
                            if (!(fromCornerX3 * edgeNormalB3->x + fromCornerY3 * edgeNormalB3->y + fromCornerZ3 * edgeNormalB3->z > radius)) {
                                u16 edgeNormalIndexC4 = kclPrism9->mEdgeNormalIndexC;
                                sead::Vector3f* edgeNormalC3 = &normals4[edgeNormalIndexC4];
                                if (!(fromCornerX3 * edgeNormalC3->x + fromCornerY3 * edgeNormalC3->y + fromCornerZ3 * edgeNormalC3->z > kclPrism9->mHeight + radius)) {
                                    u16 normalIndex4 = kclPrism9->mNormalIndex;
                                    sead::Vector3f* normal3 = &normals4[normalIndex4];
                                    s32 depth3 = bits(-(fromCornerZ3 * normal3->z + (fromCornerX3 * normal3->x + fromCornerY3 * normal3->y)));
                                    if (!(flt(depth3) < -radius) && !(flt(depth3) > radius) && depth3 + 0x800001 != 0) {
                                        u16* polygonCacheEnd5 = mPolygonCacheEnd;
                                        u16* cached2 = &mPolygonCacheList[1];
                                        if (cached2 != polygonCacheEnd5) {
                                            u16 number2 = field<u16>(entry5, 0x0);
                                            do {
                                                if (number2 == *cached2) goto L284;
                                                cached2 = &cached2[1];
                                            } while (cached2 != polygonCacheEnd5);
                                        }
                                        newPrism4 = field<u16>(entry5, 0x0);
                                        *cacheEnd2 = &polygonCacheEnd5[1];
                                        *polygonCacheEnd5 = newPrism4;
                                    L284:;
                                        polygonCacheEnd3 = mPolygonCacheEnd;
                                        if ((u32)polygonCacheEnd3 >= (u32)cacheEnd2) goto L287;
                                    }
                                }
                            }
                        }
                    }
                }
            L28A:;
                prismNumber = (u16*)field<u16>(entry5, 0x2);
                entry5 += 2;
                if (!prismNumber) return;
            }
        }
        if (!prismNumber) return;
        cacheEnd = &mPolygonCacheEnd;
        for (;;) {
            KclData* data5 = mData;
            KclPrism* kclPrism6 = &data5->mPrisms[(u16)(s32)prismNumber];
            mPrism = kclPrism6;
            u16 attribute5 = kclPrism6->mAttribute;
            if ((sKclCodeMask & lsl(1, attribute5 & 0x1F)) != 0) {
                s32 slitKind6 = (u32)(attribute5 & 0xB000) >> 0xC;
                if ((u8)sIsSlitOn == 0) {
                    if (slitKind6 == 8) goto L321;
                } else if (slitKind6 == 9) {
                    goto L321;
                }
                KclResource* resource5 = mResource;
                s32 prismIndex6 = (s32)((u8*)kclPrism6 + -(s32)data5->mPrisms) >> 4;
                sead::ListNode* node5 = (u32)resource5->mPrismNodeNum > (u32)prismIndex6 ? &resource5->mPrismNodes[prismIndex6] : resource5->mPrismNodes;
                if (!node5->mNext && !node5->mPrev) {
                    mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node5 + mVisitedPrisms.mOffset));
                    mVisitedPrisms.mCount++;
                    KclPrism* kclPrism7 = mPrism;
                    KclData* kclData3 = mData;
                    u16 positionIndex3 = kclPrism7->mPositionIndex;
                    sead::Vector3f* positions3 = kclData3->mPositions;
                    s32 positionWord4 = positionIndex3 * 3;
                    s32 prismPosition4 = (s32)((u8*)positions3 + positionWord4 * 4);
                    corner4.x = field<f32>(positions3, positionWord4 * 4);
                    corner4.y = field<f32>(prismPosition4, 0x4);
                    corner4.z = field<f32>(prismPosition4, 0x8);
                    fromCorner4.setSub(sKclSphereCenter, corner4);
                    f32 fromCornerX4 = fromCorner4.x;
                    f32 fromCornerY4 = fromCorner4.y;
                    f32 fromCornerZ4 = fromCorner4.z;
                    u16 edgeNormalIndexA3 = kclPrism7->mEdgeNormalIndexA;
                    sead::Vector3f* normals3 = kclData3->mNormals;
                    sead::Vector3f* edgeNormalA4 = &normals3[edgeNormalIndexA3];
                    if (!(fromCornerX4 * edgeNormalA4->x + fromCornerY4 * edgeNormalA4->y + fromCornerZ4 * edgeNormalA4->z > radius)) {
                        u16 edgeNormalIndexB3 = kclPrism7->mEdgeNormalIndexB;
                        sead::Vector3f* edgeNormalB4 = &normals3[edgeNormalIndexB3];
                        if (!(fromCornerX4 * edgeNormalB4->x + fromCornerY4 * edgeNormalB4->y + fromCornerZ4 * edgeNormalB4->z > radius)) {
                            u16 edgeNormalIndexC3 = kclPrism7->mEdgeNormalIndexC;
                            sead::Vector3f* edgeNormalC4 = &normals3[edgeNormalIndexC3];
                            if (!(fromCornerX4 * edgeNormalC4->x + fromCornerY4 * edgeNormalC4->y + fromCornerZ4 * edgeNormalC4->z > kclPrism7->mHeight + radius)) {
                                u16 normalIndex3 = kclPrism7->mNormalIndex;
                                sead::Vector3f* normal4 = &normals3[normalIndex3];
                                s32 depth4 = bits(-(fromCornerZ4 * normal4->z + (fromCornerX4 * normal4->x + fromCornerY4 * normal4->y)));
                                if (!(flt(depth4) < -radius) && !(flt(depth4) > radius) && depth4 + 0x800001 != 0) {
                                    u16* polygonCacheEnd4 = mPolygonCacheEnd;
                                    u16 newPrism3 = field<u16>(entry5, 0x0);
                                    *cacheEnd = &polygonCacheEnd4[1];
                                    *polygonCacheEnd4 = newPrism3;
                                    if ((u32)*cacheEnd >= (u32)cacheEnd) break;
                                }
                            }
                        }
                    }
                }
            }
        L321:;
            prismNumber = (u16*)field<u16>(entry5, 0x2);
            entry5 += 2;
            if (!prismNumber) return;
        }
    }
    prismNumber = &mPolygonCacheEnd[-1];
    *cacheEnd = prismNumber;
    return;
L287:;
    prismNumber = &polygonCacheEnd3[-1];
    *cacheEnd2 = prismNumber;
}

// All triangles below an entry of the octree.
void KclShape::visitCell(s32 cells, s32 offset, KclPolygonDelegate* delegate)
{
    sead::Vector3f fromCorner2;
    sead::Vector3f fromCorner;
    sead::Vector3f corner;
    sead::Vector3f corner2;
    u16 newPrism2;
    u16* polygonCacheEnd3;
    f32 x;
    s32 cell = field<s32>(cells, offset);
    if ((cell & (s32)0x80000000) == 0) {
        visitCell(cells + cell, 0, delegate);
        visitCell(cells + cell, 4, delegate);
        visitCell(cells + cell, 8, delegate);
        visitCell(cells + cell, 0xC, delegate);
        visitCell(cells + cell, 16, delegate);
        visitCell(cells + cell, 0x14, delegate);
        visitCell(cells + cell, 0x18, delegate);
        visitCell(cells + cell, 0x1C, delegate);
        return;
    }
    u16* prismNumber = (u16*)sKclIsCaching;
    s32 prismList = (cell & 0x7FFFFFFF) + cells;
    if (!prismNumber) {
        prismNumber = (u16*)sKclIsStopped;
        if (!prismNumber) {
            prismNumber = (u16*)field<u16>(prismList, 0x2);
            s32 entry = prismList + 2;
            while (prismNumber) {
                KclData* data = mData;
                KclPrism* kclPrism = &data->mPrisms[(u16)(s32)prismNumber];
                mPrism = kclPrism;
                u16 attribute = kclPrism->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                    s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind == 8) goto L193;
                    } else if (slitKind == 9) {
                        goto L193;
                    }
                    KclResource* resource = mResource;
                    s32 prismIndex = (s32)((u8*)kclPrism + -(s32)data->mPrisms) >> 4;
                    sead::ListNode* node = (u32)resource->mPrismNodeNum > (u32)prismIndex ? &resource->mPrismNodes[prismIndex] : resource->mPrismNodes;
                    if (!node->mNext && !node->mPrev) {
                        mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node + mVisitedPrisms.mOffset));
                        mVisitedPrisms.mCount++;
                        delegate->invoke(this);
                        prismNumber = (u16*)sKclIsStopped;
                        if (prismNumber) break;
                    }
                }
            L193:;
                prismNumber = (u16*)field<u16>(entry, 0x2);
                entry += 2;
            }
        }
    } else {
        f32 radius = sKclSphereRadius;
        if (!mHasSeveralSweeps) {
            s32 entry2 = prismList + 2;
            if (field<u16>(prismList, 0x2) != 0) {
                for (;;) {
                    KclData* data2 = mData;
                    KclPrism* kclPrism2 = &data2->mPrisms[field<u16>(entry2, 0x0)];
                    mPrism = kclPrism2;
                    u16 attribute2 = kclPrism2->mAttribute;
                    if ((sKclCodeMask & lsl(1, attribute2 & 0x1F)) != 0) {
                        s32 slitKind2 = (u32)(attribute2 & 0xB000) >> 0xC;
                        if ((u8)sIsSlitOn == 0) {
                            if (slitKind2 == 8) goto L165;
                        } else if (slitKind2 == 9) {
                            goto L165;
                        }
                        KclResource* resource2 = mResource;
                        s32 prismIndex2 = (s32)((u8*)kclPrism2 + -(s32)data2->mPrisms) >> 4;
                        sead::ListNode* node2 = (u32)resource2->mPrismNodeNum > (u32)prismIndex2 ? &resource2->mPrismNodes[prismIndex2] : resource2->mPrismNodes;
                        if (!node2->mNext && !node2->mPrev) {
                            mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node2 + mVisitedPrisms.mOffset));
                            mVisitedPrisms.mCount++;
                            KclData* kclData = mData;
                            KclPrism* kclPrism3 = mPrism;
                            u16 positionIndex = kclPrism3->mPositionIndex;
                            sead::Vector3f* positions = kclData->mPositions;
                            s32 positionWord = positionIndex * 3;
                            s32 prismPosition = (s32)((u8*)positions + positionWord * 4);
                            corner.x = field<f32>(positions, positionWord * 4);
                            corner.y = field<f32>(prismPosition, 0x4);
                            corner.z = field<f32>(prismPosition, 0x8);
                            fromCorner.setSub(sKclSphereCenter, corner);
                            f32 fromCornerX = fromCorner.x;
                            f32 fromCornerY = fromCorner.y;
                            u16 edgeNormalIndexA = kclPrism3->mEdgeNormalIndexA;
                            sead::Vector3f* normals = kclData->mNormals;
                            f32 fromCornerZ = fromCorner.z;
                            sead::Vector3f* edgeNormalA = &normals[edgeNormalIndexA];
                            if (!(fromCornerX * edgeNormalA->x + fromCornerY * edgeNormalA->y + fromCornerZ * edgeNormalA->z > radius)) {
                                u16 edgeNormalIndexB = kclPrism3->mEdgeNormalIndexB;
                                sead::Vector3f* edgeNormalB = &normals[edgeNormalIndexB];
                                if (!(fromCornerX * edgeNormalB->x + fromCornerY * edgeNormalB->y + fromCornerZ * edgeNormalB->z > radius)) {
                                    u16 edgeNormalIndexC = kclPrism3->mEdgeNormalIndexC;
                                    sead::Vector3f* edgeNormalC = &normals[edgeNormalIndexC];
                                    if (!(fromCornerX * edgeNormalC->x + fromCornerY * edgeNormalC->y + fromCornerZ * edgeNormalC->z > kclPrism3->mHeight + radius)) {
                                        u16 normalIndex = kclPrism3->mNormalIndex;
                                        sead::Vector3f* normal = &normals[normalIndex];
                                        s32 depth = bits(-(fromCornerX * normal->x + fromCornerY * normal->y + fromCornerZ * normal->z));
                                        if (!(flt(depth) < -radius) && !(flt(depth) > radius) && depth + 0x800001 != 0) {
                                            u16* polygonCacheEnd = mPolygonCacheEnd;
                                            u16 newPrism = field<u16>(entry2, 0x0);
                                            mPolygonCacheEnd = &polygonCacheEnd[1];
                                            *polygonCacheEnd = newPrism;
                                            if ((u32)mPolygonCacheEnd >= (u32)&mPolygonCacheEnd) break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                L165:;
                    u16 nextPrism = field<u16>(entry2, 0x2);
                    entry2 += 2;
                    if (nextPrism == 0) return;
                }
                mPolygonCacheEnd = &mPolygonCacheEnd[-1];
            }
        } else {
            s32 entry3 = prismList + 2;
            if (field<u16>(prismList, 0x2) != 0) {
                for (;;) {
                    KclData* data3 = mData;
                    KclPrism* kclPrism4 = &data3->mPrisms[field<u16>(entry3, 0x0)];
                    mPrism = kclPrism4;
                    u16 attribute3 = kclPrism4->mAttribute;
                    if ((sKclCodeMask & lsl(1, attribute3 & 0x1F)) != 0) {
                        s32 slitKind3 = (u32)(attribute3 & 0xB000) >> 0xC;
                        if ((u8)sIsSlitOn == 0) {
                            if (slitKind3 == 8) goto LBE;
                        } else if (slitKind3 == 9) {
                            goto LBE;
                        }
                        KclResource* resource3 = mResource;
                        s32 prismIndex3 = (s32)((u8*)kclPrism4 + -(s32)data3->mPrisms) >> 4;
                        sead::ListNode* node3 = (u32)resource3->mPrismNodeNum > (u32)prismIndex3 ? &resource3->mPrismNodes[prismIndex3] : resource3->mPrismNodes;
                        if (!node3->mNext && !node3->mPrev) {
                            mVisitedPrisms.mStartEnd.insertFront((sead::ListNode*)((u8*)node3 + mVisitedPrisms.mOffset));
                            mVisitedPrisms.mCount++;
                            KclPrism* kclPrism5 = mPrism;
                            KclData* kclData2 = mData;
                            u16 positionIndex2 = kclPrism5->mPositionIndex;
                            sead::Vector3f* positions2 = kclData2->mPositions;
                            s32 positionWord2 = positionIndex2 * 3;
                            s32 prismPosition2 = (s32)((u8*)positions2 + positionWord2 * 4);
                            corner2.x = field<f32>(positions2, positionWord2 * 4);
                            corner2.y = field<f32>(prismPosition2, 0x4);
                            corner2.z = field<f32>(prismPosition2, 0x8);
                            fromCorner2.setSub(sKclSphereCenter, corner2);
                            f32 fromCornerX2 = fromCorner2.x;
                            f32 fromCornerY2 = fromCorner2.y;
                            f32 fromCornerZ2 = fromCorner2.z;
                            u16 edgeNormalIndexA2 = kclPrism5->mEdgeNormalIndexA;
                            sead::Vector3f* normals2 = kclData2->mNormals;
                            sead::Vector3f* edgeNormalA2 = &normals2[edgeNormalIndexA2];
                            if (!(fromCornerX2 * edgeNormalA2->x + fromCornerY2 * edgeNormalA2->y + fromCornerZ2 * edgeNormalA2->z > radius)) {
                                u16 edgeNormalIndexB2 = kclPrism5->mEdgeNormalIndexB;
                                sead::Vector3f* edgeNormalB2 = &normals2[edgeNormalIndexB2];
                                if (!(fromCornerX2 * edgeNormalB2->x + fromCornerY2 * edgeNormalB2->y + fromCornerZ2 * edgeNormalB2->z > radius)) {
                                    u16 edgeNormalIndexC2 = kclPrism5->mEdgeNormalIndexC;
                                    sead::Vector3f* edgeNormalC2 = &normals2[edgeNormalIndexC2];
                                    if (!(fromCornerX2 * edgeNormalC2->x + fromCornerY2 * edgeNormalC2->y + fromCornerZ2 * edgeNormalC2->z > kclPrism5->mHeight + radius)) {
                                        u16 normalIndex2 = kclPrism5->mNormalIndex;
                                        sead::Vector3f* normal2 = &normals2[normalIndex2];
                                        s32 depth2 = bits(-(fromCornerZ2 * normal2->z + (fromCornerX2 * normal2->x + fromCornerY2 * normal2->y)));
                                        if (!(flt(depth2) < -radius) && !(flt(depth2) > radius) && depth2 + 0x800001 != 0) {
                                            u16* polygonCacheEnd2 = mPolygonCacheEnd;
                                            u16* cached = &mPolygonCacheList[1];
                                            if (cached != polygonCacheEnd2) {
                                                u16 number = field<u16>(entry3, 0x0);
                                                do {
                                                    if (number == *cached) goto LB6;
                                                    cached = &cached[1];
                                                } while (cached != polygonCacheEnd2);
                                            }
                                            newPrism2 = field<u16>(entry3, 0x0);
                                            mPolygonCacheEnd = &polygonCacheEnd2[1];
                                            *polygonCacheEnd2 = newPrism2;
                                        LB6:;
                                            polygonCacheEnd3 = mPolygonCacheEnd;
                                            if ((u32)polygonCacheEnd3 >= (u32)&mPolygonCacheEnd) break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                LBE:;
                    u16 nextPrism2 = field<u16>(entry3, 0x2);
                    entry3 += 2;
                    if (nextPrism2 == 0) return;
                }
                prismNumber = &polygonCacheEnd3[-1];
                mPolygonCacheEnd = prismNumber;
            }
        }
    }
}

void KclShape::setResource(KclResource* resource)
{
    KclData* data;
    if (resource) {
        mResource = resource;
        data = resource->mData;
    } else {
        data = NULL;
    }
    mData = data;
    if (!resource) mResource = (KclResource*)data;
}

bool KclShape::checkLine(sead::BoundBox3f* correction, SweepQuery* query)
{
    sead::Vector3f localStart;
    sead::Vector3f localEnd;
    s32 localQuery[16];
    KclPolygonDelegate delegate;
    sead::BoundBox3f box;
    u16 nextPrism;
    memcpy(localQuery, query, 0x2A);
    field<f32>(localQuery, 0x2C) = 0.0f;
    s32 zeroX = bits(sead::Vector3f::zero.x);
    s32 y = bits(sead::Vector3f::zero.y);
    field<s32>(localQuery, 0x38) = bits(sead::Vector3f::zero.z);
    field<s32>(localQuery, 0x30) = zeroX;
    field<s32>(localQuery, 0x34) = y;
    if (query->mUsesCachedPolygons && !mHasSeveralSweeps) {
        sead::Vector3f* end = query->mEnd;
        f32 sweepRadius = mSweepRadius;
        f32 centerX = mSweepCenter.x;
        f32 centerY = mSweepCenter.y;
        f32 endX = end->x - centerX;
        f32 centerZ = mSweepCenter.z;
        f32 endY = end->y - centerY;
        f32 endZ = end->z - centerZ;
        if (!(endX * endX + endY * endY + endZ * endZ > sweepRadius * sweepRadius)) {
            sead::Vector3f* start = query->mStart;
            f32 startX = start->x - centerX;
            f32 startY = start->y - centerY;
            f32 startZ = start->z - centerZ;
            if (!(sweepRadius * sweepRadius < startX * startX + startY * startY + startZ * startZ)) goto L3B;
        }
        field<u8>(localQuery, 0x28) = 0;
    }
L3B:;
    localStart.setSub(*query->mStart, mPosition);
    localEnd.setSub(*query->mEnd, mPosition);
    field<s32>(localQuery, 0x1C) = (s32)&localEnd;
    field<s32>(localQuery, 0x20) = (s32)&localStart;
    sKclLineStart = localStart;
    sKclLineEnd = localEnd;
    sKclIsHit = false;
    sKclIsTouched = false;
    sKclIsStopped = false;
    data_0073083C = 3.40282347e38f;
    sKclLineQuery = (SphereSweepQuery*)localQuery;
    sKclCorrection = correction;
    sKclModel = NULL;
    sKclMovement.setSub(localEnd, localStart);
    sKclThickness = sKclMinThickness;
    copy<2>((void*)delegate.mFunction, (void*)data_00694760);
    field<s32>(&delegate, 0x0) = (s32)data_006F7BD8;
    delegate.mOwner = this;
    if (field<u8>(localQuery, 0x28) == 0) {
        f32 lineX = sKclLineStart.x - sKclLineEnd.x;
        f32 lineY = sKclLineStart.y - sKclLineEnd.y;
        f32 lineZ = sKclLineStart.z - sKclLineEnd.z;
        if (!(lineX * lineX + lineY * lineY + lineZ * lineZ > mResource->mSphereRadiusSq)) {
            visitPolygonsAt(&sKclLineStart, field<s32>(localQuery, 0x14), &delegate);
        } else {
            box.mMin.x = 3.40282347e38f;
            box.mMin.y = 3.40282347e38f;
            box.mMin.z = 3.40282347e38f;
            box.mMax.x = -3.40282347e38f;
            box.mMax.y = -3.40282347e38f;
            box.mMax.z = -3.40282347e38f;
            box.merge(&sKclLineStart);
            box.merge(&sKclLineEnd);
            visitPolygonsInBox((sead::Vector3f*)&box, &box.mMax, field<s32>(localQuery, 0x14), &delegate);
        }
    } else {
        sKclCodeMask = field<s32>(localQuery, 0x14);
        u16* polygonCacheList = mPolygonCacheList;
        u16* entry = &polygonCacheList[1];
        if (polygonCacheList[1] != 0) {
            do {
                KclPrism* kclPrism = &mData->mPrisms[*entry];
                mPrism = kclPrism;
                u16 attribute = kclPrism->mAttribute;
                if ((sKclCodeMask & lsl(1, attribute & 0x1F)) != 0) {
                    s32 slitKind = (u32)(attribute & 0xB000) >> 0xC;
                    if ((u8)sIsSlitOn == 0) {
                        if (slitKind == 8) goto L8D;
                    } else if (slitKind == 9) {
                        goto L8D;
                    }
                    delegate.invoke(this);
                }
            L8D:;
                nextPrism = entry[1];
                entry = &entry[1];
            } while (nextPrism != 0);
        }
    }
    return sKclIsHit;
}

KclShape::KclShape()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPrevPosition.x = 0.0f;
    mPrevPosition.y = 0.0f;
    mPrevPosition.z = 0.0f;
    mLastPosition.x = 0.0f;
    mLastPosition.y = 0.0f;
    mLastPosition.z = 0.0f;
    mAttribute = 0;
    mFlags = 0;
    mIsPlaced = false;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    unk4C = 0;
    unk50 = 0;
    mType = 0xC;
    mResource = NULL;
    mData = NULL;
    unk60 = 0;
    mAttributeOverride = 0x1F;
    mOwnerId = 0;
    mUserIndex = 0;
    mPrism = NULL;
    mPrismList = NULL;
    mVisitedPrisms.mCount = 0;
    mVisitedPrisms.mStartEnd.mNext = &mVisitedPrisms.mStartEnd;
    mVisitedPrisms.mStartEnd.mPrev = &mVisitedPrisms.mStartEnd;
    mVisitedPrisms.mOffset = 0;
    __aeabi_memclr((void*)mPolygonCache, 0x400);
    mPolygonCacheList = (u16*)((u8*)this + 0x86);
}

// The delegate's function for checkSphere.
void KclShape::checkSphereTriangle(KclShape* shape)
{
    s32 b100[41];
    f32 x17;
    f32 x20;
    f32 x22;
    f32 x;
    s32 outsideEdges;
    f32 normalY2;
    f32 normalZ2;
    f32 startHeight;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 normalX2;
    f32 endHeight;
    f32 heightSum;
    f32 edgeDistance;
    sead::Vector3f* edgeNormal;
    f32 maxHeightSq;
    SphereSweepQuery** statics;
    s32 wantsCorrection;
    ContactDelegate* contactDelegate;
    s32 v12;
    u16 normalIndex3;
    s32 normal2;
    u16 attribute;
    SphereSweepQuery* model2;
    u16 normalIndex4;
    sead::Vector3f* contactPosition2;
    sead::Vector3f* shapePosition;
    sead::Vector3f* contactPosition;
    f32 x103;
    ContactDelegate* contactDelegate2;
    bool isAccepted;
    SphereSweepQuery* query = sKclSphereQuery;
    field<s32>(b100, 0x58) = 0;
    field<s32>(b100, 0x5C) = 0;
    field<s32>(b100, 0x60) = 0;
    field<f32>(b100, 0x70) = 1.0f;
    ((KclTriangle*)((s32)b100 + 0x58))->set(mData, mPrism);
    field<s32>(b100, 0x70) = bits(sKclThickness);
    f32 moveLength = sKclMoveLength;
    field<s32>(b100, 0x4C) = (s32)&sKclMovement;
    field<s32>(b100, 0x3C) = (s32)b100 + 0x64;
    ((sead::Vector3f*)((s32)b100 + 8))->setSub(sKclSphereCenter, *(sead::Vector3f*)((s32)b100 + 0x64));
    f32 radius = sKclSphereRadius;
    f32 x5 = field<f32>(b100, 0x8);
    f32 centerY = field<f32>(b100, 0xC);
    f32 centerZ = field<f32>(b100, 0x10);
    field<f32>(b100, 0x2C) = 0.0f;
    field<f32>(b100, 0x30) = 0.0f;
    field<f32>(b100, 0x34) = 0.0f;
    u16 normalIndex = field<u16>(field<s32>(b100, 0x5C), 0x6);
    s32 normals = field<s32>(field<s32>(b100, 0x58), 0x4);
    s32 normal = normals + normalIndex * 0xC;
    u16 edgeNormalIndexA = field<u16>(field<s32>(b100, 0x5C), 0x8);
    s32 edgeNormalA = normals + edgeNormalIndexA * 0xC;
    u16 edgeNormalIndexB = field<u16>(field<s32>(b100, 0x5C), 0xA);
    sead::Vector3f* otherEdgeNormal = (sead::Vector3f*)(normals + edgeNormalIndexB * 0xC);
    u16 edgeNormalIndexC = field<u16>(field<s32>(b100, 0x5C), 0xC);
    s32 edgeNormalC = normals + edgeNormalIndexC * 0xC;
    ((sead::Vector3f*)((s32)b100 + 0x2C))->setSub(sKclSphereCenter, *(sead::Vector3f*)field<s32>(b100, 0x4C));
    ((sead::Vector3f*)((s32)b100 + 0x2C))->setSub(*(sead::Vector3f*)((s32)b100 + 0x2C), *(sead::Vector3f*)((s32)b100 + 0x64));
    f32 normalX = field<f32>(normal, 0x0);
    f32 normalY = field<f32>(normal, 0x4);
    f32 normalZ = field<f32>(normal, 0x8);
    if (field<f32>(b100, 0x2C) * normalX + field<f32>(b100, 0x30) * normalY + field<f32>(b100, 0x34) * normalZ < 0.0f) {
        statics = &sKclLineQuery;
        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
        if ((0 & 1) == 0) return;
    } else {
        f32 x21 = field<f32>(b100, 0x70);
        f32 maxDepth = moveLength + sKclSphereRadius * 2.0f;
        if (x21 > maxDepth) maxDepth = x21;
        f32 height = x5 * normalX + centerY * normalY + centerZ * normalZ;
        f32 depth = radius - height;
        if (depth != 0.0f) {
            if (0.0f > depth) {
                statics = &sKclLineQuery;
                field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                if ((0 & 1) == 0) return;
                goto L13E;
            }
            if (depth >= maxDepth) {
                statics = &sKclLineQuery;
                field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                if ((0 & 1) == 0) return;
                goto L13E;
            }
            f32 distanceA = x5 * field<f32>(edgeNormalA, 0x0) + centerY * field<f32>(edgeNormalA, 0x4) + centerZ * field<f32>(edgeNormalA, 0x8);
            if (radius < distanceA) {
                outsideEdges = 1;
            } else {
                x17 = x5 * otherEdgeNormal->x + centerY * otherEdgeNormal->y + centerZ * otherEdgeNormal->z;
                if (x17 > radius) {
                    outsideEdges = 2;
                } else {
                    x20 = x5 * field<f32>(edgeNormalC, 0x0) + centerY * field<f32>(edgeNormalC, 0x4) + centerZ * field<f32>(edgeNormalC, 0x8) - field<f32>(field<s32>(b100, 0x5C), 0x0);
                    if (!(x20 > radius)) goto LCE;
                    outsideEdges = 4;
                }
            }
            ((sead::Vector3f*)((s32)b100 + 0x88))->setSub(*(sead::Vector3f*)((s32)b100 + 0x2C), *(sead::Vector3f*)field<s32>(b100, 0x3C));
            ((sead::Vector3f*)((s32)b100 + 0x74))->setSub(sKclSphereCenter, *(sead::Vector3f*)field<s32>(b100, 0x3C));
            normalX2 = field<f32>(normal, 0x0);
            normalY2 = field<f32>(normal, 0x4);
            normalZ2 = field<f32>(normal, 0x8);
            startHeight = field<f32>(b100, 0x88) * normalX2 + field<f32>(b100, 0x8C) * normalY2 + field<f32>(b100, 0x90) * normalZ2;
            endX = field<f32>(b100, 0x74);
            endY = field<f32>(b100, 0x78);
            endZ = field<f32>(b100, 0x7C);
            if (!(startHeight > 0.0f)) startHeight = -startHeight;
            endHeight = endX * normalX2 + endY * normalY2 + endZ * normalZ2;
            if (!(endHeight > 0.0f)) endHeight = -endHeight;
            heightSum = startHeight + endHeight;
            if (heightSum > 0.0f) {
                copy<3>((void*)((s32)b100 + 64), (void*)field<s32>(b100, 0x4C));
                ((sead::Vector3f*)((s32)b100 + 64))->setMul(*(sead::Vector3f*)((s32)b100 + 64), -(endHeight / heightSum));
                ((sead::Vector3f*)((s32)b100 + 64))->setAdd(*(sead::Vector3f*)((s32)b100 + 64), sKclSphereCenter);
                ((sead::Vector3f*)((s32)b100 + 0x98))->setSub(*(sead::Vector3f*)((s32)b100 + 64), *(sead::Vector3f*)field<s32>(b100, 0x3C));
                f32 crossingX = field<f32>(b100, 0x98);
                f32 crossingY = field<f32>(b100, 0x9C);
                f32 crossingZ = field<f32>(b100, 0xA0);
                if ((outsideEdges & 1) == 0) {
                    if ((outsideEdges & 3) == 0) {
                        if ((outsideEdges & 7) == 0) goto LCE;
                        goto LC2;
                    }
                } else {
                    distanceA = crossingX * field<f32>(edgeNormalA, 0x0) + crossingY * field<f32>(edgeNormalA, 0x4) + crossingZ * field<f32>(edgeNormalA, 0x8);
                    if (distanceA > radius) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L13E;
                    }
                    if ((outsideEdges & 3) == 0) {
                        if ((outsideEdges & 7) == 0) goto LCE;
                        goto LC2;
                    }
                }
                x17 = crossingX * otherEdgeNormal->x + crossingY * otherEdgeNormal->y + crossingZ * otherEdgeNormal->z;
                if (x17 > radius) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L13E;
                }
                if ((outsideEdges & 7) == 0) goto LCE;
            LC2:;
                x20 = crossingX * field<f32>(edgeNormalC, 0x0) + crossingY * field<f32>(edgeNormalC, 0x4) + crossingZ * field<f32>(edgeNormalC, 0x8) - field<f32>(field<s32>(b100, 0x5C), 0x0);
                if (x20 > radius) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L13E;
                }
            }
        LCE:;
            if (!(distanceA > x17)) {
                if (!(distanceA > x20)) {
                    if (!(x20 < x17)) {
                        edgeDistance = x20;
                        edgeNormal = (sead::Vector3f*)edgeNormalC;
                    } else {
                        edgeDistance = x17;
                        x17 = x20;
                        edgeNormal = otherEdgeNormal;
                        otherEdgeNormal = (sead::Vector3f*)edgeNormalC;
                    }
                } else {
                    edgeDistance = x17;
                    x17 = distanceA;
                    edgeNormal = otherEdgeNormal;
                    otherEdgeNormal = (sead::Vector3f*)edgeNormalA;
                }
            } else if (!(distanceA > x20)) {
                edgeDistance = x20;
                x17 = distanceA;
                edgeNormal = (sead::Vector3f*)edgeNormalC;
                otherEdgeNormal = (sead::Vector3f*)edgeNormalA;
            } else {
                edgeDistance = distanceA;
                edgeNormal = (sead::Vector3f*)edgeNormalA;
                if (!(x17 > x20)) {
                    x17 = x20;
                    otherEdgeNormal = (sead::Vector3f*)edgeNormalC;
                }
            }
            if (!(edgeDistance <= 0.0f)) {
                f32 cosine = edgeNormal->x * otherEdgeNormal->x + edgeNormal->y * otherEdgeNormal->y + edgeNormal->z * otherEdgeNormal->z;
                if (cosine * edgeDistance > x17) {
                    maxHeightSq = radius * radius - edgeDistance * edgeDistance;
                } else {
                    f32 minusSineSq = cosine * cosine - 1.0f;
                    if (minusSineSq >= -1.1920929e-7f) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L13E;
                    }
                    f32 weight = (cosine * x17 - edgeDistance) / minusSineSq;
                    ((sead::Vector3f*)((s32)b100 + 8))->setMul(*edgeNormal, weight);
                    copy<3>((void*)((s32)b100 + 0x38), (void*)((s32)b100 + 8));
                    ((sead::Vector3f*)((s32)b100 + 0x44))->setMul(*otherEdgeNormal, x17 - weight * cosine);
                    copy<3>((void*)((s32)b100 + 0x18), (void*)((s32)b100 + 0x44));
                    ((sead::Vector3f*)b100)->setAdd(*(sead::Vector3f*)((s32)b100 + 0x38), *(sead::Vector3f*)((s32)b100 + 0x18));
                    f32 cornerX = field<f32>(b100, 0x0);
                    f32 cornerY = field<f32>(b100, 0x4);
                    f32 cornerZ = field<f32>(b100, 0x8);
                    maxHeightSq = radius * radius - (cornerX * cornerX + cornerY * cornerY + cornerZ * cornerZ);
                    if (maxHeightSq <= 0.0f) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L13E;
                    }
                }
                if (height * height > maxHeightSq) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L13E;
                }
                depth = __builtin_sqrtf(maxHeightSq) - height;
            }
        }
        if (!(depth <= 0.0f)) {
            x22 = depth;
            statics = &sKclLineQuery;
            field<u8>(statics, 0x6C) = 1 | field<u8>(statics, 0x6C);
            if ((1 & 1) == 0) return;
        } else {
            statics = &sKclLineQuery;
            field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
            if ((0 & 1) == 0) return;
        }
    }
L13E:;
    if (!statics[12]) {
        wantsCorrection = 0;
        contactDelegate = query->mContactDelegate;
        v12 = 0;
        if ((u32)(s32)contactDelegate == (u32)v12) goto L1E2;
    } else {
        wantsCorrection = 1;
        contactDelegate = query->mContactDelegate;
        v12 = 0;
        if ((u32)(s32)contactDelegate == (u32)v12) {
            if (wantsCorrection == 0) goto L1E2;
            u16 normalIndex2 = field<u16>(field<s32>(b100, 0x5C), 0x6);
            ((sead::Vector3f*)((s32)b100 + 0xC))->setMul(*(sead::Vector3f*)(field<s32>(field<s32>(b100, 0x58), 0x4) + normalIndex2 * 0xC), x22);
            copy<3>(b100, (void*)((s32)b100 + 0xC));
            SphereSweepQuery* model = statics[13];
            if (!model || (field<u8>(model, 0xA8) & 6) == 0) goto L1DF;
            transformVector((sead::Vector3f*)b100, (sead::Matrix33f*)((u8*)model + 0x84), (sead::Vector3f*)b100);
            goto L1DF;
        }
    }
    field<u16>(b100, 0x0) = 0x1F;
    field<s32>(b100, 0x10) = (s32)data_006F0F80;
    field<s32>(b100, 0x0) = 0x1F;
    attribute = field<u16>(b100, 0x0);
    field<s32>(b100, 0x34) = 0;
    field<s32>(b100, 0x38) = 0;
    field<u16>(b100, 0x30) = attribute;
    field<s32>(b100, 0x40) = 0;
    field<s32>(b100, 0x44) = 0;
    field<u8>(b100, 0x48) = 0;
    field<f32>(b100, 0x2C) = x22;
    normalIndex3 = field<u16>(field<s32>(b100, 0x5C), 0x6);
    normal2 = field<s32>(field<s32>(b100, 0x58), 0x4) + normalIndex3 * 0xC;
    field<s32>(b100, 0x14) = field<s32>(normal2, 0x0);
    field<s32>(b100, 0x18) = field<s32>(normal2, 0x4);
    field<s32>(b100, 0x1C) = field<s32>(normal2, 0x8);
    field<u16>(b100, 0x30) = (0x1F & ~mAttributeOverride) == 0 ? field<u16>(field<s32>(b100, 0x5C), 0xE) : mAttributeOverride;
    normalIndex4 = field<u16>(field<s32>(b100, 0x5C), 0x6);
    ((sead::Vector3f*)((s32)b100 + 0x8C))->setMul(*(sead::Vector3f*)(field<s32>(field<s32>(b100, 0x58), 0x4) + normalIndex4 * 0xC), flt((s32)statics[5]) - x22);
    copy<3>((void*)((s32)b100 + 0x74), (void*)((s32)b100 + 0x8C));
    ((sead::Vector3f*)((s32)b100 + 4))->setSub(*(sead::Vector3f*)&statics[2], *(sead::Vector3f*)((s32)b100 + 0x74));
    copy<3>((void*)((s32)b100 + 32), (void*)((s32)b100 + 4));
    field<s32>(b100, 0x38) = mOwnerId;
    field<s32>(b100, 0x40) = mUserIndex;
    model2 = statics[13];
    if (!model2) {
        contactPosition = (sead::Vector3f*)((s32)b100 + 32);
        shapePosition = &shape->mPosition;
        contactPosition2 = contactPosition;
    } else {
        if ((field<u8>(model2, 0xA8) & 6) != 0) {
            transformVector((sead::Vector3f*)((s32)b100 + 0x8C), (sead::Matrix33f*)((u8*)model2 + 0x84), (sead::Vector3f*)((s32)b100 + 0x14));
            f32 worldNormalX = field<f32>(b100, 0x8C);
            f32 worldNormalY = field<f32>(b100, 0x90);
            f32 worldNormalZ = field<f32>(b100, 0x94);
            f32 length = __builtin_sqrtf(worldNormalX * worldNormalX + worldNormalY * worldNormalY + worldNormalZ * worldNormalZ);
            if (length > 0.0f) {
                f32 scale = 1.0f / length;
                field<f32>(b100, 0x14) = worldNormalX * scale;
                field<f32>(b100, 0x18) = worldNormalY * scale;
                field<f32>(b100, 0x1C) = worldNormalZ * scale;
            }
            if (length != 0.0f) field<f32>(b100, 0x2C) = field<f32>(b100, 0x2C) / length;
            transformVector((sead::Vector3f*)((s32)b100 + 32), (sead::Matrix33f*)((u8*)model2 + 0x3C), (sead::Vector3f*)((s32)b100 + 32));
        }
        contactPosition2 = (sead::Vector3f*)((s32)b100 + 32);
        shapePosition = (sead::Vector3f*)&model2->mCorrection->y;
        contactPosition = contactPosition2;
    }
    x103 = func_00115C54(contactPosition2, contactPosition, shapePosition);
    contactDelegate2 = query->mContactDelegate;
    isAccepted = contactDelegate2->invoke((ContactInfo*)((s32)b100 + 16));
    if (!isAccepted) return;
    if (wantsCorrection == 0) goto L1E2;
    ((sead::Vector3f*)((s32)b100 + 128))->setMul(*(sead::Vector3f*)((s32)b100 + 0x14), field<f32>(b100, 0x2C));
    copy<3>(b100, (void*)((s32)b100 + 128));
L1DF:;
    ((sead::BoundBox3f*)statics[12])->merge((sead::Vector3f*)b100);
L1E2:;
    field<u8>(statics, 0x6D) = 1;
}

// checkSphereTriangle for queries with mIgnoresSideHits.
void KclShape::checkSphereTriangleNoSides(KclShape* shape)
{
    s32 b118[45];
    f32 x17;
    f32 x20;
    f32 x22;
    f32 x;
    s32 outsideEdges;
    f32 startHeight;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 normalX2;
    f32 normalY2;
    f32 normalZ2;
    f32 endHeight;
    f32 heightSum;
    f32 edgeDistance;
    sead::Vector3f* edgeNormal;
    f32 maxHeightSq;
    SphereSweepQuery** statics;
    s32 wantsCorrection;
    ContactDelegate* contactDelegate;
    s32 v12;
    u16 normalIndex3;
    s32 normal2;
    u16 attribute;
    SphereSweepQuery* model2;
    u16 normalIndex4;
    sead::Vector3f* contactPosition2;
    sead::Vector3f* shapePosition;
    sead::Vector3f* contactPosition;
    f32 x104;
    ContactDelegate* contactDelegate2;
    bool isAccepted;
    sead::Vector3f* correction;
    SphereSweepQuery* correctionBox;
    SphereSweepQuery* query = sKclSphereQuery;
    field<s32>(b118, 0x80) = 0;
    field<s32>(b118, 0x84) = 0;
    field<s32>(b118, 0x88) = 0;
    field<f32>(b118, 0x98) = 1.0f;
    ((KclTriangle*)((s32)b118 + 128))->set(mData, mPrism);
    field<s32>(b118, 0x98) = bits(sKclThickness);
    f32 moveLength = sKclMoveLength;
    field<s32>(b118, 0x28) = (s32)&sKclMovement;
    field<s32>(b118, 0x4C) = (s32)b118 + 0x8C;
    ((sead::Vector3f*)((s32)b118 + 0x14))->setSub(sKclSphereCenter, *(sead::Vector3f*)((s32)b118 + 0x8C));
    f32 radius = sKclSphereRadius;
    f32 x5 = field<f32>(b118, 0x14);
    f32 centerY = field<f32>(b118, 0x18);
    f32 centerZ = field<f32>(b118, 0x1C);
    field<f32>(b118, 0x40) = 0.0f;
    field<f32>(b118, 0x44) = 0.0f;
    field<f32>(b118, 0x48) = 0.0f;
    u16 normalIndex = field<u16>(field<s32>(b118, 0x84), 0x6);
    s32 normals = field<s32>(field<s32>(b118, 0x80), 0x4);
    s32 normal = normals + normalIndex * 0xC;
    u16 edgeNormalIndexA = field<u16>(field<s32>(b118, 0x84), 0x8);
    s32 edgeNormalA = normals + edgeNormalIndexA * 0xC;
    u16 edgeNormalIndexB = field<u16>(field<s32>(b118, 0x84), 0xA);
    sead::Vector3f* otherEdgeNormal = (sead::Vector3f*)(normals + edgeNormalIndexB * 0xC);
    u16 edgeNormalIndexC = field<u16>(field<s32>(b118, 0x84), 0xC);
    s32 edgeNormalC = normals + edgeNormalIndexC * 0xC;
    ((sead::Vector3f*)((s32)b118 + 64))->setSub(sKclSphereCenter, *(sead::Vector3f*)field<s32>(b118, 0x28));
    ((sead::Vector3f*)((s32)b118 + 64))->setSub(*(sead::Vector3f*)((s32)b118 + 64), *(sead::Vector3f*)((s32)b118 + 0x8C));
    f32 normalX = field<f32>(normal, 0x0);
    f32 normalY = field<f32>(normal, 0x4);
    f32 normalZ = field<f32>(normal, 0x8);
    if (field<f32>(b118, 0x40) * normalX + field<f32>(b118, 0x44) * normalY + field<f32>(b118, 0x48) * normalZ < 0.0f) {
        statics = &sKclLineQuery;
        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
        if ((0 & 1) == 0) return;
    } else {
        f32 x21 = field<f32>(b118, 0x98);
        f32 maxDepth = moveLength + sKclSphereRadius * 2.0f;
        if (x21 > maxDepth) maxDepth = x21;
        f32 height = x5 * normalX + centerY * normalY + centerZ * normalZ;
        f32 depth = radius - height;
        if (depth != 0.0f) {
            if (0.0f > depth) {
                statics = &sKclLineQuery;
                field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                if ((0 & 1) == 0) return;
                goto L145;
            }
            if (depth >= maxDepth) {
                statics = &sKclLineQuery;
                field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                if ((0 & 1) == 0) return;
                goto L145;
            }
            f32 distanceA = x5 * field<f32>(edgeNormalA, 0x0) + centerY * field<f32>(edgeNormalA, 0x4) + centerZ * field<f32>(edgeNormalA, 0x8);
            if (radius < distanceA) {
                outsideEdges = 1;
            } else {
                x17 = x5 * otherEdgeNormal->x + centerY * otherEdgeNormal->y + centerZ * otherEdgeNormal->z;
                if (x17 > radius) {
                    outsideEdges = 2;
                } else {
                    x20 = x5 * field<f32>(edgeNormalC, 0x0) + centerY * field<f32>(edgeNormalC, 0x4) + centerZ * field<f32>(edgeNormalC, 0x8) - field<f32>(field<s32>(b118, 0x84), 0x0);
                    if (!(x20 > radius)) goto LCB;
                    outsideEdges = 4;
                }
            }
            ((sead::Vector3f*)((s32)b118 + 0x6C))->setSub(*(sead::Vector3f*)((s32)b118 + 64), *(sead::Vector3f*)field<s32>(b118, 0x4C));
            ((sead::Vector3f*)((s32)b118 + 0x60))->setSub(sKclSphereCenter, *(sead::Vector3f*)field<s32>(b118, 0x4C));
            normalX2 = field<f32>(normal, 0x0);
            normalY2 = field<f32>(normal, 0x4);
            normalZ2 = field<f32>(normal, 0x8);
            startHeight = field<f32>(b118, 0x6C) * normalX2 + field<f32>(b118, 0x70) * normalY2 + field<f32>(b118, 0x74) * normalZ2;
            endX = field<f32>(b118, 0x60);
            endY = field<f32>(b118, 0x64);
            endZ = field<f32>(b118, 0x68);
            if (!(startHeight > 0.0f)) startHeight = -startHeight;
            endHeight = endX * normalX2 + endY * normalY2 + endZ * normalZ2;
            if (!(endHeight > 0.0f)) endHeight = -endHeight;
            heightSum = startHeight + endHeight;
            if (heightSum > 0.0f) {
                copy<3>((void*)((s32)b118 + 0x50), (void*)field<s32>(b118, 0x28));
                ((sead::Vector3f*)((s32)b118 + 0x50))->setMul(*(sead::Vector3f*)((s32)b118 + 0x50), -(endHeight / heightSum));
                ((sead::Vector3f*)((s32)b118 + 0x50))->setAdd(*(sead::Vector3f*)((s32)b118 + 0x50), sKclSphereCenter);
                ((sead::Vector3f*)((s32)b118 + 0xA4))->setSub(*(sead::Vector3f*)((s32)b118 + 0x50), *(sead::Vector3f*)field<s32>(b118, 0x4C));
                f32 crossingX = field<f32>(b118, 0xA4);
                f32 crossingY = field<f32>(b118, 0xA8);
                f32 crossingZ = field<f32>(b118, 0xAC);
                if ((outsideEdges & 1) == 0) {
                    if ((outsideEdges & 3) == 0) {
                        if ((outsideEdges & 7) == 0) goto LCB;
                        goto LBF;
                    }
                } else {
                    distanceA = crossingX * field<f32>(edgeNormalA, 0x0) + crossingY * field<f32>(edgeNormalA, 0x4) + crossingZ * field<f32>(edgeNormalA, 0x8);
                    if (distanceA > radius) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L145;
                    }
                    if ((outsideEdges & 3) == 0) {
                        if ((outsideEdges & 7) == 0) goto LCB;
                        goto LBF;
                    }
                }
                x17 = crossingX * otherEdgeNormal->x + crossingY * otherEdgeNormal->y + crossingZ * otherEdgeNormal->z;
                if (x17 > radius) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L145;
                }
                if ((outsideEdges & 7) == 0) goto LCB;
            LBF:;
                x20 = crossingX * field<f32>(edgeNormalC, 0x0) + crossingY * field<f32>(edgeNormalC, 0x4) + crossingZ * field<f32>(edgeNormalC, 0x8) - field<f32>(field<s32>(b118, 0x84), 0x0);
                if (x20 > radius) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L145;
                }
            }
        LCB:;
            if (!(distanceA > x17)) {
                if (!(distanceA > x20)) {
                    if (!(x20 < x17)) {
                        edgeDistance = x20;
                        edgeNormal = (sead::Vector3f*)edgeNormalC;
                    } else {
                        edgeDistance = x17;
                        x17 = x20;
                        edgeNormal = otherEdgeNormal;
                        otherEdgeNormal = (sead::Vector3f*)edgeNormalC;
                    }
                } else {
                    edgeDistance = x17;
                    x17 = distanceA;
                    edgeNormal = otherEdgeNormal;
                    otherEdgeNormal = (sead::Vector3f*)edgeNormalA;
                }
            } else if (!(distanceA > x20)) {
                edgeDistance = x20;
                x17 = distanceA;
                edgeNormal = (sead::Vector3f*)edgeNormalC;
                otherEdgeNormal = (sead::Vector3f*)edgeNormalA;
            } else {
                edgeDistance = distanceA;
                edgeNormal = (sead::Vector3f*)edgeNormalA;
                if (!(x17 > x20)) {
                    x17 = x20;
                    otherEdgeNormal = (sead::Vector3f*)edgeNormalC;
                }
            }
            if (!(edgeDistance <= 0.0f)) {
                f32 cosine = edgeNormal->x * otherEdgeNormal->x + edgeNormal->y * otherEdgeNormal->y + edgeNormal->z * otherEdgeNormal->z;
                if (!(cosine * edgeDistance > x17)) {
                    f32 minusSineSq = cosine * cosine - 1.0f;
                    if (minusSineSq >= -1.1920929e-7f) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L145;
                    }
                    f32 weight = (cosine * x17 - edgeDistance) / minusSineSq;
                    ((sead::Vector3f*)((s32)b118 + 8))->setMul(*edgeNormal, weight);
                    copy<3>((void*)((s32)b118 + 0x34), (void*)((s32)b118 + 8));
                    ((sead::Vector3f*)((s32)b118 + 32))->setMul(*otherEdgeNormal, x17 - weight * cosine);
                    copy<3>((void*)((s32)b118 + 0x14), (void*)((s32)b118 + 32));
                    ((sead::Vector3f*)((s32)b118 + 32))->setAdd(*(sead::Vector3f*)((s32)b118 + 0x34), *(sead::Vector3f*)((s32)b118 + 0x14));
                    f32 cornerX = field<f32>(b118, 0x20);
                    f32 cornerY = field<f32>(b118, 0x24);
                    f32 cornerZ = field<f32>(b118, 0x28);
                    f32 cornerDistanceSq = cornerX * cornerX + cornerY * cornerY + cornerZ * cornerZ;
                    maxHeightSq = radius * radius - cornerDistanceSq;
                    if (maxHeightSq <= 0.0f) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L145;
                    }
                    if (cornerDistanceSq > height * height * 2.0f) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L145;
                    }
                } else {
                    if (edgeDistance > height) {
                        statics = &sKclLineQuery;
                        field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                        if ((0 & 1) == 0) return;
                        goto L145;
                    }
                    maxHeightSq = radius * radius - edgeDistance * edgeDistance;
                }
                if (height * height > maxHeightSq) {
                    statics = &sKclLineQuery;
                    field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
                    if ((0 & 1) == 0) return;
                    goto L145;
                }
                depth = __builtin_sqrtf(maxHeightSq) - height;
            }
        }
        if (!(depth <= 0.0f)) {
            x22 = depth;
            statics = &sKclLineQuery;
            field<u8>(statics, 0x6C) = 1 | field<u8>(statics, 0x6C);
            if ((1 & 1) == 0) return;
        } else {
            statics = &sKclLineQuery;
            field<u8>(statics, 0x6C) = 0 | field<u8>(statics, 0x6C);
            if ((0 & 1) == 0) return;
        }
    }
L145:;
    if (!statics[12]) {
        wantsCorrection = 0;
        contactDelegate = query->mContactDelegate;
        v12 = 0;
        if ((u32)(s32)contactDelegate == (u32)v12) goto L1EA;
    } else {
        wantsCorrection = 1;
        contactDelegate = query->mContactDelegate;
        v12 = 0;
        if ((u32)(s32)contactDelegate == (u32)v12) {
            if (wantsCorrection == 0) goto L1EA;
            u16 normalIndex2 = field<u16>(field<s32>(b118, 0x84), 0x6);
            ((sead::Vector3f*)((s32)b118 + 0xC))->setMul(*(sead::Vector3f*)(field<s32>(field<s32>(b118, 0x80), 0x4) + normalIndex2 * 0xC), x22);
            copy<3>(b118, (void*)((s32)b118 + 0xC));
            SphereSweepQuery* model = statics[13];
            if (model && (field<u8>(model, 0xA8) & 6) != 0) transformVector((sead::Vector3f*)b118, (sead::Matrix33f*)((u8*)model + 0x84), (sead::Vector3f*)b118);
            correctionBox = statics[12];
            correction = (sead::Vector3f*)b118;
            goto L1E9;
        }
    }
    field<u16>(b118, 0x0) = 0x1F;
    field<s32>(b118, 0x38) = (s32)data_006F0F80;
    field<s32>(b118, 0x0) = 0x1F;
    attribute = field<u16>(b118, 0x0);
    field<s32>(b118, 0x5C) = 0;
    field<s32>(b118, 0x60) = 0;
    field<u16>(b118, 0x58) = attribute;
    field<s32>(b118, 0x68) = 0;
    field<s32>(b118, 0x6C) = 0;
    field<u8>(b118, 0x70) = 0;
    field<f32>(b118, 0x54) = x22;
    normalIndex3 = field<u16>(field<s32>(b118, 0x84), 0x6);
    normal2 = field<s32>(field<s32>(b118, 0x80), 0x4) + normalIndex3 * 0xC;
    field<s32>(b118, 0x3C) = field<s32>(normal2, 0x0);
    field<s32>(b118, 0x40) = field<s32>(normal2, 0x4);
    field<s32>(b118, 0x44) = field<s32>(normal2, 0x8);
    field<u16>(b118, 0x58) = (0x1F & ~mAttributeOverride) == 0 ? field<u16>(field<s32>(b118, 0x84), 0xE) : mAttributeOverride;
    normalIndex4 = field<u16>(field<s32>(b118, 0x84), 0x6);
    ((sead::Vector3f*)((s32)b118 + 32))->setMul(*(sead::Vector3f*)(field<s32>(field<s32>(b118, 0x80), 0x4) + normalIndex4 * 0xC), flt((s32)statics[5]) - x22);
    copy<3>((void*)((s32)b118 + 4), (void*)((s32)b118 + 32));
    ((sead::Vector3f*)((s32)b118 + 32))->setSub(*(sead::Vector3f*)&statics[2], *(sead::Vector3f*)((s32)b118 + 4));
    copy<3>((void*)((s32)b118 + 0x48), (void*)((s32)b118 + 32));
    field<s32>(b118, 0x60) = mOwnerId;
    field<s32>(b118, 0x68) = mUserIndex;
    model2 = statics[13];
    if (!model2) {
        contactPosition = (sead::Vector3f*)((s32)b118 + 0x48);
        shapePosition = &shape->mPosition;
        contactPosition2 = contactPosition;
    } else {
        if ((field<u8>(model2, 0xA8) & 6) != 0) {
            transformVector((sead::Vector3f*)((s32)b118 + 32), (sead::Matrix33f*)((u8*)model2 + 0x84), (sead::Vector3f*)((s32)b118 + 0x3C));
            f32 worldNormalX = field<f32>(b118, 0x20);
            f32 worldNormalY = field<f32>(b118, 0x24);
            f32 worldNormalZ = field<f32>(b118, 0x28);
            f32 length = __builtin_sqrtf(worldNormalX * worldNormalX + worldNormalY * worldNormalY + worldNormalZ * worldNormalZ);
            if (length > 0.0f) {
                f32 scale = 1.0f / length;
                field<f32>(b118, 0x3C) = worldNormalX * scale;
                field<f32>(b118, 0x40) = worldNormalY * scale;
                field<f32>(b118, 0x44) = worldNormalZ * scale;
            }
            if (length != 0.0f) field<f32>(b118, 0x54) = field<f32>(b118, 0x54) / length;
            transformVector((sead::Vector3f*)((s32)b118 + 0x48), (sead::Matrix33f*)((u8*)model2 + 0x3C), (sead::Vector3f*)((s32)b118 + 0x48));
        }
        contactPosition2 = (sead::Vector3f*)((s32)b118 + 0x48);
        shapePosition = (sead::Vector3f*)&model2->mCorrection->y;
        contactPosition = contactPosition2;
    }
    x104 = func_00115C54(contactPosition2, contactPosition, shapePosition);
    contactDelegate2 = query->mContactDelegate;
    isAccepted = contactDelegate2->invoke((ContactInfo*)((s32)b118 + 0x38));
    if (!isAccepted) return;
    if (wantsCorrection == 0) goto L1EA;
    ((sead::Vector3f*)((s32)b118 + 0x1C))->setMul(*(sead::Vector3f*)((s32)b118 + 0x3C), field<f32>(b118, 0x54));
    copy<3>((void*)((s32)b118 + 16), (void*)((s32)b118 + 0x1C));
    correction = (sead::Vector3f*)((s32)b118 + 16);
    correctionBox = statics[12];
L1E9:;
    ((sead::BoundBox3f*)correctionBox)->merge(correction);
L1EA:;
    field<u8>(statics, 0x6D) = 1;
}
