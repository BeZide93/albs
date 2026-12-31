#include "Collision/CollisionTriangle.hpp"

#include "Actor/ReactionNames.hpp"
#include "Collision/ClipPlane.hpp"
#include "Collision/KclTriangle.hpp"
#include "Collision/SweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CollisionTriangle::set(sead::Vector3f* corners, sead::Vector3f* normal)
{
    sead::Vector3f toCorner;
    sead::Vector3f side6;
    sead::Vector3f side5;
    sead::Vector3f side4;
    sead::Vector3f side3;
    sead::Vector3f side2;
    sead::Vector3f side;
    f32 x;
    mPosition.x = corners->x;
    mPosition.y = corners->y;
    mPosition.z = corners->z;
    mNormal.x = normal->x;
    mNormal.y = normal->y;
    mNormal.z = normal->z;
    side.setSub(*(sead::Vector3f*)((u8*)corners + 0xC), *corners);
    side2 = side;
    crossProduct(&mEdgeNormalB, &side2, normal);
    mEdgeNormalB.normalize();
    side3.setSub(*(sead::Vector3f*)((u8*)corners + 0x18), *corners);
    side4 = side3;
    crossProduct(&mEdgeNormalA, normal, &side4);
    mEdgeNormalA.normalize();
    side5.setSub(*(sead::Vector3f*)((u8*)corners + 0xC), *(sead::Vector3f*)((u8*)corners + 0x18));
    side6 = side5;
    crossProduct(&mEdgeNormalC, normal, &side6);
    mEdgeNormalC.normalize();
    toCorner.setSub(*(sead::Vector3f*)((u8*)corners + 0xC), *corners);
    f32 toCornerY = toCorner.y;
    f32 toCornerZ = toCorner.z;
    f32 toCornerX = toCorner.x;
    side6.y = toCornerY;
    side6.z = toCornerZ;
    mHeight = mEdgeNormalC.x * toCornerX + mEdgeNormalC.y * toCornerY + mEdgeNormalC.z * toCornerZ;
    f32 thickness = sKclMinThickness;
    mThickness = thickness;
    mThicknessSq = thickness * thickness;
}

