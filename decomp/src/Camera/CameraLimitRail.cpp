#include "Camera/CameraLimitRail.hpp"

#include "Camera/CameraLimitRailSegment.hpp"
#include "Field/MapRoom.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/BillboardUpright.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

void CameraLimitRail::addSegment(RailPoint* start, RailPoint* end)
{
    void* memory;
    f32 x;
    void* segment;
    f32 length;
    s32 endZ;
    s32 startZ;
    s32 endX;
    s32 index;
    s32 ptrNum = mSegments.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* other = (u32)ptrNum > (u32)i ? mSegments.mPtrs[i] : NULL;
        if ((u32)field<s32>(other, 0x14) == (u32)(s32)start && (u32)field<s32>(other, 0x18) == (u32)(s32)end) goto L4D;
    }
    memory = operator new(0x4C);
    if (!memory) {
        segment = NULL;
    } else {
        ((sead::TreeNode*)memory)->clearLinks();
        segment = memory;
        field<s32>(memory, 0x10) = (s32)memory;
        field<s32>(segment, 0x14) = 0;
        field<s32>(segment, 0x18) = 0;
        copy<2>((u8*)segment + 0x1C, (void*)&sVector2Zero);
        copy<2>((u8*)segment + 0x24, (void*)&data_00725984);
    }
    field<s32>(segment, 0x14) = (s32)start;
    field<s32>(segment, 0x18) = (s32)end;
    ((sead::Vector3f*)((u8*)segment + 0x2C))->setSub(end->mPosition, start->mPosition);
    field<f32>(segment, 0x30) = 0.0f;
    length = ((sead::Vector3f*)((u8*)segment + 0x2C))->normalize();
    field<f32>(segment, 0x44) = length;
    field<f32>(segment, 0x48) = 1.0f / length;
    endZ = bits(end->mPosition.z);
    startZ = bits(start->mPosition.z);
    endX = bits(end->mPosition.x);
    field<s32>(segment, 0x1C) = bits(start->mPosition.x);
    field<s32>(segment, 0x20) = startZ;
    field<s32>(segment, 0x28) = endZ;
    field<s32>(segment, 0x24) = endX;
    crossProduct((sead::Vector3f*)((u8*)segment + 0x38), &sead::Vector3f::ey, (sead::Vector3f*)((u8*)segment + 0x2C));
    ((sead::Vector3f*)((u8*)segment + 0x38))->normalize();
    index = mSegments.mPtrNum;
    if (index < mSegments.mPtrNumMax) {
        mSegments.mPtrs[index] = segment;
        mSegments.mPtrNum++;
    }
L4D:;
    void** nextNum = (void**)end->mNextPoints.mPtrNum;
    for (s32 j = 0; (s32)nextNum > j; j++) {
        void** p4 = nextNum;
        s32 v3 = j;
        if ((u32)(s32)p4 > (u32)v3) nextNum = end->mNextPoints.mPtrs;
        addSegment(end, (u32)(s32)p4 > (u32)v3 ? (RailPoint*)nextNum[j] : NULL);
        nextNum = (void**)end->mNextPoints.mPtrNum;
    }
}

