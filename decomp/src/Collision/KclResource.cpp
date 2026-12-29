#include "Collision/KclResource.hpp"

#include "Actor/ReactionNames.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/SweepQuery.hpp"
#include "Heap/Heap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "System/Container.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "Types.hpp"

void KclResource::unbind()
{
    KclData* data = mData;
    data->mPositions = (sead::Vector3f*)mPositionsOffset;
    data->mNormals = (sead::Vector3f*)mNormalsOffset;
    data->mPrisms = (KclPrism*)mPrismsOffset;
    data->mBlocks = (s32*)mBlocksOffset;
}

void KclResource::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{
    f32 x16;
    f32 x17;
    f32 x18;
    f32 cornerBX;
    f32 cornerBY;
    f32 cornerBZ;
    f32 x;
    mData = (KclData*)buffer;
    mPositionsOffset = field<s32>(buffer, 0x0);
    mNormalsOffset = field<s32>(buffer, 0x4);
    mPrismsOffset = field<s32>(buffer, 0x8);
    mBlocksOffset = field<s32>(buffer, 0xC);
    field<s32>(buffer, 0x0) = (s32)&buffer[field<s32>(buffer, 0x0)];
    field<s32>(buffer, 0x4) = (s32)&buffer[field<s32>(buffer, 0x4)];
    field<s32>(buffer, 0x8) = (s32)&buffer[field<s32>(buffer, 0x8)];
    field<s32>(buffer, 0xC) = (s32)&buffer[field<s32>(buffer, 0xC)];
    KclData* data = mData;
    s32 prismNum = (u32)(s32)((u8*)data->mBlocks + -(s32)data->mPrisms) >> 4;
    if (prismNum > 0) {
        void* nodes = operator new[](prismNum << 3, heap, 4);
        if (nodes) __aeabi_vec_ctor_nocookie_nodtor(nodes, (void*)&func_00436428, 8, prismNum);
        if (nodes) {
            mPrismNodes = (sead::ListNode*)nodes;
            mPrismNodeNum = prismNum;
        }
    }
    s32 i = 1;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    if (mPrismNodeNum > 1) {
        do {
            KclData* data2 = mData;
            sead::Vector3f* normals = data2->mNormals;
            KclPrism* kclPrism = &data2->mPrisms[i];
            u16 normalIndex = kclPrism->mNormalIndex;
            u16 edgeNormalIndexA = kclPrism->mEdgeNormalIndexA;
            u16 edgeNormalIndexC = kclPrism->mEdgeNormalIndexC;
            u16 positionIndex = kclPrism->mPositionIndex;
            sead::Vector3f* normal = &normals[normalIndex];
            sead::Vector3f* edgeNormalA = &normals[edgeNormalIndexA];
            f32 normalX = normal->x;
            f32 normalY = normal->y;
            f32 normalZ = normal->z;
            f32 edgeAX = edgeNormalA->x;
            sead::Vector3f* edgeNormalC = &normals[edgeNormalIndexC];
            f32 edgeAY = edgeNormalA->y;
            f32 edgeAZ = edgeNormalA->z;
            sead::Vector3f* prismPosition = &data2->mPositions[positionIndex];
            u16 edgeNormalIndexB = kclPrism->mEdgeNormalIndexB;
            f32 positionX = prismPosition->x;
            f32 positionY = prismPosition->y;
            f32 positionZ = prismPosition->z;
            f32 sideAZ = normalY * edgeAX - normalX * edgeAY;
            sead::Vector3f* edgeNormalB = &normals[edgeNormalIndexB];
            f32 sideAX = normalZ * edgeAY - normalY * edgeAZ;
            f32 sideAY = normalX * edgeAZ - normalZ * edgeAX;
            f32 rateA = sideAX * edgeNormalC->x + sideAY * edgeNormalC->y + sideAZ * edgeNormalC->z;
            if (!(rateA > 0.0f)) {
                x16 = positionX;
                x17 = positionY;
                x18 = positionZ;
            } else {
                f32 lengthA = kclPrism->mHeight / rateA;
                x16 = positionX + sideAX * lengthA;
                x17 = positionY + sideAY * lengthA;
                x18 = positionZ + sideAZ * lengthA;
            }
            f32 edgeBZ = edgeNormalB->z;
            f32 normalY2 = normal->y;
            f32 edgeBX = edgeNormalB->x;
            f32 normalZ2 = normal->z;
            f32 edgeBY = edgeNormalB->y;
            f32 normalX2 = normal->x;
            f32 sideBX = edgeBZ * normalY2 - edgeBY * normalZ2;
            f32 sideBY = edgeBX * normalZ2 - edgeBZ * normalX2;
            f32 sideBZ = edgeBY * normalX2 - edgeBX * normalY2;
            f32 rateB = sideBX * edgeNormalC->x + sideBY * edgeNormalC->y + sideBZ * edgeNormalC->z;
            if (!(rateB > 0.0f)) {
                cornerBX = positionX;
                cornerBY = positionY;
                cornerBZ = positionZ;
            } else {
                f32 lengthB = kclPrism->mHeight / rateB;
                cornerBX = positionX + sideBX * lengthB;
                cornerBY = positionY + sideBY * lengthB;
                cornerBZ = positionZ + sideBZ * lengthB;
            }
            f32 minX = mMin.x;
            f32 minY = mMin.y;
            if (minX > positionX) minX = positionX;
            mMin.x = minX;
            f32 minZ = mMin.z;
            if (minY > positionY) minY = positionY;
            mMin.y = minY;
            f32 maxX = mMax.x;
            if (minZ > positionZ) minZ = positionZ;
            mMin.z = minZ;
            if (!(maxX > positionX)) maxX = positionX;
            f32 oldMaxY = mMax.y;
            mMax.x = maxX;
            if (oldMaxY > positionY) positionY = oldMaxY;
            f32 oldMaxZ = mMax.z;
            mMax.y = positionY;
            f32 x32 = minX;
            f32 x33 = x16;
            if (oldMaxZ > positionZ) positionZ = oldMaxZ;
            mMax.z = positionZ;
            f32 minX2 = x32 > x33 ? x16 : minX;
            f32 x35 = minZ;
            f32 x36 = x18;
            mMin.x = minX2;
            if (minY > x17) minY = x17;
            f32 x37 = maxX;
            f32 x38 = x16;
            mMin.y = minY;
            if (x35 > x36) minZ = x18;
            f32 x39 = positionY;
            f32 x40 = x17;
            mMin.z = minZ;
            if (x37 > x38) x16 = maxX;
            f32 x41 = positionZ;
            f32 x42 = x18;
            mMax.x = x16;
            if (!(x39 > x40)) positionY = x17;
            f32 x43 = minX2;
            f32 x44 = cornerBX;
            mMax.y = positionY;
            if (x41 > x42) x18 = positionZ;
            f32 x45 = minY;
            f32 x46 = cornerBY;
            mMax.z = x18;
            if (x43 > x44) minX2 = cornerBX;
            f32 x47 = minZ;
            f32 x48 = cornerBZ;
            mMin.x = minX2;
            if (x45 > x46) minY = cornerBY;
            f32 x49 = x16;
            f32 x50 = cornerBX;
            mMin.y = minY;
            if (x47 > x48) minZ = cornerBZ;
            f32 x51 = positionY;
            f32 x52 = cornerBY;
            mMin.z = minZ;
            if (!(x49 > x50)) x16 = cornerBX;
            mMax.x = x16;
            f32 x53 = x18;
            f32 x54 = cornerBZ;
            if (!(x51 > x52)) positionY = cornerBY;
            i++;
            mMax.y = positionY;
            if (!(x53 > x54)) x18 = cornerBZ;
            mMax.z = x18;
        } while (mPrismNodeNum > i);
    }
    f32 sphereRadius = mData->mSphereRadius;
    mSphereRadiusSq = sphereRadius * sphereRadius;
    f32 minSphereRadius = sKclMinSphereRadius;
    f32 ownSphereRadius = field<f32>(buffer, 0x38);
    if (minSphereRadius > ownSphereRadius) minSphereRadius = ownSphereRadius;
    sKclMinSphereRadius = minSphereRadius;
    f32 minThickness = sKclMinThickness;
    f32 ownThickness = field<f32>(buffer, 0x10);
    if (minThickness > ownThickness) minThickness = ownThickness;
    sKclMinThickness = minThickness;
}

KclResource::KclResource()
{
    field<s32>(this, 0x24) = (s32)data_006F5B80;
    mLevel = 7;
    mArchive = 0xFF;
    mData = NULL;
    mPrismNodeNum = 0;
    mPrismNodes = NULL;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    mSphereRadiusSq = 0.0f;
}
