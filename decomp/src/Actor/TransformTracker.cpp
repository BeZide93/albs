#include "Actor/TransformTracker.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Types.hpp"

void TransformTracker::getMove(sead::Vector3f* out, sead::Vector3f* position)
{
    sead::Vector3f move;
    sead::Vector3f newPosition;
    sead::Vector3f turnMove;
    sead::Matrix33f inverse;
    sead::Vector3f sum;
    sead::Vector3f offsetMove;
    sead::Vector3f offset;
    sead::Vector3f turned;
    if (mIsDirty) {
        if (!mIsOrthonormal) {
            invertMatrix(&inverse, &mPrevRotation);
            multiplyMatrix(&mTurn, &mRotation, &inverse);
        } else {
            f32 prev00 = mPrevRotation.m[0][0];
            f32 cur00 = mRotation.m[0][0];
            f32 prev01 = mPrevRotation.m[0][1];
            f32 cur01 = mRotation.m[0][1];
            f32 prev10 = mPrevRotation.m[1][0];
            f32 prev11 = mPrevRotation.m[1][1];
            f32 prev02 = mPrevRotation.m[0][2];
            f32 prev12 = mPrevRotation.m[1][2];
            f32 prev20 = mPrevRotation.m[2][0];
            f32 prev21 = mPrevRotation.m[2][1];
            f32 cur02 = mRotation.m[0][2];
            f32 cur10 = mRotation.m[1][0];
            f32 cur11 = mRotation.m[1][1];
            f32 cur20 = mRotation.m[2][0];
            f32 cur21 = mRotation.m[2][1];
            f32 prev22 = mPrevRotation.m[2][2];
            f32 cur22 = mRotation.m[2][2];
            f32 cur12 = mRotation.m[1][2];
            mTurn.m[1][2] = cur10 * prev20 + cur11 * prev21 + cur12 * prev22;
            mTurn.m[2][0] = cur20 * prev00 + cur21 * prev01 + cur22 * prev02;
            mTurn.m[2][1] = cur20 * prev10 + cur21 * prev11 + cur22 * prev12;
            mTurn.m[2][2] = cur20 * prev20 + cur21 * prev21 + cur22 * prev22;
            mTurn.m[0][0] = cur00 * prev00 + cur01 * prev01 + cur02 * prev02;
            mTurn.m[0][1] = cur00 * prev10 + cur01 * prev11 + cur02 * prev12;
            mTurn.m[0][2] = cur00 * prev20 + cur01 * prev21 + cur02 * prev22;
            mTurn.m[1][0] = cur10 * prev00 + cur11 * prev01 + cur12 * prev02;
            mTurn.m[1][1] = cur10 * prev10 + cur11 * prev11 + cur12 * prev12;
        }
        mIsDirty = false;
    }
    offset.setSub(*position, mPrevPosition);
    transformVector(&turned, &mTurn, &offset);
    turnMove.setSub(turned, offset);
    offsetMove = turnMove;
    newPosition.setAdd(offsetMove, mPosition);
    sum = newPosition;
    move.setSub(sum, mPrevPosition);
    *out = move;
}

void TransformTracker::savePrevious()
{
    copyMatrix(&mPrevRotation, &mRotation);
    mIsDirty = true;
    mPrevPosition = mPosition;
}
