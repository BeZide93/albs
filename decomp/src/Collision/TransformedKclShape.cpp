#include "Collision/TransformedKclShape.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/ReactionNames.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/KclResource.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool TransformedKclShape::checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query)
{
    s32 bd8[45];
    f32 y;
    s32 checkFunction;
    s32 checkAdjust;
    u16 nextPrism;
    f32 x;
    u8 flags = mModel.mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mModel.mMinScale = 1.0f;
            mModel.mInverseMinScale = 1.0f;
            copyMatrix(&mModel.mMatrix, &mModel.mRotation);
        } else {
            f32 minScale = mModel.mScale.z;
            f32 x5 = mModel.mScale.x;
            y = mModel.mScale.y;
            if (!(x5 < y)) {
                if (minScale > y) minScale = y;
            } else if (x5 < minScale) {
                minScale = x5;
            }
            mModel.mMinScale = minScale;
            mModel.mInverseMinScale = 1.0f / minScale;
            f32 scaleYBits = mModel.mScale.y;
            f32 scaleZBits = mModel.mScale.z;
            mModel.mMatrix.m[0][0] = mModel.mScale.x;
            mModel.mMatrix.m[0][1] = 0.0f;
            mModel.mMatrix.m[0][2] = 0.0f;
            mModel.mMatrix.m[1][0] = 0.0f;
            mModel.mMatrix.m[1][1] = scaleYBits;
            mModel.mMatrix.m[1][2] = 0.0f;
            mModel.mMatrix.m[2][0] = 0.0f;
            mModel.mMatrix.m[2][1] = 0.0f;
            mModel.mMatrix.m[2][2] = scaleZBits;
            if ((mModel.mFlags & 4) != 0) multiplyMatrix(&mModel.mMatrix, &mModel.mRotation, &mModel.mMatrix);
        }
        if ((mModel.mFlags & 6) != 0) {
            invertMatrix(&mModel.mInverseMatrix, &mModel.mMatrix);
            invertTransposeMatrix(&mModel.mNormalMatrix, &mModel.mMatrix);
        }
        mModel.mFlags &= ~8;
    }
    if ((mModel.mFlags & 6) == 0) return KclShape::checkSphere(correction, query);
    copy<8>(bd8, query);
    copy<7>((void*)((s32)bd8 + 32), &query->mStart);
    if (query->mUsesCachedPolygons && !mHasSeveralSweeps) {
        ((sead::Vector3f*)((s32)bd8 + 0x58))->setAdd(*query->mEnd, query->mOrigin);
        f32 toCenterX = mSweepCenter.x - field<f32>(bd8, 0x58);
        f32 toCenterY = mSweepCenter.y - field<f32>(bd8, 0x5C);
        f32 toCenterZ = mSweepCenter.z - field<f32>(bd8, 0x60);
        f32 maxDistance = mSweepRadius - query->mRadius;
        if (toCenterX * toCenterX + toCenterY * toCenterY + toCenterZ * toCenterZ > maxDistance * maxDistance) field<u8>(bd8, 0x28) = 0;
    }
    transformVector((sead::Vector3f*)((s32)bd8 + 0x30), &mModel.mInverseMatrix, &query->mOrigin);
    field<f32>(bd8, 0x2C) = query->mRadius * mModel.mInverseMinScale;
    ((sead::Vector3f*)((s32)bd8 + 0x68))->setSub(*query->mStart, mPosition);
    transformVector((sead::Vector3f*)((s32)bd8 + 0x68), &mModel.mInverseMatrix, (sead::Vector3f*)((s32)bd8 + 0x68));
    ((sead::Vector3f*)((s32)bd8 + 0x68))->setAdd(*(sead::Vector3f*)((s32)bd8 + 0x68), *(sead::Vector3f*)((s32)bd8 + 0x30));
    ((sead::Vector3f*)((s32)bd8 + 0x3C))->setSub(*query->mEnd, mPosition);
    transformVector((sead::Vector3f*)((s32)bd8 + 0x3C), &mModel.mInverseMatrix, (sead::Vector3f*)((s32)bd8 + 0x3C));
    ((sead::Vector3f*)((s32)bd8 + 0x3C))->setAdd(*(sead::Vector3f*)((s32)bd8 + 0x3C), *(sead::Vector3f*)((s32)bd8 + 0x30));
    ((sead::Vector3f*)((s32)bd8 + 0x58))->setSub(mPosition, mPrevPosition);
    copy<3>((void*)((s32)bd8 + 0x48), (void*)((s32)bd8 + 0x58));
    transformVector((sead::Vector3f*)((s32)bd8 + 0x74), &mModel.mInverseMatrix, (sead::Vector3f*)((s32)bd8 + 0x48));
    ((sead::Vector3f*)((s32)bd8 + 0x68))->setAdd(*(sead::Vector3f*)((s32)bd8 + 0x68), *(sead::Vector3f*)((s32)bd8 + 0x74));
    field<s32>(bd8, 0x1C) = (s32)bd8 + 0x3C;
    field<s32>(bd8, 0x20) = (s32)bd8 + 0x68;
    f32 radiusBits = field<f32>(bd8, 0x2C);
    sKclSphereCenter.x = field<f32>(bd8, 0x3C);
    sKclSphereCenter.y = field<f32>(bd8, 0x40);
    f32 centerZ = field<f32>(bd8, 0x44);
    sKclSphereRadius = radiusBits;
    sKclSphereCenter.z = centerZ;
    sKclIsHit = false;
    sKclIsTouched = false;
    sKclIsStopped = false;
    data_0073083C = 3.40282347e38f;
    sKclModel = &mModel;
    sKclSphereQuery = (SphereSweepQuery*)bd8;
    sKclCorrection = correction;
    if (!&mModel) {
        sKclThickness = sKclMinThickness;
    } else {
        sKclThickness = sKclMinThickness * mModel.mInverseMinScale;
    }
    sKclMovement.setSub(*(sead::Vector3f*)field<s32>(bd8, 0x1C), *(sead::Vector3f*)field<s32>(bd8, 0x20));
    sKclMoveLength = field<f32>(bd8, 0x24);
    s32 start = field<s32>(bd8, 0x20);
    f32 startX = field<f32>(start, 0x0);
    f32 startY = field<f32>(start, 0x4);
    sKclSphereStart.z = field<f32>(start, 0x8);
    sKclSphereStart.x = startX;
    sKclSphereStart.y = startY;
    mPrismList = NULL;
    if (field<u8>(bd8, 0x29) != 0) {
        checkFunction = data_00694750;
        checkAdjust = data_00694754;
    } else {
        checkFunction = data_00694758;
        checkAdjust = data_0069475C;
    }
    field<s32>(bd8, 0x60) = checkFunction;
    field<s32>(bd8, 0x64) = checkAdjust;
    field<s32>(bd8, 0x58) = (s32)data_006F7BD8;
    field<s32>(bd8, 0x5C) = (s32)this;
    if (field<u8>(bd8, 0x28) == 0) {
        f32 sphereRadius = sKclSphereRadius;
        if (!(sphereRadius > mData->mSphereRadius)) {
            visitPolygonsAt(&sKclSphereCenter, field<s32>(bd8, 0x14), (KclPolygonDelegate*)((s32)bd8 + 0x58));
        } else {
            ((sead::Vector3f*)((s32)bd8 + 128))->setMul(sead::Vector3f::ones, sphereRadius);
            copy<3>((void*)((s32)bd8 + 0x8C), (void*)((s32)bd8 + 128));
            ((sead::Vector3f*)((s32)bd8 + 0xA4))->setAdd(sKclSphereCenter, *(sead::Vector3f*)((s32)bd8 + 0x8C));
            ((sead::Vector3f*)((s32)bd8 + 0x98))->setSub(sKclSphereCenter, *(sead::Vector3f*)((s32)bd8 + 0x8C));
            visitPolygonsInBox((sead::Vector3f*)((s32)bd8 + 0x98), (sead::Vector3f*)((s32)bd8 + 0xA4), field<s32>(bd8, 0x14), (KclPolygonDelegate*)((s32)bd8 + 0x58));
        }
    } else {
        sKclCodeMask = field<s32>(bd8, 0x14);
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
                        if (slitKind == 8) goto LFF;
                    } else if (slitKind == 9) {
                        goto LFF;
                    }
                    vcall<void>(((s32)bd8 + 0x58), 0x0, (s32)this);
                }
            LFF:;
                nextPrism = entry[1];
                entry = &entry[1];
            } while (nextPrism != 0);
        }
    }
    return sKclIsHit;
}

