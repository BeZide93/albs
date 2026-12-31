#include "Collision/CollisionModelTransform.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ClipTriangle.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_00436438();

void CollisionModel::setRotation(sead::Matrix33f* rotation)
{
    s32 newFlags;
    s32 isEqual;
    f32 difference00 = rotation->m[0][0] - mRotation.m[0][0];
    if (-1.1920929e-7f <= difference00 && difference00 <= 1.1920929e-7f) {
        f32 difference01 = rotation->m[0][1] - mRotation.m[0][1];
        if (-1.1920929e-7f <= difference01 && difference01 <= 1.1920929e-7f) {
            f32 difference02 = rotation->m[0][2] - mRotation.m[0][2];
            if (-1.1920929e-7f <= difference02 && difference02 <= 1.1920929e-7f) {
                f32 difference10 = rotation->m[1][0] - mRotation.m[1][0];
                if (-1.1920929e-7f <= difference10 && difference10 <= 1.1920929e-7f) {
                    f32 difference11 = rotation->m[1][1] - mRotation.m[1][1];
                    if (-1.1920929e-7f <= difference11 && difference11 <= 1.1920929e-7f) {
                        f32 difference12 = rotation->m[1][2] - mRotation.m[1][2];
                        if (-1.1920929e-7f <= difference12 && difference12 <= 1.1920929e-7f) {
                            f32 difference20 = rotation->m[2][0] - mRotation.m[2][0];
                            if (-1.1920929e-7f <= difference20 && difference20 <= 1.1920929e-7f) {
                                f32 difference21 = rotation->m[2][1] - mRotation.m[2][1];
                                if (-1.1920929e-7f <= difference21 && difference21 <= 1.1920929e-7f) {
                                    f32 difference22 = rotation->m[2][2] - mRotation.m[2][2];
                                    if (-1.1920929e-7f <= difference22 && difference22 <= 1.1920929e-7f) {
                                        isEqual = 1;
                                        goto L56;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isEqual = 0;
L56:;
    if ((isEqual ^ 1) != 0) {
        s32 flags = mFlags | 8;
        mFlags = flags;
        if (bits(rotation->m[0][0]) == 0x3F800000 && rotation->m[0][1] == 0.0f && rotation->m[0][2] == 0.0f && rotation->m[1][0] == 0.0f && bits(rotation->m[1][1]) == 0x3F800000 && rotation->m[1][2] == 0.0f && rotation->m[2][0] == 0.0f && rotation->m[2][1] == 0.0f && bits(rotation->m[2][2]) == 0x3F800000) {
            mRotation.m[0][0] = 1.0f;
            mRotation.m[0][1] = 0.0f;
            mRotation.m[0][2] = 0.0f;
            newFlags = flags & ~4;
            mRotation.m[1][0] = 0.0f;
            mRotation.m[1][1] = 1.0f;
            mRotation.m[1][2] = 0.0f;
            mRotation.m[2][0] = 0.0f;
            mRotation.m[2][1] = 0.0f;
            mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&mRotation, rotation);
            newFlags = mFlags | 4;
        }
        mFlags = newFlags;
    }
}

void CollisionModel::setScale(sead::Vector3f* scale)
{
    s32 isEqual;
    s32 newFlags;
    f32 differenceX = scale->x - mScale.x;
    if (-1.1920929e-7f <= differenceX && differenceX <= 1.1920929e-7f) {
        f32 differenceY = scale->y - mScale.y;
        if (-1.1920929e-7f <= differenceY && differenceY <= 1.1920929e-7f) {
            f32 differenceZ = scale->z - mScale.z;
            if (-1.1920929e-7f <= differenceZ && differenceZ <= 1.1920929e-7f) {
                isEqual = 1;
                goto L1F;
            }
        }
    }
    isEqual = 0;
L1F:;
    if ((isEqual ^ 1) != 0) {
        mFlags |= 8;
        f32 scaleX = scale->x;
        f32 fromOneX = scaleX - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= fromOneX && fromOneX <= 1.1920929e-7f) {
            f32 fromOneY = scale->y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= fromOneY && fromOneY <= 1.1920929e-7f) {
                f32 fromOneZ = scale->z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= fromOneZ && fromOneZ <= 1.1920929e-7f) {
                    mScale.x = sead::Vector3f::ones.x;
                    mScale.y = flt((s32)data_007A9258);
                    mScale.z = flt((s32)data_007A925C);
                    newFlags = mFlags & ~2;
                    goto L4F;
                }
            }
        }
        mScale.x = scaleX;
        mScale.y = scale->y;
        mScale.z = scale->z;
        newFlags = mFlags | 2;
    L4F:;
        mFlags = newFlags;
    }
}

void CollisionModel::setPosition(sead::Vector3f* position)
{
    CollisionShape* shape = mShape;
    shape->mPosition.x = position->x;
    shape->mPosition.y = position->y;
    shape->mPosition.z = position->z;
}

void CollisionModel::updateMatrices()
{
    f32 x;
    u8 flags = mFlags;
    if ((flags & 8) != 0) {
        if ((flags & 2) == 0) {
            mMinScale = 1.0f;
            mInverseMinScale = 1.0f;
            copyMatrix(&mMatrix, &mRotation);
        } else {
            f32 minScale = mScale.z;
            f32 scaleX = mScale.x;
            f32 scaleY = mScale.y;
            if (!(scaleX < scaleY)) {
                if (minScale > scaleY) minScale = scaleY;
            } else if (scaleX < minScale) {
                minScale = scaleX;
            }
            mMinScale = minScale;
            mInverseMinScale = 1.0f / minScale;
            f32 scaleZ = mScale.z;
            mMatrix.m[0][0] = mScale.x;
            mMatrix.m[0][1] = 0.0f;
            mMatrix.m[0][2] = 0.0f;
            mMatrix.m[1][0] = 0.0f;
            mMatrix.m[1][1] = scaleY;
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
}

SweepQuery::SweepQuery(ContactQuery* query)
{
    f32 contactDelegate = flt((s32)query->mContactDelegate);
    f32 filterDelegate = flt((s32)query->mFilterDelegate);
    f32 ownerId = flt(query->mOwnerId);
    f32 room = field<f32>(query, 0x10);
    f32 codeMask = flt(query->mCodeMask);
    f32 hitAttr = flt((s32)query->mHitAttr);
    (f32&)mCorrection = flt((s32)query->mCorrection);
    (f32&)mContactDelegate = contactDelegate;
    (f32&)mFilterDelegate = filterDelegate;
    (f32&)mOwnerId = ownerId;
    field<f32>(this, 0x10) = room;
    (f32&)mCodeMask = codeMask;
    (f32&)mHitAttr = hitAttr;
    mEnd = NULL;
    mStart = NULL;
    mLength = 0.0f;
    mUsesCachedPolygons = false;
    mIgnoresSideHits = true;
}

// Shows the contact from the other shape's side.
void ContactInfo::flip()
{
    sead::Vector3f offset;
    sead::Vector3f scaledNormal;
    f32 x;
    scaledNormal.setMul(mNormal, mDepth);
    offset = scaledNormal;
    mPosition.setAdd(mPosition, offset);
    f32 normalX = -mNormal.x;
    f32 normalZ = -mNormal.z;
    f32 normalY = -mNormal.y;
    offset.x = normalX;
    mNormal.x = normalX;
    mNormal.y = normalY;
    mNormal.z = normalZ;
}

void func_00436428(sead::ListNode* a0)
{
    a0->mPrev = NULL;
    a0->mNext = NULL;
}

S_00436438::S_00436438()
{
    unk48 = 0;
}

// The constructor of ClipTriangle.
s32 func_00436444(ClipTriangle* a0, s32 a1, s32 a2, s32 a3)
{
    a0->mTriangle.mKclTriangle.mData = NULL;
    a0->mTriangle.mKclTriangle.mPrism = NULL;
    a0->mTriangle.mKclTriangle.mPrismIndex = 0;
    a0->mTriangle.mKclTriangle.mThickness = 1.0f;
    a0->mTriangle.mAttribute = 0x1F;
    a0->unkA4 = 0;
    a0->unkA8 = 2;
    a0->unkAC = NULL;
    if (a0->unkB0) a0->unkAC = (S_00100118*)a0->unkB0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)a0->unkB0, (void*)&func_00436438, 0x4C, 2);
    return (s32)a0;
}
