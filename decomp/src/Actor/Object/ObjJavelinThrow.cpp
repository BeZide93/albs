#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Aims at the target: the gravity follows from the distance and the height.
void ObjJavelin::throwAt(sead::Vector3f* target, sead::Matrix34f* matrix)
{
    sead::Matrix33f rotation2;
    sead::Vector3f toTarget;
    sead::Vector3f direction;
    sead::Matrix33f rotation;
    sead::Vector3f side;
    sead::Vector3f forward;
    f32 x;
    makeVector(&direction, mAngle, 1.0f);
    toTarget.setSub(*target, mPosition);
    f32 distance = toTarget.x * direction.x + toTarget.z * direction.z;
    if (distance >= 10.0f) {
        distance = 10.0f;
    } else if (distance < 2.5f) {
        distance = 2.5f;
    }
    direction.setMul(direction, distance);
    setVelocity(mAngle, 0.1f);
    f32 x17 = distance * 10.0f;
    f32 y = toTarget.y;
    s32 v5 = bits(y);
    if (x17 < 1.0f) x17 = 1.0f;
    if ((u32)v5 <= (u32)(s32)(s32)0xC0800000) {
        if (distance >= 3.0f || !(y <= 0.0f)) {
            f32 extraHeight = (distance - 3.0f) * 0.14285715f;
            if (y < 1.5f) {
                f32 x19 = x17 * x17;
                f32 x20 = x17 * 0.5f;
                if (y < 0.0f) y = 0.0f;
                f32 x21 = (y + extraHeight * 4.0f) * 10.0f / x19;
                mGravity = x21;
                mVelocity.y = toTarget.y / x17 + x21 * x20;
            } else {
                f32 x22 = (1.5f + extraHeight * 4.0f) * 10.0f / (x17 * x17);
                mGravity = x22;
                mVelocity.y = 1.5f / x17 + x22 * (x17 * 0.5f);
            }
        } else {
            mGravity = y * -2.0f / (x17 * x17);
            mVelocity.y = 0.0f;
        }
    } else {
        mGravity = y * -1.4f / (x17 * x17);
        mVelocity.y = 0.0f;
    }
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    mPitch = getAngle(mVelocity.y, __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ));
    copyMatrix(&mThrowMatrix, matrix);
    updateModel(false);
    mCollider.mAttr.mAttackDirection = mVelocity;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    rotateVector(&forward, matrix, &forward);
    rotateVector(&side, matrix, &side);
    s32 yaw = getAngle(forward.x, forward.z);
    f32 x40 = forward.x;
    f32 z2 = forward.z;
    s32 v8 = -yaw;
    s32 pitch = getAngle(forward.y, __builtin_sqrtf(x40 * x40 + z2 * z2));
    makeRotationXYZ(&rotation, 0, v8, 0);
    transformVector(&side, &rotation, &side);
    makeRotationXYZ(&rotation2, pitch, 0, 0);
    transformVector(&side, &rotation2, &side);
    mRoll = getAngle(side.y, side.x);
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        s32 parentAngle = actor->mAngle;
        if (x17 > 2.0f) x17 -= 1.0f;
        mThrowGuide.start(&actor->mPosition, parentAngle, toInt(x17), 1.0f, 1.0f);
    }
    move();
}
