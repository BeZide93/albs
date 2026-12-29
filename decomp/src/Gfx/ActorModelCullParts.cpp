#include "Gfx/ActorModelCullParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Moves the bounds of each part to where the model is, then finds the runs of its indices that are in view.
void ActorModel::cullParts(ModelBounds* bounds, ModelVisibleRuns* runs, sead::Matrix34f* matrix, PartCuller* culler)
{
    sead::Vector3f center;
    s32 center2[16];
    f32 x;
    f32 y;
    f32 z;
    if (mCullingIndex >= 0) {
        H3dModel* model = mModelData->mModel;
        bool v = mUsesBoneMatrix;
        field<s32>(center2, 0x38) = (s32)model;
        field<s32>(center2, 0x3C) = (s32)&model->mCullings;
        s32 cullingNum = model->mCullingNum;
        if (!v) {
            s32 i = 0;
            if (cullingNum != 0) {
                do {
                    s32 culling = field<s32>(field<s32>(center2, 0x3C), 0x0) + (i * 7 << 2);
                    s32 v3 = field<s32>(culling, 0x4);
                    PartBounds* partBounds = &bounds->mParts[i];
                    s32 node = v3 - 1;
                    if (v3 - 1 >= 0) {
                        do {
                            s32 v5 = field<s32>(culling, 0x0);
                            u8 left = field<u8>(v5, node * 8);
                            s32 nodeData = v5 + (node << 3);
                            if (left != node) {
                                u8 right = field<u8>(nodeData, 0x1);
                                sead::BoundBox3f* boxes = partBounds->mBoxes;
                                sead::BoundBox3f* leftBox = &boxes[left];
                                sead::BoundBox3f* rightBox = &boxes[right];
                                x = leftBox->mMin.x;
                                f32 x2 = rightBox->mMin.x;
                                sead::BoundBox3f* nodeBox = &boxes[node];
                                if (x > x2) x = x2;
                                nodeBox->mMin.x = x;
                                f32 x3 = leftBox->mMax.x;
                                f32 x4 = rightBox->mMax.x;
                                if (x3 < x4) x3 = x4;
                                nodeBox->mMax.x = x3;
                                y = leftBox->mMin.y;
                                f32 y2 = rightBox->mMin.y;
                                if (y > y2) y = y2;
                                nodeBox->mMin.y = y;
                                f32 y3 = leftBox->mMax.y;
                                f32 y4 = rightBox->mMax.y;
                                if (y3 < y4) y3 = y4;
                                nodeBox->mMax.y = y3;
                                z = leftBox->mMin.z;
                                f32 z2 = rightBox->mMin.z;
                                if (z > z2) z = z2;
                                nodeBox->mMin.z = z;
                                f32 z3 = leftBox->mMax.z;
                                f32 z4 = rightBox->mMax.z;
                                if (z3 < z4) z3 = z4;
                                nodeBox->mMax.z = z3;
                            } else {
                                s32 boxOffset = node * 3;
                                s32 box = (s32)((u8*)partBounds->mBoxes + boxOffset * 8);
                                sead::Vector3f* nodeBounds = (sead::Vector3f*)(field<s32>(culling, 0x8) + (boxOffset << 3));
                                nn::math::VEC3Transform(&center, matrix, nodeBounds);
                                f32 x9 = field<f32>(nodeBounds, 0xC);
                                f32 x10 = field<f32>(nodeBounds, 0x10);
                                f32 x11 = field<f32>(nodeBounds, 0x14);
                                f32 halfX = __builtin_fabsf(matrix->m[0][2]) * x11 + (__builtin_fabsf(matrix->m[0][1]) * x10 + __builtin_fabsf(matrix->m[0][0]) * x9);
                                f32 halfY = __builtin_fabsf(matrix->m[1][2]) * x11 + (__builtin_fabsf(matrix->m[1][1]) * x10 + __builtin_fabsf(matrix->m[1][0]) * x9);
                                f32 halfZ = __builtin_fabsf(matrix->m[2][2]) * x11 + (__builtin_fabsf(matrix->m[2][1]) * x10 + __builtin_fabsf(matrix->m[2][0]) * x9);
                                field<f32>(box, 0x0) = center.x - halfX;
                                field<f32>(box, 0x4) = center.y - halfY;
                                field<f32>(box, 0x8) = center.z - halfZ;
                                field<f32>(box, 0xC) = center.x + halfX;
                                field<f32>(box, 0x10) = center.y + halfY;
                                field<f32>(box, 0x14) = center.z + halfZ;
                            }
                            node--;
                        } while (node >= 0);
                    }
                    i++;
                } while ((u32)field<s32>(field<s32>(center2, 0x3C), 0x4) > (u32)i);
            }
        } else {
            s32 j = 0;
            if (cullingNum != 0) {
                do {
                    PartBounds* partBounds2 = &bounds->mParts[j];
                    s32 v11 = field<s32>(field<s32>(center2, 0x3C), 0x0);
                    s32 culling2 = v11 + (j * 7 << 2);
                    u16 v13 = field<u16>(v11, j * 28 + 0x1A);
                    s32 v14 = field<s32>(culling2, 0x4);
                    s32 node2 = v14 - 1;
                    sead::Matrix34f* boneMatrix = &mSkeletonState->mMatrices[v13];
                    if (v14 - 1 >= 0) {
                        do {
                            s32 v16 = field<s32>(culling2, 0x0);
                            u8 left2 = field<u8>(v16, node2 * 8);
                            s32 nodeData2 = v16 + (node2 << 3);
                            if (left2 != node2) {
                                u8 right2 = field<u8>(nodeData2, 0x1);
                                sead::BoundBox3f* boxes2 = partBounds2->mBoxes;
                                sead::BoundBox3f* leftBox2 = &boxes2[left2];
                                sead::BoundBox3f* rightBox2 = &boxes2[right2];
                                f32 x15 = leftBox2->mMin.x;
                                f32 x16 = rightBox2->mMin.x;
                                sead::BoundBox3f* nodeBox2 = &boxes2[node2];
                                if (!(x15 > x16)) x16 = x15;
                                nodeBox2->mMin.x = x16;
                                f32 x17 = leftBox2->mMax.x;
                                f32 x18 = rightBox2->mMax.x;
                                if (x17 < x18) x17 = x18;
                                nodeBox2->mMax.x = x17;
                                f32 y5 = leftBox2->mMin.y;
                                f32 y6 = rightBox2->mMin.y;
                                if (y5 > y6) y5 = y6;
                                nodeBox2->mMin.y = y5;
                                f32 y7 = leftBox2->mMax.y;
                                f32 y8 = rightBox2->mMax.y;
                                if (!(y7 < y8)) y8 = y7;
                                nodeBox2->mMax.y = y8;
                                f32 z5 = leftBox2->mMin.z;
                                f32 z6 = rightBox2->mMin.z;
                                if (z5 > z6) z5 = z6;
                                nodeBox2->mMin.z = z5;
                                f32 z7 = leftBox2->mMax.z;
                                f32 z8 = rightBox2->mMax.z;
                                if (z7 < z8) z7 = z8;
                                nodeBox2->mMax.z = z7;
                            } else {
                                s32 boxOffset2 = node2 * 3;
                                s32 box2 = (s32)((u8*)partBounds2->mBoxes + boxOffset2 * 8);
                                sead::Vector3f* nodeBounds2 = (sead::Vector3f*)(field<s32>(culling2, 0x8) + (boxOffset2 << 3));
                                nn::math::VEC3Transform((sead::Vector3f*)center2, boneMatrix, nodeBounds2);
                                f32 x23 = field<f32>(nodeBounds2, 0xC);
                                f32 x24 = field<f32>(nodeBounds2, 0x10);
                                f32 x25 = field<f32>(nodeBounds2, 0x14);
                                f32 halfX2 = __builtin_fabsf(boneMatrix->m[0][2]) * x25 + (__builtin_fabsf(boneMatrix->m[0][1]) * x24 + __builtin_fabsf(boneMatrix->m[0][0]) * x23);
                                f32 halfY2 = __builtin_fabsf(boneMatrix->m[1][2]) * x25 + (__builtin_fabsf(boneMatrix->m[1][1]) * x24 + __builtin_fabsf(boneMatrix->m[1][0]) * x23);
                                f32 halfZ2 = __builtin_fabsf(boneMatrix->m[2][2]) * x25 + (__builtin_fabsf(boneMatrix->m[2][1]) * x24 + __builtin_fabsf(boneMatrix->m[2][0]) * x23);
                                field<f32>(box2, 0x0) = field<f32>(center2, 0x0) - halfX2;
                                field<f32>(box2, 0x4) = field<f32>(center2, 0x4) - halfY2;
                                field<f32>(box2, 0x8) = field<f32>(center2, 0x8) - halfZ2;
                                field<f32>(box2, 0xC) = field<f32>(center2, 0x0) + halfX2;
                                field<f32>(box2, 0x10) = field<f32>(center2, 0x4) + halfY2;
                                field<f32>(box2, 0x14) = field<f32>(center2, 0x8) + halfZ2;
                            }
                            node2--;
                        } while (node2 >= 0);
                    }
                    j++;
                } while ((u32)field<s32>(field<s32>(center2, 0x3C), 0x4) > (u32)j);
            }
        }
        for (s32 k = 0; (u32)field<s32>(field<s32>(center2, 0x38), 0x44) > (u32)k; k++) {
            ((H3dMesh*)(field<s32>(field<s32>(center2, 0x38), 0x40) + (k * 7 << 3)))->findVisibleRuns(&runs->mParts[k], &bounds->mParts[k], culler);
        }
    }
}