void TransformedKclShape::updateBounds()
{
    f32 x;
    KclResource* resource = mResource;
    mMin = resource->mMin;
    mMax = resource->mMax;
    mModel.transformBox((sead::BoundBox3f*)&mMin);
    f32 positionX = mPosition.x;
    f32 positionY = mPosition.y;
    f32 positionZ = mPosition.z;
    mMin.x += positionX;
    mMin.y += positionY;
    mMin.z += positionZ;
    mMax.x += positionX;
    mMax.y += positionY;
    mMax.z += positionZ;
}

void TransformedKclShape::toLocalPosition(sead::Vector3f* out, sead::Vector3f* position)
{
    f32 x;
    u8 flags = mModel.mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mModel.mMinScale = 1.0f;
            mModel.mInverseMinScale = 1.0f;
            copyMatrix(&mModel.mMatrix, &mModel.mRotation);
        } else {
            f32 scaleX = mModel.mScale.x;
            f32 y = mModel.mScale.y;
            f32 minScale = mModel.mScale.z;
            if (!(scaleX < y)) {
                if (minScale > y) minScale = y;
            } else if (scaleX < minScale) {
                minScale = scaleX;
            }
            mModel.mMinScale = minScale;
            mModel.mInverseMinScale = 1.0f / minScale;
            f32 scaleZBits = mModel.mScale.z;
            mModel.mMatrix.m[0][0] = mModel.mScale.x;
            mModel.mMatrix.m[0][1] = 0.0f;
            mModel.mMatrix.m[0][2] = 0.0f;
            mModel.mMatrix.m[1][0] = 0.0f;
            mModel.mMatrix.m[1][1] = y;
            mModel.mMatrix.m[1][2] = 0.0f;
            mModel.mMatrix.m[2][0] = 0.0f;
            mModel.mMatrix.m[2][1] = 0.0f;
            mModel.mMatrix.m[2][2] = scaleZBits;
            if ((mModel.mFlags & 4) != 0) multiplyMatrix(&mModel.mMatrix, &mModel.mRotation, &mModel.mMatrix);
        }
        if ((mModel.mFlags & 6) != 0) {
            invertMatrix(&mModel.mInverseMatrix, &mModel.mMatrix);
            invertTransposeMatrix(&mModel.mNormalMatrix, &mModel.mMatrix);
        }
        mModel.mFlags &= ~8;
    }
    out->setSub(*position, mPosition);
    if ((mModel.mFlags & 6) == 0) return;
    transformVector(out, &mModel.mInverseMatrix, out);
}

