#include "Camera/CameraLimitAreaMgrCreateMeshArea.hpp"

#include "Camera/CameraLimitArea.hpp"
#include "Camera/CameraLimitAreaMgrCreateArea.hpp"
#include "Camera/CameraLimitPolygon.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/LightTables.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

CameraLimitArea* CameraLimitAreaMgr::createMeshArea(MapRoom* room, H3dContents* contents)
{
    void* ownNode;
    void* area;
    s32 ptrNum = mAreas.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        s16 placementId = room->mParam.mPlacementId;
        for (;;) {
            void* node = (u32)ptrNum > (u32)i ? mAreas.mPtrs[i] : NULL;
            if (field<s32>(field<s32>(node, 0x0), 0x8) == placementId) break;
            i++;
            if (ptrNum <= i) goto L18;
        }
        ownNode = mAreas.mPtrs[i];
        if (ownNode) goto L2B;
    }
L18:;
    if (ptrNum >= mAreas.mPtrNumMax) {
        ownNode = NULL;
    } else {
        ownNode = mFreeAreas;
        if (ownNode) {
            mFreeAreas = (void*)field<s32>(ownNode, 0x0);
            field<s32>(ownNode, 0x0) = 0;
        }
        s32 ptrNum2 = mAreas.mPtrNum;
        if (ptrNum2 < mAreas.mPtrNumMax) {
            mAreas.mPtrs[ptrNum2] = ownNode;
            mAreas.mPtrNum++;
        }
    }
L2B:;
    s32 railNum = room->mRailNum;
    s32 hasRail = 0;
    s32 hasPolygon = hasRail;
    s32 index = hasRail;
    if (railNum > 0) {
        H3dModel** models = contents->mModels;
        do {
            s32 modelIndex = room->mRails[index * 2];
            index++;
            s32 mesh = (u32)(s32)models > (u32)modelIndex ? field<s32>(contents->unk8, modelIndex * 4) : 0;
            if (field<u8>(mesh, 0x4) != 0) {
                hasPolygon = 1;
            } else {
                hasRail = 1;
            }
        } while (railNum > index);
        if (hasPolygon == 0) {
            if (hasRail == 0) return (CameraLimitArea*)field<s32>(ownNode, 0x0);
            area = new CameraLimitRail(room, (sead::PtrArrayImpl*)contents);
        } else {
            area = new CameraLimitPolygon(room, (sead::PtrArrayImpl*)contents);
        }
        field<s32>(ownNode, 0x0) = (s32)area;
    }
    return (CameraLimitArea*)field<s32>(ownNode, 0x0);
}
