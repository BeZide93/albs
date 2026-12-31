#include "Camera/CameraLimitAreaMgrCreateArea.hpp"

#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraLimitArea.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/LightTables.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/Byaml.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006E5F14[];

CameraLimitArea* CameraLimitAreaMgr::createArea(MapRoom* room, H3dContents* contents)
{
    s32 roomId;
    s32 type;
    s32 box[6];
    void* node;
    void* endlessNode;
    if (room->mRailNum > 0) return createMeshArea(room, contents);
    StageMgr* sStageMgr2 = sStageMgr;
    const char* stageName = sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName.cstr();
    ByamlIter rootIter(mByaml->mRawData);
    ByamlIter stageIter;
    if (rootIter.tryGetIterByKey(&stageIter, stageName)) {
        ByamlIter roomIter;
        s32 i = 0;
        if (stageIter.getSize() > 0) {
            while (!stageIter.tryGetIterByIndex(&roomIter, i) || !roomIter.tryGetIntByKey(&roomId, "uniqId") || room->mParam.mPlacementId != roomId || !roomIter.tryGetIntByKey(&type, "type")) {
                i++;
                if (stageIter.getSize() <= i) goto L9F;
            }
            if (type == 0) {
                ByamlIter boxIter;
                if (roomIter.tryGetIterByKey(&boxIter, "AABB")) {
                    for (s32 j = 0; j < 6; j++) {
                        boxIter.tryGetFloatByIndex((f32*)((s32)box + (j << 2)), j);
                    }
                    void* area = operator new(0x28);
                    if (area) {
                        s32 roomId2 = roomId;
                        field<s32>(area, 0x4) = 0;
                        field<s32>(area, 0x0) = (s32)data_006E5F14;
                        field<s32>(area, 0x8) = roomId2;
                        field<s32>(area, 0xC) = 0;
                        f32 x1 = field<f32>(box, 0xC);
                        f32 z0 = field<f32>(box, 0x8);
                        f32 y1 = field<f32>(box, 0x10);
                        f32 z1 = field<f32>(box, 0x14);
                        f32 x0 = field<f32>(box, 0x0);
                        f32 y0 = field<f32>(box, 0x4);
                        if (x0 < x1) {
                            field<f32>(area, 0x10) = x0;
                            field<f32>(area, 0x1C) = x1;
                        } else {
                            field<f32>(area, 0x10) = x1;
                            field<f32>(area, 0x1C) = x0;
                        }
                        if (y0 < y1) {
                            field<f32>(area, 0x14) = y0;
                            field<f32>(area, 0x20) = y1;
                        } else {
                            field<f32>(area, 0x14) = y1;
                            field<f32>(area, 0x20) = y0;
                        }
                        if (z0 < z1) {
                            field<f32>(area, 0x18) = z0;
                            field<f32>(area, 0x24) = z1;
                        } else {
                            field<f32>(area, 0x18) = z1;
                            field<f32>(area, 0x24) = z0;
                        }
                    }
                    if (mAreas.mPtrNum >= mAreas.mPtrNumMax) {
                        node = NULL;
                    } else {
                        node = mFreeAreas;
                        if (node) {
                            mFreeAreas = (void*)field<s32>(node, 0x0);
                            field<s32>(node, 0x0) = 0;
                        }
                        s32 ptrNum = mAreas.mPtrNum;
                        if (ptrNum < mAreas.mPtrNumMax) {
                            mAreas.mPtrs[ptrNum] = node;
                            mAreas.mPtrNum++;
                        }
                    }
                    field<s32>(node, 0x0) = (s32)area;
                    if (area) return (CameraLimitArea*)area;
                }
            }
        }
    }
L9F:;
    void* endlessArea = operator new(0x28);
    if (endlessArea) {
        s16 placementId = room->mParam.mPlacementId;
        field<s32>(endlessArea, 0x4) = 0;
        field<s32>(endlessArea, 0x0) = (s32)data_006E5F14;
        field<s32>(endlessArea, 0x8) = placementId;
        field<s32>(endlessArea, 0xC) = 0;
        field<f32>(endlessArea, 0x10) = -5000.0f;
        field<f32>(endlessArea, 0x1C) = 5000.0f;
        field<f32>(endlessArea, 0x14) = -5000.0f;
        field<f32>(endlessArea, 0x20) = 5000.0f;
        field<f32>(endlessArea, 0x18) = -5000.0f;
        field<f32>(endlessArea, 0x24) = 5000.0f;
    }
    if (mAreas.mPtrNum >= mAreas.mPtrNumMax) {
        endlessNode = NULL;
    } else {
        endlessNode = mFreeAreas;
        if (endlessNode) {
            mFreeAreas = (void*)field<s32>(endlessNode, 0x0);
            field<s32>(endlessNode, 0x0) = 0;
        }
        s32 ptrNum2 = mAreas.mPtrNum;
        if (ptrNum2 < mAreas.mPtrNumMax) {
            mAreas.mPtrs[ptrNum2] = endlessNode;
            mAreas.mPtrNum++;
        }
    }
    field<s32>(endlessNode, 0x0) = (s32)endlessArea;
    return (CameraLimitArea*)endlessArea;
}