void TransformedKclShape::toLocalLength(f32* out, f32 length)
{
    f32 x;
    u8 flags = mModel.mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mModel.mMinScale = 1.0f;
            mModel.mInverseMinScale = 1.0f;
            copyMatrix(&mModel.mMatrix, &mModel.mRotation);
        } else {
            f32 minScale = mModel.mScale.z;
            f32 scaleX = mModel.mScale.x;
            f32 y = mModel.mScale.y;
            if (!(scaleX < y)) {
                if (minScale > y) minScale = y;
            } else if (scaleX < minScale) {
                minScale = scaleX;
            }
            mModel.mMinScale = minScale;
            mModel.mInverseMinScale = 1.0f / minScale;
            f32 scaleZBits = mModel.mScale.z;
            mModel.mMatrix.m[0][0] = mModel.mScale.x;
            mModel.mMatrix.m[0][1] = 0.0f;
            mModel.mMatrix.m[0][2] = 0.0f;
            mModel.mMatrix.m[1][0] = 0.0f;
            mModel.mMatrix.m[1][1] = y;
            mModel.mMatrix.m[1][2] = 0.0f;
            mModel.mMatrix.m[2][0] = 0.0f;
            mModel.mMatrix.m[2][1] = 0.0f;
            mModel.mMatrix.m[2][2] = scaleZBits;
            if ((mModel.mFlags & 4) != 0) multiplyMatrix(&mModel.mMatrix, &mModel.mRotation, &mModel.mMatrix);
        }
        if ((mModel.mFlags & 6) != 0) {
            invertMatrix(&mModel.mInverseMatrix, &mModel.mMatrix);
            invertTransposeMatrix(&mModel.mNormalMatrix, &mModel.mMatrix);
        }
        mModel.mFlags &= ~8;
    }
    if ((mModel.mFlags & 6) == 0) {
        *out = length;
    } else {
        *out = mModel.mInverseMinScale * length;
    }
}

