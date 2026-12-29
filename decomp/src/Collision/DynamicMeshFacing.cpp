#include "Collision/DynamicMeshFacing.hpp"

#include "Collision/ClipTriangle.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Collision/DynamicMeshTriangleList.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_00709CE0[];
extern u8 data_00709CE4[];
extern DynamicMeshTriangleList sKeptTriangles;
extern DynamicMeshTriangle* data_00730854;
extern u8 data_00730858[];
extern DynamicMeshTriangleList sKeptNormals;
extern u8 data_00731A64[];

// Of the triangles from first on, keeps only those whose normal points along direction: the cosine between them must be over 1 - tolerance.
void DynamicMesh::keepFacing(sead::Vector3f* direction, s32 first, f32 tolerance)
{
    f32 x;
    s32 isFirst;
    f32 y;
    s32 i = mTriangleNum;
    if (i > first) {
        i = mNormalNum;
        if (i != 0) {
            if (((s32&)data_00709CE4 & 1) != 0) {
                if (((s32&)data_00709CE0 & 1) != 0) goto L2B;
            } else {
                s32 isFirst2 = __cxa_guard_acquire((s32*)data_00709CE4);
                if (isFirst2 == 0) {
                    if (((s32&)data_00709CE0 & 1) != 0) goto L2B;
                } else {
                    sKeptTriangles.mNumMax = 128;
                    data_00730854 = (DynamicMeshTriangle*)data_00730858;
                    sKeptTriangles.mNum = 0;
                    if (((s32&)data_00709CE0 & 1) != 0) goto L2B;
                }
            }
            isFirst = __cxa_guard_acquire((s32*)data_00709CE0);
            if (isFirst != 0) {
                sKeptNormals.mNumMax = 128;
                sKeptNormals.mTriangles = (DynamicMeshTriangle*)data_00731A64;
                sKeptNormals.mNum = 0;
            }
        L2B:;
            s32 triangle = first;
            sKeptTriangles.mNum = 0;
            sKeptNormals.mNum = 0;
            s32 normalNum = mNormalNum;
            if (first < normalNum) {
                do {
                    f32 directionX = direction->x;
                    y = direction->y;
                    DynamicMeshTriangle* normal = (u32)mNormalNum > (u32)triangle ? &mNormals[triangle] : mNormals;
                    if (normal->mPoints[0].x * directionX + normal->mPoints[0].y * y + normal->mPoints[0].z * direction->z > 1.0f - tolerance) {
                        DynamicMeshTriangle* triangleToKeep = (DynamicMeshTriangle*)mTriangleNum;
                        DynamicMeshTriangle* oldNum = triangleToKeep;
                        s32 index = triangle;
                        if ((u32)(s32)oldNum > (u32)index) triangleToKeep = &mTriangles[triangle];
                        if ((u32)(s32)oldNum <= (u32)index) triangleToKeep = mTriangles;
                        s32 keptNum = sKeptTriangles.mNum;
                        if (keptNum < sKeptTriangles.mNumMax) {
                            DynamicMeshTriangle* dynamicMeshTriangle3 = data_00730854;
                            sKeptTriangles.mNum = keptNum + 1;
                            DynamicMeshTriangle* keptSlot = &dynamicMeshTriangle3[keptNum];
                            keptSlot->mPoints[0] = triangleToKeep->mPoints[0];
                            keptSlot->mPoints[1] = triangleToKeep->mPoints[1];
                            keptSlot->mPoints[2] = triangleToKeep->mPoints[2];
                        }
                        s32* normalToKeep = &mNormalNum;
                        s32 oldNormalNum = mNormalNum;
                        s32 index2 = triangle;
                        if ((u32)oldNormalNum > (u32)index2) normalToKeep = (s32*)(normalToKeep[2] + triangle * 0x24);
                        if ((u32)oldNormalNum <= (u32)index2) normalToKeep = (s32*)normalToKeep[2];
                        s32 keptNormalNum = sKeptNormals.mNum;
                        if (keptNormalNum < sKeptNormals.mNumMax) {
                            DynamicMeshTriangle* triangles = sKeptNormals.mTriangles;
                            sKeptNormals.mNum = keptNormalNum + 1;
                            DynamicMeshTriangle* keptNormalSlot = &triangles[keptNormalNum];
                            keptNormalSlot->mPoints[0].x = flt(*normalToKeep);
                            keptNormalSlot->mPoints[0].y = flt(normalToKeep[1]);
                            keptNormalSlot->mPoints[0].z = flt(normalToKeep[2]);
                            keptNormalSlot->mPoints[1].x = flt(normalToKeep[3]);
                            keptNormalSlot->mPoints[1].y = flt(normalToKeep[4]);
                            keptNormalSlot->mPoints[1].z = flt(normalToKeep[5]);
                            keptNormalSlot->mPoints[2].x = flt(normalToKeep[6]);
                            keptNormalSlot->mPoints[2].y = flt(normalToKeep[7]);
                            keptNormalSlot->mPoints[2].z = flt(normalToKeep[8]);
                        }
                    }
                    triangle++;
                } while (normalNum > triangle);
            }
            if ((u32)mTriangleNumMax >= (u32)first) mTriangleNum = first;
            if ((u32)mNormalNumMax >= (u32)first) mNormalNum = first;
            s32 newNum = sKeptTriangles.mNum;
            for (i = 0; i < newNum; i++) {
                DynamicMeshTriangle* keptTriangle = (u32)sKeptTriangles.mNum > (u32)i ? &data_00730854[i] : data_00730854;
                s32 triangleNum2 = mTriangleNum;
                if (triangleNum2 < mTriangleNumMax) {
                    DynamicMeshTriangle* triangles2 = mTriangles;
                    mTriangleNum = triangleNum2 + 1;
                    DynamicMeshTriangle* triangleSlot = &triangles2[triangleNum2];
                    triangleSlot->mPoints[0] = keptTriangle->mPoints[0];
                    triangleSlot->mPoints[1] = keptTriangle->mPoints[1];
                    triangleSlot->mPoints[2] = keptTriangle->mPoints[2];
                }
                DynamicMeshTriangleList* keptNormal = &sKeptNormals;
                s32 keptNormalNum2 = keptNormal->mNum;
                s32 index3 = i;
                if ((u32)keptNormalNum2 > (u32)index3) keptNormal = (DynamicMeshTriangleList*)&keptNormal->mTriangles[i];
                s32 normalNum2 = mNormalNum;
                s32 normalNumMax = mNormalNumMax;
                if ((u32)keptNormalNum2 <= (u32)index3) keptNormal = (DynamicMeshTriangleList*)keptNormal->mTriangles;
                if (normalNum2 < normalNumMax) {
                    DynamicMeshTriangle* normals = mNormals;
                    mNormalNum = normalNum2 + 1;
                    DynamicMeshTriangle* normalSlot = &normals[normalNum2];
                    normalSlot->mPoints[0].x = flt(keptNormal->mNum);
                    normalSlot->mPoints[0].y = flt(keptNormal->mNumMax);
                    normalSlot->mPoints[0].z = flt((s32)keptNormal->mTriangles);
                    normalSlot->mPoints[1].x = field<f32>(keptNormal, 0xC);
                    normalSlot->mPoints[1].y = field<f32>(keptNormal, 0x10);
                    normalSlot->mPoints[1].z = field<f32>(keptNormal, 0x14);
                    normalSlot->mPoints[2].x = field<f32>(keptNormal, 0x18);
                    normalSlot->mPoints[2].y = field<f32>(keptNormal, 0x1C);
                    normalSlot->mPoints[2].z = field<f32>(keptNormal, 0x20);
                }
            }
        }
    }
}