void CameraLimitRail::limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition)
{
    sead::Vector2f cameraXZ;
    sead::Vector2f toRail;
    f32 cameraRate;
    sead::Vector2f cameraPoint;
    s32 playerXZ[2];
    f32 rateBuffer[3];
    f32 x17;
    f32 stepX;
    f32 stepZ;
    void* nearest = NULL;
    void* index = nearest;
    f32 z = playerPosition->z;
    field<s32>(playerXZ, 0x0) = bits(playerPosition->x);
    field<f32>(playerXZ, 0x4) = z;
    rateBuffer[1] = flt((s32)playerXZ);
    f32 nearestDistance = 3.40282347e38f;
    void** z2 = (void**)bits(cameraPosition->z);
    cameraPoint.x = cameraPosition->x;
    cameraPoint.y = flt((s32)z2);
    s32 ptrNum = mSegments.mPtrNum;
    if (ptrNum > 0) {
        do {
            s32 v = ptrNum;
            void* p2 = index;
            if ((u32)v > (u32)(s32)p2) z2 = mSegments.mPtrs;
            z2 = (void**)((u8*)((u32)v > (u32)(s32)p2 ? z2[(s32)index] : NULL) + 0x1C);
            f32 distance = calcSegmentDistanceSq((sead::Vector2f*)bits(rateBuffer[1]), (Segment2f*)z2, (f32*)rateBuffer);
            if (nearestDistance >= distance) {
                if (nearestDistance - distance >= -0.001f && nearestDistance - distance <= 0.001f) {
                    f32 nearestEdge = x17 > 0.5f ? 1.0f - x17 : x17;
                    f32 edge = rateBuffer[0];
                    if (edge > 0.5f) edge = 1.0f - edge;
                    if (nearestEdge > edge) goto L40;
                }
                nearestDistance = distance;
                x17 = rateBuffer[0];
                if ((u32)mSegments.mPtrNum > (u32)(s32)index) {
                    z2 = mSegments.mPtrs;
                    nearest = z2[(s32)index];
                } else {
                    nearest = NULL;
                }
            }
        L40:;
            ptrNum = mSegments.mPtrNum;
            index = (u8*)index + 0x1;
        } while (ptrNum > (s32)index);
    }
    calcSegmentDistanceSq(&cameraPoint, (Segment2f*)((u8*)nearest + 0x1C), (f32*)rateBuffer);
    f32 rate = rateBuffer[0];
    s32 start = field<s32>(nearest, 0x14);
    s32 end = field<s32>(nearest, 0x18);
    f32 startX = field<f32>(start, 0x18);
    f32 startZ = field<f32>(start, 0x20);
    f32 railX = startX + (field<f32>(end, 0x18) - startX) * rate;
    f32 railZ = startZ + (field<f32>(end, 0x20) - startZ) * rate;
    f32 z3 = cameraPosition->z;
    cameraXZ.x = cameraPosition->x;
    cameraXZ.y = z3;
    calcSegmentDistanceSq(&cameraXZ, (Segment2f*)((u8*)nearest + 0x1C), &cameraRate);
    f32 segmentRate = cameraRate;
    s32 isFirst = 0;
    if (!mSegment) {
        mSegment = (CameraLimitRailSegment*)nearest;
        mSegmentRate = segmentRate;
        mCameraPosition.x = railX;
        isFirst = 1;
        mCameraPosition.y = 0.0f;
        mCameraPosition.z = railZ;
    }
    f32 startDistance = field<f32>(field<s32>(nearest, 0x14), 0x54);
    f32 maxDistance = startDistance + (field<f32>(field<s32>(nearest, 0x18), 0x54) - startDistance) * segmentRate;
    f32 z4 = cameraPosition->z;
    toRail.x = railX - cameraPosition->x;
    toRail.y = railZ - z4;
    f32 excess = normalizeVector(&toRail) - maxDistance;
    f32 directionX = toRail.x;
    if (excess < 0.0f) excess = 0.0f;
    f32 moveX = directionX * excess;
    toRail.x = moveX;
    f32 moveZ = toRail.y * excess;
    toRail.y = moveZ;
    f32 cameraX = cameraPosition->x;
    if (isFirst == 0) {
        stepX = (moveX + cameraX - mCameraPosition.x) * 0.9f;
        stepZ = (moveZ + cameraPosition->z - mCameraPosition.z) * 0.9f;
        f32 stepSq = stepX * stepX + stepZ * stepZ;
        if (stepSq > 0.044099998f) {
            f32 scale = 0.21f / __builtin_sqrtf(stepSq);
            stepX *= scale;
            stepZ *= scale;
        }
    } else {
        stepX = moveX + cameraX - mCameraPosition.x;
        stepZ = moveZ + cameraPosition->z - mCameraPosition.z;
    }
    mSegmentRate = segmentRate;
    mSegment = (CameraLimitRailSegment*)nearest;
    f32 newX = mCameraPosition.x + stepX;
    mCameraPosition.x = newX;
    mCameraPosition.y = 0.0f;
    mCameraPosition.z += stepZ;
    offset->x = newX - cameraPosition->x;
    offset->y = 0.0f;
    offset->z = mCameraPosition.z - cameraPosition->z;
}

void CameraLimitRail::start()
{
    mSegment = NULL;
    unk24 = 3.40282347e38f;
    unk34 = 0.0f;
}