bool TransformedKclShape::checkLine(sead::BoundBox3f* correction, SweepQuery* query)
{
    sead::Vector3f localStart;
    sead::Vector3f localEnd;
    KclPolygonDelegate delegate;
    s32 localQuery[16];
    sead::BoundBox3f box;
    u16 nextPrism;
    f32 x;
    u8 flags = mModel.mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mModel.mMinScale = 1.0f;
            mModel.mInverseMinScale = 1.0f;
            copyMatrix(&mModel.mMatrix, &mModel.mRotation);
        } else {
            f32 minScale = mModel.mScale.z;
            f32 x5 = mModel.mScale.x;
            f32 scaleY = mModel.mScale.y;
            if (!(x5 < scaleY)) {
                if (minScale > scaleY) minScale = scaleY;
            } else if (x5 < minScale) {
                minScale = x5;
            }
            mModel.mMinScale = minScale;
            mModel.mInverseMinScale = 1.0f / minScale;
            f32 scaleYBits = mModel.mScale.y;
            f32 z2 = mModel.mScale.z;
            mModel.mMatrix.m[0][0] = mModel.mScale.x;
            mModel.mMatrix.m[0][1] = 0.0f;
            mModel.mMatrix.m[0][2] = 0.0f;
            mModel.mMatrix.m[1][0] = 0.0f;
            mModel.mMatrix.m[1][1] = scaleYBits;
            mModel.mMatrix.m[1][2] = 0.0f;
            mModel.mMatrix.m[2][0] = 0.0f;
            mModel.mMatrix.m[2][1] = 0.0f;
            mModel.mMatrix.m[2][2] = z2;
            if ((mModel.mFlags & 4) != 0) multiplyMatrix(&mModel.mMatrix, &mModel.mRotation, &mModel.mMatrix);
        }
        if ((mModel.mFlags & 6) != 0) {
            invertMatrix(&mModel.mInverseMatrix, &mModel.mMatrix);
            invertTransposeMatrix(&mModel.mNormalMatrix, &mModel.mMatrix);
        }
        mModel.mFlags &= ~8;
    }
    if ((mModel.mFlags & 6) == 0) return KclShape::checkLine(correction, query);
    memcpy(localQuery, query, 0x2A);
    field<f32>(localQuery, 0x2C) = 0.0f;
    copy<3>((void*)((s32)localQuery + 0x30), (void*)&sead::Vector3f::zero);
    if (query->mUsesCachedPolygons && !mHasSeveralSweeps) {
        f32 sweepRadius = mSweepRadius;
        sead::Vector3f* end = query->mEnd;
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
            if (!(sweepRadius * sweepRadius < startX * startX + startY * startY + startZ * startZ)) goto L7A;
        }
        field<u8>(localQuery, 0x28) = 0;
    }
L7A:;
    localStart.setSub(*query->mStart, mPosition);
    transformVector(&localStart, &mModel.mInverseMatrix, &localStart);
    localEnd.setSub(*query->mEnd, mPosition);
    transformVector(&localEnd, &mModel.mInverseMatrix, &localEnd);
    field<s32>(localQuery, 0x1C) = (s32)&localEnd;
    field<s32>(localQuery, 0x20) = (s32)&localStart;
    sKclLineStart = localStart;
    sKclLineEnd = localEnd;
    sKclIsHit = false;
    sKclIsTouched = false;
    sKclIsStopped = false;
    data_0073083C = 3.40282347e38f;
    sKclLineQuery = (SphereSweepQuery*)localQuery;
    sKclModel = &mModel;
    sKclCorrection = correction;
    sKclMovement.setSub(localEnd, localStart);
    if (!&mModel) {
        sKclThickness = sKclMinThickness;
    } else {
        sKclThickness = sKclMinThickness * mModel.mInverseMinScale;
    }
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
                        if (slitKind == 8) goto LE5;
                    } else if (slitKind == 9) {
                        goto LE5;
                    }
                    delegate.invoke(this);
                }
            LE5:;
                nextPrism = entry[1];
                entry = &entry[1];
            } while (nextPrism != 0);
        }
    }
    return sKclIsHit;
}