void CollisionTriangle::set(KclData* data, KclPrism* prism, CollisionModel* model, sead::Vector3f* position)
{
    sead::Vector3f toWorldCorner;
    sead::Vector3f corner2;
    sead::Vector3f corner;
    sead::Vector3f toCorner2;
    sead::Vector3f toCorner;
    sead::Vector3f worldCorner;
    f32 x;
    ((KclTriangle*)this)->set(data, prism);
    mAttribute = mKclTriangle.mPrism->mAttribute;
    f32 thickness = mKclTriangle.mThickness;
    mThickness = thickness;
    mThicknessSq = thickness * thickness;
    if (!model || (model->mFlags & 6) == 0) {
        mPosition.setAdd(*position, mKclTriangle.mPosition);
        sead::Vector3f* normals = mKclTriangle.mData->mNormals;
        u16 normalIndex = mKclTriangle.mPrism->mNormalIndex;
        s32 normalWord = normalIndex * 3;
        s32 normal = (s32)((u8*)normals + normalWord * 4);
        mNormal.x = field<f32>(normals, normalWord * 4);
        mNormal.y = field<f32>(normal, 0x4);
        mNormal.z = field<f32>(normal, 0x8);
        sead::Vector3f* normals2 = mKclTriangle.mData->mNormals;
        u16 edgeNormalIndexA = mKclTriangle.mPrism->mEdgeNormalIndexA;
        s32 edgeNormalWordA = edgeNormalIndexA * 3;
        s32 edgeNormalA = (s32)((u8*)normals2 + edgeNormalWordA * 4);
        mEdgeNormalA.x = field<f32>(normals2, edgeNormalWordA * 4);
        mEdgeNormalA.y = field<f32>(edgeNormalA, 0x4);
        mEdgeNormalA.z = field<f32>(edgeNormalA, 0x8);
        sead::Vector3f* normals3 = mKclTriangle.mData->mNormals;
        u16 edgeNormalIndexB = mKclTriangle.mPrism->mEdgeNormalIndexB;
        s32 edgeNormalWordB = edgeNormalIndexB * 3;
        s32 edgeNormalB = (s32)((u8*)normals3 + edgeNormalWordB * 4);
        mEdgeNormalB.x = field<f32>(normals3, edgeNormalWordB * 4);
        mEdgeNormalB.y = field<f32>(edgeNormalB, 0x4);
        mEdgeNormalB.z = field<f32>(edgeNormalB, 0x8);
        sead::Vector3f* normals4 = mKclTriangle.mData->mNormals;
        u16 edgeNormalIndexC = mKclTriangle.mPrism->mEdgeNormalIndexC;
        s32 edgeNormalWordC = edgeNormalIndexC * 3;
        s32 edgeNormalC = (s32)((u8*)normals4 + edgeNormalWordC * 4);
        mEdgeNormalC.x = field<f32>(normals4, edgeNormalWordC * 4);
        mEdgeNormalC.y = field<f32>(edgeNormalC, 0x4);
        mEdgeNormalC.z = field<f32>(edgeNormalC, 0x8);
        mHeight = mKclTriangle.mPrism->mHeight;
        return;
    }
    transformVector(&mPosition, &model->mMatrix, &mKclTriangle.mPosition);
    mPosition.setAdd(mPosition, *position);
    u16 normalIndex2 = mKclTriangle.mPrism->mNormalIndex;
    sead::Vector3f* normal2 = &mKclTriangle.mData->mNormals[normalIndex2];
    if ((model->mFlags & 6) == 0) {
        mNormal.x = normal2->x;
        mNormal.y = normal2->y;
        mNormal.z = normal2->z;
    } else {
        transformVector(&mNormal, &model->mNormalMatrix, normal2);
        mNormal.normalize();
    }
    u16 edgeNormalIndexA2 = mKclTriangle.mPrism->mEdgeNormalIndexA;
    sead::Vector3f* edgeNormalA2 = &mKclTriangle.mData->mNormals[edgeNormalIndexA2];
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalA.x = edgeNormalA2->x;
        mEdgeNormalA.y = edgeNormalA2->y;
        mEdgeNormalA.z = edgeNormalA2->z;
    } else {
        transformVector(&mEdgeNormalA, &model->mNormalMatrix, edgeNormalA2);
        mEdgeNormalA.normalize();
    }
    u16 edgeNormalIndexB2 = mKclTriangle.mPrism->mEdgeNormalIndexB;
    sead::Vector3f* edgeNormalB2 = &mKclTriangle.mData->mNormals[edgeNormalIndexB2];
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalB.x = edgeNormalB2->x;
        mEdgeNormalB.y = edgeNormalB2->y;
        mEdgeNormalB.z = edgeNormalB2->z;
    } else {
        transformVector(&mEdgeNormalB, &model->mNormalMatrix, edgeNormalB2);
        mEdgeNormalB.normalize();
    }
    u16 edgeNormalIndexC2 = mKclTriangle.mPrism->mEdgeNormalIndexC;
    sead::Vector3f* edgeNormalC2 = &mKclTriangle.mData->mNormals[edgeNormalIndexC2];
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalC.x = edgeNormalC2->x;
        mEdgeNormalC.y = edgeNormalC2->y;
        mEdgeNormalC.z = edgeNormalC2->z;
    } else {
        transformVector(&mEdgeNormalC, &model->mNormalMatrix, edgeNormalC2);
        mEdgeNormalC.normalize();
    }
    if ((model->mFlags & 2) == 0) {
        mHeight = model->mScale.x * mKclTriangle.mPrism->mHeight;
        return;
    }
    KclPrism* prism2 = mKclTriangle.mPrism;
    u16 edgeNormalIndexC3 = prism2->mEdgeNormalIndexC;
    toCorner.setMul(mKclTriangle.mData->mNormals[edgeNormalIndexC3], prism2->mHeight);
    toCorner2 = toCorner;
    corner2.setAdd(toCorner2, mKclTriangle.mPosition);
    corner = corner2;
    transformVector(&worldCorner, &model->mMatrix, &corner);
    worldCorner.setAdd(worldCorner, *position);
    toWorldCorner.setSub(worldCorner, mPosition);
    f32 toWorldX = toWorldCorner.x;
    f32 toWorldY = toWorldCorner.y;
    f32 toWorldZ = toWorldCorner.z;
    corner.x = toWorldX;
    corner.y = toWorldY;
    corner.z = toWorldZ;
    mHeight = mEdgeNormalC.x * toWorldX + mEdgeNormalC.y * toWorldY + mEdgeNormalC.z * toWorldZ;
}