CameraLimitRail::CameraLimitRail(MapRoom* room, sead::PtrArrayImpl* rails)
{
    s32 count[2];
    f32 x;
    s32 i = 0;
    mAreaId = room->mParam.mPlacementId;
    mRoom = NULL;
    mType = 2;
    mSegments.mPtrNum = 0;
    mSegments.mPtrNumMax = 0;
    mSegments.mPtrs = NULL;
    mSegment = NULL;
    mSegmentRate = 0.0f;
    unk24 = 0.0f;
    mCameraPosition.x = 0.0f;
    mCameraPosition.y = 0.0f;
    mCameraPosition.z = 0.0f;
    unk34 = 0.0f;
    mRootSegments.mPtrNum = 0;
    mRootSegments.mPtrNumMax = 0;
    mRootSegments.mPtrs = NULL;
    field<s32>(count, 0x0) = 0;
    if (room->mRailNum > 0) {
        do {
            s32 railIndex = room->mRails[i * 2];
            void* rail = (u32)rails->mPtrNum > (u32)railIndex ? rails->mPtrs[railIndex] : NULL;
            s32 j = 0;
            s32 v = field<s32>(rail, 0x28);
            s32 firstPoint = v != 0 && field<s32>(rail, 0x20) != 0 ? field<s32>(v, 0x0) : 0;
            s32 nextNum = field<s32>(firstPoint, 0x94);
            if (nextNum > 0) {
                do {
                    s32 v4 = nextNum;
                    s32 v5 = j;
                    if ((u32)v4 > (u32)v5) v = field<s32>(firstPoint, 0x9C);
                    s32 k = 0;
                    s32 next = (u32)v4 > (u32)v5 ? field<s32>(v, j * 4) : 0;
                    s32 nextNum2 = field<s32>(next, 0x94);
                    if (nextNum2 > 0) {
                        do {
                            countNextPoints((s32*)count, (u32)nextNum2 > (u32)k ? (RailPoint*)field<s32>(field<s32>(next, 0x9C), k * 4) : NULL);
                            k++;
                            field<s32>(count, 0x0)++;
                            nextNum2 = field<s32>(next, 0x94);
                        } while (nextNum2 > k);
                    }
                    j++;
                    field<s32>(count, 0x0)++;
                    nextNum = field<s32>(firstPoint, 0x94);
                } while (nextNum > j);
            }
            i++;
        } while (room->mRailNum > i);
    }
    sead::allocatePtrArrayBuffer(&mSegments, field<s32>(count, 0x0), NULL, 4);
    s32 railNum = room->mRailNum;
    if (railNum > 0) {
        void* rootBuffer = operator new[](railNum << 2, NULL, 4);
        if (rootBuffer) {
            mRootSegments.mPtrs = (void**)rootBuffer;
            mRootSegments.mPtrNum = 0;
            mRootSegments.mPtrNumMax = railNum;
        }
    }
    for (s32 m = 0; room->mRailNum > m; m++) {
        s32 railIndex2 = room->mRails[m * 2];
        void* rail2 = (u32)rails->mPtrNum > (u32)railIndex2 ? rails->mPtrs[railIndex2] : NULL;
        void** points = (void**)field<s32>(rail2, 0x28);
        RailPoint* railPoint = points && field<s32>(rail2, 0x20) != 0 ? (RailPoint*)*points : NULL;
        s32 ptrNum = railPoint->mNextPoints.mPtrNum;
        for (s32 n = 0; ptrNum > n; n++) {
            s32 v11 = ptrNum;
            s32 v12 = n;
            if ((u32)v11 > (u32)v12) points = railPoint->mNextPoints.mPtrs;
            addSegment(railPoint, (u32)v11 > (u32)v12 ? (RailPoint*)points[n] : NULL);
            ptrNum = railPoint->mNextPoints.mPtrNum;
        }
    }
    for (s32 index = 0; mSegments.mPtrNum > index; index++) {
        s32 ptrNum2 = mSegments.mPtrNum;
        s32 otherIndex = index + 1;
        void* segment = (u32)ptrNum2 > (u32)index ? mSegments.mPtrs[index] : NULL;
        if (ptrNum2 > otherIndex) {
            do {
                s32 start = field<s32>(segment, 0x14);
                void* other = (u32)mSegments.mPtrNum > (u32)otherIndex ? mSegments.mPtrs[otherIndex] : NULL;
                s32 otherStart = field<s32>(other, 0x14);
                if (start != otherStart) {
                    s32 otherEnd = field<s32>(other, 0x18);
                    if (start != otherEnd) {
                        s32 end = field<s32>(segment, 0x18);
                        if (end != otherEnd && end == otherStart) ((sead::TreeNode*)segment)->pushBackChild((sead::TreeNode*)other);
                    }
                } else {
                    ((sead::TreeNode*)segment)->pushBackSibling((sead::TreeNode*)other);
                }
                otherIndex++;
            } while (mSegments.mPtrNum > otherIndex);
        }
        if (field<s32>(segment, 0x0) == 0) {
            s32 ptrNum3 = mRootSegments.mPtrNum;
            if (ptrNum3 < mRootSegments.mPtrNumMax) {
                void** ptrs2 = mRootSegments.mPtrs;
                mRootSegments.mPtrNum = ptrNum3 + 1;
                ptrs2[ptrNum3] = segment;
            }
        }
    }
    mSegment = NULL;
    unk24 = 3.40282347e38f;
    unk34 = 0.0f;
}

