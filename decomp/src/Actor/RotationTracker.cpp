#include "Actor/RotationTracker.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/RotationTrackerTypes.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Types.hpp"

void RotationTracker::getMove(sead::Vector3f* out, sead::Vector3f* position)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Matrix33f matrix;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (mIsDirty) {
        if (!mIsOrthonormal) {
            invertMatrix(&matrix, &mPrevRotation);
            multiplyMatrix(&mTurn, &mRotation, &matrix);
        } else {
            f32 m = mPrevRotation.m[0][0];
            f32 m2 = mRotation.m[0][0];
            f32 m3 = mPrevRotation.m[0][1];
            f32 m4 = mRotation.m[0][1];
            f32 m5 = mPrevRotation.m[1][0];
            f32 m6 = mPrevRotation.m[1][1];
            f32 m7 = mPrevRotation.m[0][2];
            f32 m8 = mPrevRotation.m[1][2];
            f32 m10 = mPrevRotation.m[2][0];
            f32 m9 = mPrevRotation.m[2][1];
            f32 m11 = mRotation.m[0][2];
            f32 m12 = mRotation.m[1][0];
            f32 m13 = mRotation.m[1][1];
            f32 m14 = mRotation.m[2][0];
            f32 m15 = mRotation.m[2][1];
            f32 m16 = mPrevRotation.m[2][2];
            f32 m17 = mRotation.m[1][2];
            f32 m18 = mRotation.m[2][2];
            mTurn.m[1][2] = m12 * m10 + m13 * m9 + m17 * m16;
            mTurn.m[2][0] = m14 * m + m15 * m3 + m18 * m7;
            mTurn.m[2][1] = m14 * m5 + m15 * m6 + m18 * m8;
            mTurn.m[2][2] = m14 * m10 + m15 * m9 + m18 * m16;
            mTurn.m[0][0] = m2 * m + m4 * m3 + m11 * m7;
            mTurn.m[0][1] = m2 * m5 + m4 * m6 + m11 * m8;
            mTurn.m[0][2] = m2 * m10 + m4 * m9 + m11 * m16;
            mTurn.m[1][0] = m12 * m + m13 * m3 + m17 * m7;
            mTurn.m[1][1] = m12 * m5 + m13 * m6 + m17 * m8;
        }
        mIsDirty = false;
    }
    vector2.setSub(*position, mActor->mPrevPosition);
    transformVector(&vector, &mTurn, &vector2);
    vector5.setSub(vector, vector2);
    vector3 = vector5;
    vector6.setAdd(vector3, mActor->mPosition);
    vector4 = vector6;
    vector7.setSub(vector4, mActor->mPrevPosition);
    *out = vector7;
}

void RotationTracker::savePrevious()
{
    copyMatrix(&mPrevRotation, &mRotation);
    mIsDirty = true;
}