void CollisionTriangle::setTransformed(CollisionTriangle* triangle, CollisionModel* model, sead::Vector3f* position)
{
    sead::Vector3f toWorldCorner;
    sead::Vector3f corner2;
    sead::Vector3f corner;
    sead::Vector3f toCorner2;
    sead::Vector3f worldCorner;
    sead::Vector3f toCorner;
    f32 height;
    f32 x;
    mAttribute = triangle->mAttribute;
    f32 thickness = triangle->mThickness;
    mThickness = thickness;
    mThicknessSq = thickness * thickness;
    if (!model || (model->mFlags & 6) == 0) {
        mPosition.setAdd(*position, triangle->mPosition);
        mNormal = triangle->mNormal;
        mEdgeNormalA = triangle->mEdgeNormalA;
        mEdgeNormalB = triangle->mEdgeNormalB;
        mEdgeNormalC = triangle->mEdgeNormalC;
        mHeight = triangle->mHeight;
        return;
    }
    transformVector(&mPosition, &model->mMatrix, &triangle->mPosition);
    mPosition.setAdd(mPosition, *position);
    if ((model->mFlags & 6) == 0) {
        mNormal = triangle->mNormal;
    } else {
        transformVector(&mNormal, &model->mNormalMatrix, &triangle->mNormal);
        mNormal.normalize();
    }
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalA = triangle->mEdgeNormalA;
    } else {
        transformVector(&mEdgeNormalA, &model->mNormalMatrix, &triangle->mEdgeNormalA);
        mEdgeNormalA.normalize();
    }
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalB = triangle->mEdgeNormalB;
    } else {
        transformVector(&mEdgeNormalB, &model->mNormalMatrix, &triangle->mEdgeNormalB);
        mEdgeNormalB.normalize();
    }
    if ((model->mFlags & 6) == 0) {
        mEdgeNormalC = triangle->mEdgeNormalC;
    } else {
        transformVector(&mEdgeNormalC, &model->mNormalMatrix, &triangle->mEdgeNormalC);
        mEdgeNormalC.normalize();
    }
    if ((model->mFlags & 2) == 0) {
        height = model->mScale.x * triangle->mHeight;
    } else {
        toCorner.setMul(triangle->mEdgeNormalC, triangle->mHeight);
        toCorner2 = toCorner;
        corner2.setAdd(toCorner2, triangle->mPosition);
        corner = corner2;
        transformVector(&worldCorner, &model->mMatrix, &corner);
        worldCorner.setAdd(worldCorner, *position);
        toWorldCorner.setSub(worldCorner, mPosition);
        f32 toWorldX = toWorldCorner.x;
        f32 toWorldY = toWorldCorner.y;
        f32 toWorldZ = toWorldCorner.z;
        corner.x = toWorldX;
        corner.y = toWorldY;
        corner.z = toWorldZ;
        height = mEdgeNormalC.x * toWorldX + mEdgeNormalC.y * toWorldY + mEdgeNormalC.z * toWorldZ;
    }
    mHeight = height;
}

CollisionTriangle::CollisionTriangle()
{
    mKclTriangle.mData = NULL;
    mKclTriangle.mPrism = NULL;
    mKclTriangle.mPrismIndex = 0;
    mKclTriangle.mThickness = 1.0f;
    mAttribute = 0x1F;
}

ClipPlane::ClipPlane()
{

}