void countNextPoints(s32* count, RailPoint* point)
{
    s32 ptrNum = point->mNextPoints.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        do {
            countNextPoints(count, (u32)ptrNum > (u32)i ? (RailPoint*)point->mNextPoints.mPtrs[i] : NULL);
            i++;
            (*count)++;
            ptrNum = point->mNextPoints.mPtrNum;
        } while (ptrNum > i);
    }
}

// outRate is how far along the segment its closest point is, from 0 to 1.
f32 calcSegmentDistanceSq(sead::Vector2f* point, Segment2f* segment, f32* outRate)
{
    f32 nearestY;
    f32 nearestX = segment->mStart.x;
    f32 y = segment->mStart.y;
    f32 x2 = segment->mEnd.x;
    f32 endY = segment->mEnd.y;
    f32 segmentX = x2 - nearestX;
    f32 rate = 0.0f;
    f32 dot = (point->x - nearestX) * segmentX + (point->y - y) * (endY - y);
    if (dot <= rate) {
        nearestY = segment->mStart.y;
    } else {
        f32 lengthSq = segmentX * segmentX + (endY - y) * (endY - y);
        if (!(dot >= lengthSq)) {
            rate = dot / lengthSq;
            f32 y4 = segment->mStart.y;
            nearestX = nearestX + segmentX * rate;
            nearestY = y4 + (endY - y4) * rate;
        } else {
            nearestX = x2;
            nearestY = endY;
            rate = 1.0f;
        }
    }
    if (outRate) *outRate = rate;
    f32 dx = nearestX - point->x;
    f32 dy = nearestY - point->y;
    return dx * dx + dy * dy;
}

void sead::TreeNode::detachSubTree()
{
    sead::TreeNode* next = mNext;
    sead::TreeNode* prev = mPrev;
    if (!prev) {
        sead::TreeNode* parent = mParent;
        if (parent) {
            parent->mChild = next;
            mParent = NULL;
        }
        sead::TreeNode* next2 = mNext;
        if (next2) {
            next2->mPrev = mPrev;
            mNext = NULL;
        }
    } else {
        prev->mNext = next;
        sead::TreeNode* next3 = mNext;
        if (next3) {
            next3->mPrev = mPrev;
            mNext = NULL;
        }
        mPrev = NULL;
        mParent = NULL;
    }
}

void sead::TreeNode::pushBackChild(sead::TreeNode* node)
{
    sead::TreeNode* parent = node;
    parent->detachSubTree();
    sead::TreeNode* child = mChild;
    if (!child) {
        mChild = node;
        node->mParent = this;
    } else {
        node->detachSubTree();
        sead::TreeNode* next = child->mNext;
        while (next) {
            child = next;
            next = next->mNext;
        }
        child->mNext = node;
        node->mPrev = child;
        parent = child->mParent;
        node->mParent = parent;
    }
}

void sead::TreeNode::pushFrontChild(sead::TreeNode* node)
{
    node->detachSubTree();
    sead::TreeNode* child = mChild;
    if (!child) {
        mChild = node;
        node->mParent = this;
    } else {
        node->mNext = child;
        mChild->mPrev = node;
        mChild = node;
        node->mParent = this;
    }
}

void sead::TreeNode::pushBackSibling(sead::TreeNode* node)
{
    sead::TreeNode* treeNode = this;
    node->detachSubTree();
    sead::TreeNode* next = treeNode->mNext;
    while (next) {
        treeNode = next;
        next = next->mNext;
    }
    treeNode->mNext = node;
    node->mPrev = treeNode;
    node->mParent = treeNode->mParent;
}
