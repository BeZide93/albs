#include "Collision/DynamicMeshNormals.hpp"

#include "Collision/ClipTriangle.hpp"
#include "Collision/DynamicMeshCorner.hpp"
#include "Collision/DynamicMeshCornerList.hpp"
#include "Collision/DynamicMeshIndex.hpp"
#include "Collision/DynamicMeshIndexList.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_00709CFC;
extern s32 data_00709D00;
extern s32 data_00709D04;
extern sead::BoundBox3f sNoNormalBounds;
extern DynamicMeshIndexList sCornersToSmooth;
extern DynamicMeshIndex* data_00733694;
extern u8 data_00733698[];
extern DynamicMeshCornerList sNearCorners;
extern DynamicMeshCorner* data_00733AA0;
extern u8 data_00733AA4[];

// Gives the corners of different triangles that lie at the same place one normal, in the middle of theirs.
void DynamicMesh::smoothNormals(f32 maxDistanceSq)
{
    s32 bb0[29];
    f32 x17;
    f32 x18;
    f32 x19;
    f32 x;
    s32 nextCorner;
    s32 nextTriangle;
    s32 triangleNum = mTriangleNum;
    if (triangleNum != 0) {
        if ((data_00709D04 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709D04) != 0) {
            sNoNormalBounds.mMin.x = 3.40282347e38f;
            sNoNormalBounds.mMin.y = 3.40282347e38f;
            sNoNormalBounds.mMin.z = 3.40282347e38f;
            sNoNormalBounds.mMax.x = -3.40282347e38f;
            sNoNormalBounds.mMax.y = -3.40282347e38f;
            sNoNormalBounds.mMax.z = -3.40282347e38f;
        }
        field<f32>(bb0, 0x0) = 3.40282347e38f;
        field<f32>(bb0, 0x4) = 3.40282347e38f;
        field<f32>(bb0, 0x8) = 3.40282347e38f;
        field<f32>(bb0, 0xC) = -3.40282347e38f;
        field<f32>(bb0, 0x10) = -3.40282347e38f;
        field<f32>(bb0, 0x14) = -3.40282347e38f;
        memcpy(bb0, (void*)&sNoNormalBounds, 0x18);
        s32 cornerNum = triangleNum * 3;
        if ((data_00709D00 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709D00) != 0) {
            sCornersToSmooth.mNumMax = 0x100;
            data_00733694 = (DynamicMeshIndex*)data_00733698;
            sCornersToSmooth.mNum = 0;
        }
        memcpy(data_00733694, (void*)sIndexTable, 0x400);
        if ((u32)sCornersToSmooth.mNumMax >= (u32)cornerNum) sCornersToSmooth.mNum = cornerNum;
        if ((data_00709CFC & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709CFC) != 0) {
            sNearCorners.mNumMax = 128;
            data_00733AA0 = (DynamicMeshCorner*)data_00733AA4;
            sNearCorners.mNum = 0;
        }
        field<s32>(bb0, 0x24) = 0;
        if (triangleNum > 0) {
            field<s32>(bb0, 0x54) = (s32)bb0 + 0xC;
            do {
                s32 triangleIndex = field<s32>(bb0, 0x24);
                field<s32>(bb0, 0x50) = (s32)((u32)mTriangleNum > (u32)triangleIndex ? &mTriangles[triangleIndex] : mTriangles);
                field<s32>(bb0, 0x38) = 0;
                s32 triangleIndex2 = field<s32>(bb0, 0x24);
                field<s32>(bb0, 0x40) = triangleIndex2 * 3;
                s32 triangleIndex3 = field<s32>(bb0, 0x24);
                field<s32>(bb0, 0x4C) = triangleIndex3 * 9;
                do {
                    s32 cornerIndex = field<s32>(bb0, 0x38);
                    DynamicMeshIndex* index = data_00733694;
                    s32 meshCorner = field<s32>(bb0, 0x40) + cornerIndex;
                    if ((u32)sCornersToSmooth.mNum > (u32)meshCorner) index = &index[meshCorner];
                    if (index->mIndex >= 0) {
                        s32 cornerWord = cornerIndex * 3;
                        field<s32>(bb0, 0x28) = cornerWord;
                        s32 cornerPosition = field<s32>(bb0, 0x50) + (cornerWord << 2);
                        s32 triangleIndex4 = field<s32>(bb0, 0x24);
                        sNearCorners.mNum = 0;
                        s32 otherTriangle = triangleIndex4 + 1;
                        if (otherTriangle < triangleNum) {
                            do {
                                DynamicMeshTriangle* other = (u32)mTriangleNum <= (u32)otherTriangle ? mTriangles : &mTriangles[otherTriangle];
                                s32 otherFirstCorner = otherTriangle * 3;
                                s32 otherTriangleWord = otherTriangle * 9;
                                for (s32 i = 0; i < 3; i++) {
                                    s32 otherMeshCorner = otherFirstCorner + i;
                                    DynamicMeshIndex* otherIndex = data_00733694;
                                    if ((u32)sCornersToSmooth.mNum > (u32)otherMeshCorner) otherIndex = &otherIndex[otherMeshCorner];
                                    if (otherIndex->mIndex >= 0) {
                                        s32 otherCornerWord = i * 3;
                                        s32 otherPosition = (s32)((u8*)other + otherCornerWord * 4);
                                        f32 distanceX = field<f32>(cornerPosition, 0x0) - field<f32>(otherPosition, 0x0);
                                        f32 distanceY = field<f32>(cornerPosition, 0x4) - field<f32>(otherPosition, 0x4);
                                        f32 distanceZ = field<f32>(cornerPosition, 0x8) - field<f32>(otherPosition, 0x8);
                                        if (distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ < maxDistanceSq) {
                                            DynamicMeshTriangle* normals = mNormals;
                                            f32 minX = field<f32>(bb0, 0x0);
                                            if ((u32)mNormalNum > (u32)otherTriangle) normals = (DynamicMeshTriangle*)((u8*)normals + otherTriangleWord * 4);
                                            s32 otherNormal = (s32)((u8*)normals + otherCornerWord * 4);
                                            f32 otherX = field<f32>(otherNormal, 0x0);
                                            s32 nearCorner = (u16)otherTriangle | i << 16;
                                            if (minX > otherX) minX = otherX;
                                            field<f32>(bb0, 0x0) = minX;
                                            f32 otherY = field<f32>(otherNormal, 0x4);
                                            f32 minY = field<f32>(bb0, 0x4);
                                            if (minY > otherY) minY = otherY;
                                            field<f32>(bb0, 0x4) = minY;
                                            f32 otherZ = field<f32>(otherNormal, 0x8);
                                            f32 x20 = field<f32>(bb0, 0x8);
                                            if (x20 > otherZ) x20 = otherZ;
                                            field<f32>(bb0, 0x8) = x20;
                                            f32 x21 = field<f32>(otherNormal, 0x0);
                                            f32 maxX = field<f32>(bb0, 0xC);
                                            if (!(maxX > x21)) maxX = x21;
                                            field<f32>(bb0, 0xC) = maxX;
                                            f32 otherY2 = field<f32>(otherNormal, 0x4);
                                            f32 maxY = field<f32>(bb0, 0x10);
                                            if (!(maxY > otherY2)) maxY = otherY2;
                                            field<f32>(bb0, 0x10) = maxY;
                                            f32 otherZ2 = field<f32>(otherNormal, 0x8);
                                            f32 maxZ = field<f32>(bb0, 0x14);
                                            if (!(maxZ > otherZ2)) maxZ = otherZ2;
                                            field<f32>(bb0, 0x14) = maxZ;
                                            s32 nearNum = sNearCorners.mNum;
                                            if (nearNum < sNearCorners.mNumMax) {
                                                field<s32>(data_00733AA0, nearNum * 4) = nearCorner;
                                                sNearCorners.mNum++;
                                            }
                                        }
                                    }
                                }
                                otherTriangle++;
                            } while (triangleNum > otherTriangle);
                            if (sNearCorners.mNum != 0) {
                                DynamicMeshTriangle* normals2 = mNormals;
                                f32 minX2 = field<f32>(bb0, 0x0);
                                if ((u32)mNormalNum > (u32)field<s32>(bb0, 0x24)) normals2 = (DynamicMeshTriangle*)((u8*)normals2 + field<s32>(bb0, 0x4C) * 4);
                                s32 ownNormal = (s32)((u8*)normals2 + field<s32>(bb0, 0x28) * 4);
                                f32 ownX = field<f32>(ownNormal, 0x0);
                                if (minX2 > ownX) minX2 = ownX;
                                field<f32>(bb0, 0x0) = minX2;
                                f32 ownY = field<f32>(ownNormal, 0x4);
                                f32 minY2 = field<f32>(bb0, 0x4);
                                if (minY2 > ownY) minY2 = ownY;
                                field<f32>(bb0, 0x4) = minY2;
                                f32 minZ2 = field<f32>(ownNormal, 0x8);
                                f32 x32 = field<f32>(bb0, 0x8);
                                if (!(x32 > minZ2)) minZ2 = x32;
                                field<f32>(bb0, 0x8) = minZ2;
                                f32 maxX2 = field<f32>(ownNormal, 0x0);
                                f32 x34 = field<f32>(bb0, 0xC);
                                if (x34 > maxX2) maxX2 = x34;
                                field<f32>(bb0, 0xC) = maxX2;
                                f32 maxY2 = field<f32>(ownNormal, 0x4);
                                f32 x36 = field<f32>(bb0, 0x10);
                                if (x36 > maxY2) maxY2 = x36;
                                field<f32>(bb0, 0x10) = maxY2;
                                f32 maxZ2 = field<f32>(ownNormal, 0x8);
                                f32 x38 = field<f32>(bb0, 0x14);
                                if (x38 > maxZ2) maxZ2 = x38;
                                field<f32>(bb0, 0x14) = maxZ2;
                                ((sead::Vector3f*)((s32)bb0 + 0x58))->setAdd(*(sead::Vector3f*)bb0, *(sead::Vector3f*)field<s32>(bb0, 0x54));
                                f32 sumX = field<f32>(bb0, 0x58);
                                f32 sumY = field<f32>(bb0, 0x5C);
                                f32 sumZ = field<f32>(bb0, 0x60);
                                f32 length = __builtin_sqrtf(sumX * sumX + sumY * sumY + sumZ * sumZ);
                                if (length > 0.0f) {
                                    f32 scale = 1.0f / length;
                                    x18 = sumX * scale;
                                    x19 = sumY * scale;
                                    x17 = sumZ * scale;
                                }
                                s32 j = 0;
                                if (sNearCorners.mNum > 0) {
                                    do {
                                        s32 normalNum = mNormalNum;
                                        DynamicMeshCorner* near = data_00733AA0;
                                        if ((u32)sNearCorners.mNum > (u32)j) near = &near[j];
                                        s16 triangle = near->mTriangle;
                                        j++;
                                        s16 corner = near->mCorner;
                                        sead::Vector3f* nearNormal = &((u32)normalNum > (u32)triangle ? &mNormals[triangle] : mNormals)->mPoints[corner];
                                        nearNormal->z = x17;
                                        nearNormal->x = x18;
                                        nearNormal->y = x19;
                                        s16 triangle2 = near->mTriangle;
                                        s32 smoothedCorner = near->mCorner + triangle2 * 3;
                                        ((u32)sCornersToSmooth.mNum > (u32)smoothedCorner ? &data_00733694[smoothedCorner] : data_00733694)->mIndex = -1;
                                    } while (sNearCorners.mNum > j);
                                }
                                DynamicMeshTriangle* normals3 = mNormals;
                                if ((u32)mNormalNum > (u32)field<s32>(bb0, 0x24)) normals3 = (DynamicMeshTriangle*)((u8*)normals3 + field<s32>(bb0, 0x4C) * 4);
                                s32 ownNormal2 = (s32)((u8*)normals3 + field<s32>(bb0, 0x28) * 4);
                                field<f32>(ownNormal2, 0x8) = x17;
                                field<f32>(ownNormal2, 0x0) = x18;
                                field<f32>(ownNormal2, 0x4) = x19;
                                memcpy(bb0, (void*)&sNoNormalBounds, 0x18);
                            }
                        }
                    }
                    nextCorner = field<s32>(bb0, 0x38) + 1;
                    field<s32>(bb0, 0x38) = nextCorner;
                } while (nextCorner < 3);
                nextTriangle = field<s32>(bb0, 0x24) + 1;
                field<s32>(bb0, 0x24) = nextTriangle;
            } while (nextTriangle < triangleNum);
        }
    }
}

void DynamicMesh::translate(sead::Vector3f* offset)
{
    for (s32 i = 0; i < mTriangleNum; i++) {
        s32 triangleWord = i * 9;
        for (s32 j = 0; j < 3; j++) {
            s32 cornerWord = j * 3;
            DynamicMeshTriangle* triangles = mTriangles;
            if ((u32)mTriangleNum > (u32)i) triangles = (DynamicMeshTriangle*)((u8*)triangles + triangleWord * 4);
            sead::Vector3f* corner = (sead::Vector3f*)((u8*)triangles + cornerWord * 4);
            corner->setAdd(*corner, *offset);
        }
    }
}