void CollisionModel::transformBox(sead::BoundBox3f* box)
{
    s32 corners[24];
    sead::Vector3f corner;
    f32 y;
    f32 x;
    u8 flags = mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mMinScale = 1.0f;
            mInverseMinScale = 1.0f;
            copyMatrix(&mMatrix, &mRotation);
        } else {
            f32 scaleX = mScale.x;
            y = mScale.y;
            f32 scaleZ = mScale.z;
            if (!(scaleX < y)) {
                if (y < scaleZ) goto L19;
            } else if (scaleX < scaleZ) {
                y = scaleX;
                goto L19;
            }
            y = scaleZ;
        L19:;
            mMinScale = y;
            mInverseMinScale = 1.0f / y;
            f32 scaleYBits = mScale.y;
            mMatrix.m[0][0] = mScale.x;
            mMatrix.m[0][1] = 0.0f;
            mMatrix.m[0][2] = 0.0f;
            mMatrix.m[1][0] = 0.0f;
            mMatrix.m[1][1] = scaleYBits;
            mMatrix.m[1][2] = 0.0f;
            mMatrix.m[2][0] = 0.0f;
            mMatrix.m[2][1] = 0.0f;
            mMatrix.m[2][2] = scaleZ;
            if ((mFlags & 4) != 0) multiplyMatrix(&mMatrix, &mRotation, &mMatrix);
        }
        if ((mFlags & 6) != 0) {
            invertMatrix(&mInverseMatrix, &mMatrix);
            invertTransposeMatrix(&mNormalMatrix, &mMatrix);
        }
        mFlags &= ~8;
    }
    if ((mFlags & 6) != 0) {
        __aeabi_vec_ctor_nocookie_nodtor(corners, (void*)&constructVector3f, 0xC, 8);
        copy<3>(corners, box);
        s32 y3 = bits(box->mMin.y);
        s32 z2 = bits(box->mMin.z);
        field<s32>(corners, 0xC) = bits(box->mMax.x);
        field<s32>(corners, 0x10) = y3;
        field<s32>(corners, 0x14) = z2;
        s32 y4 = bits(box->mMin.y);
        s32 z3 = bits(box->mMax.z);
        field<s32>(corners, 0x18) = bits(box->mMax.x);
        field<s32>(corners, 0x1C) = y4;
        field<s32>(corners, 0x20) = z3;
        s32 z4 = bits(box->mMax.z);
        copy<2>((void*)((s32)corners + 0x24), box);
        field<s32>(corners, 0x2C) = z4;
        s32 y5 = bits(box->mMax.y);
        s32 z5 = bits(box->mMin.z);
        field<s32>(corners, 0x30) = bits(box->mMin.x);
        field<s32>(corners, 0x34) = y5;
        field<s32>(corners, 0x38) = z5;
        s32 x22 = bits(box->mMax.x);
        s32 y6 = bits(box->mMax.y);
        field<s32>(corners, 0x44) = bits(box->mMin.z);
        field<s32>(corners, 0x3C) = x22;
        field<s32>(corners, 0x40) = y6;
        copy<3>((void*)((s32)corners + 0x48), &box->mMax);
        s32 i = 0;
        s32 x23 = bits(box->mMin.x);
        s32 z6 = bits(box->mMax.z);
        field<s32>(corners, 0x58) = bits(box->mMax.y);
        field<s32>(corners, 0x54) = x23;
        field<s32>(corners, 0x5C) = z6;
        box->mMin.x = 3.40282347e38f;
        box->mMin.y = 3.40282347e38f;
        box->mMin.z = 3.40282347e38f;
        box->mMax.x = -3.40282347e38f;
        box->mMax.y = -3.40282347e38f;
        box->mMax.z = -3.40282347e38f;
        do {
            transformVector(&corner, &mMatrix, (sead::Vector3f*)((s32)corners + i * 0xC));
            f32 cornerX = corner.x;
            f32 minX = box->mMin.x;
            i++;
            f32 minY = box->mMin.y;
            if (minX > cornerX) minX = cornerX;
            box->mMin.x = minX;
            f32 cornerY = corner.y;
            f32 minZ = box->mMin.z;
            if (!(minY > cornerY)) cornerY = minY;
            box->mMin.y = cornerY;
            f32 cornerZ = corner.z;
            f32 oldMaxX = box->mMax.x;
            if (minZ > cornerZ) minZ = cornerZ;
            box->mMin.z = minZ;
            f32 maxX = corner.x;
            f32 oldMaxY = box->mMax.y;
            if (oldMaxX > maxX) maxX = oldMaxX;
            box->mMax.x = maxX;
            f32 maxY = corner.y;
            f32 maxZ = box->mMax.z;
            if (oldMaxY > maxY) maxY = oldMaxY;
            box->mMax.y = maxY;
            f32 cornerZ2 = corner.z;
            if (!(maxZ > cornerZ2)) maxZ = cornerZ2;
            box->mMax.z = maxZ;
        } while (i < 8);
    }
}
