#include "Actor/Boss/EnemyDeguRockStates6.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F6548[];
extern CollisionShape* data_0072716C;
extern s32 data_00727170;

void EnemyDeguRock::exitJumpToUpperEndWait(s32 next)
{
    mEvent.clearActorsActive(cActorId_584);
    for (s32 i = 0; mLinkCount > i; i++) {
        s16 placementId = mLinks[i * 3];
        if (placementId > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
            if (actorBase) actorBase->mFlags &= ~2;
        }
    }
}

void EnemyDeguRock::exitOpeningEruptFinish(s32 next)
{

}

void EnemyDeguRock::enterJumpToUpperEndWait()
{
    mEvent.end();
    changeAnim(0xA, 6, 0);
}

void EnemyDeguRock::enterOpeningEruptFinish()
{
    playAnim(6, 6, 0);
    mEruptAnimFrames = toUInt(getAnimFrameMax());
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
}

// The capsules of the second body and the second attack: around the head on the upper floor, nearly nothing in the lava.
void EnemyDeguRock::updateBody2Shape()
{
    s32 ba8[32];
    f32 x;
    f32 y;
    CollisionShape* body2Shape = mBody2Shape;
    s32 v = (s32)data_0072716C & 1;
    if (!mIsOnUpperFloor) {
        if (v == 0) {
            v = __cxa_guard_acquire((s32*)&data_0072716C);
            if (v != 0) {
                data_00727170 = (s32)data_006F6548;
                v = (s32)&data_0072716C;
            }
        }
        v = 1;
        body2Shape = sead::DynamicCast<CollisionShapeCapsule>(body2Shape);
        if (body2Shape) {
            f32 bossX = mPosition.x;
            y = mPosition.y;
            f32 bossZ = mPosition.z;
            body2Shape->mLastPosition = body2Shape->mPosition;
            f32 bottomY = y - 1.0f;
            body2Shape->mPrevPosition = body2Shape->mPosition;
            body2Shape->mPosition = mPosition;
            copy<3>((u8*)body2Shape + 0x58, &mPosition);
            field<f32>(body2Shape, 0x64) = bossX;
            field<f32>(body2Shape, 0x68) = bottomY;
            field<f32>(body2Shape, 0x6C) = bossZ;
            field<f32>(body2Shape, 0x70) = 0.1f;
            body2Shape->update();
            v = (s32)data_0072716C;
            CollisionShape* attack2Shape = mAttack2Shape;
            if ((v & 1) == 0) {
                v = __cxa_guard_acquire((s32*)&data_0072716C);
                if (v != 0) {
                    data_00727170 = (s32)data_006F6548;
                    v = (s32)&data_0072716C;
                }
            }
            CollisionShapeCapsule* collisionShapeCapsule = sead::DynamicCast<CollisionShapeCapsule>(attack2Shape);
            v = 1;
            if (collisionShapeCapsule) {
                collisionShapeCapsule->mLastPosition = collisionShapeCapsule->mPosition;
                collisionShapeCapsule->mPrevPosition = collisionShapeCapsule->mPosition;
                collisionShapeCapsule->mPosition = mPosition;
                collisionShapeCapsule->mStart = mPosition;
                collisionShapeCapsule->mEnd.x = bossX;
                collisionShapeCapsule->mEnd.y = bottomY;
                collisionShapeCapsule->mEnd.z = bossZ;
                collisionShapeCapsule->mRadius = 0.1f;
                collisionShapeCapsule->update();
            }
        }
    } else {
        if (v == 0) {
            v = __cxa_guard_acquire((s32*)&data_0072716C);
            if (v != 0) {
                data_00727170 = (s32)data_006F6548;
                v = (s32)&data_0072716C;
            }
        }
        v = 1;
        body2Shape = sead::DynamicCast<CollisionShapeCapsule>(body2Shape);
        if (body2Shape) {
            s32 y2 = bits(mJointCallback.mHeadPosition.y);
            s32 z2 = bits(mJointCallback.mHeadPosition.z);
            field<s32>(ba8, 0x1C) = bits(mJointCallback.mHeadPosition.x);
            field<s32>(ba8, 0x20) = y2;
            field<s32>(ba8, 0x24) = z2;
            field<f32>(ba8, 0x20) = flt(y2) + -1.2f;
            s32 faceJoint = mJointCallback.mFaceJoint;
            nn::math::MTX34Copy((sead::Matrix34f*)((s32)ba8 + 64), &mModel->mSkeletonState->mMatrices[faceJoint]);
            field<s32>(ba8, 0x10) = field<s32>(ba8, 0x4C);
            field<s32>(ba8, 0x18) = field<s32>(ba8, 0x6C);
            field<s32>(ba8, 0x14) = field<s32>(ba8, 0x20);
            ((sead::Vector3f*)((s32)ba8 + 0x70))->setSub(*(sead::Vector3f*)((s32)ba8 + 16), *(sead::Vector3f*)((s32)ba8 + 0x1C));
            copy<3>(ba8, (void*)((s32)ba8 + 0x70));
            s8 state = mStateMachine.mState;
            if (state != 0x28 && state != 0x29 && state != 0x2A && mNeckStretch == 0.0f) {
                makeVector((sead::Vector3f*)ba8, mAngle, 1.0f);
                field<f32>(ba8, 0x4) = 0.0f;
                ((sead::Vector3f*)ba8)->normalize();
                ((sead::Vector3f*)ba8)->setMul(*(sead::Vector3f*)ba8, 1.0f);
                ((sead::Vector3f*)((s32)ba8 + 16))->setAdd(*(sead::Vector3f*)((s32)ba8 + 16), *(sead::Vector3f*)ba8);
                field<s32>(ba8, 0x1C) = field<s32>(ba8, 0x10);
                f32 x46 = field<f32>(ba8, 0x14) + 3.5f;
                field<s32>(ba8, 0x24) = field<s32>(ba8, 0x18);
                field<f32>(ba8, 0x20) = x46;
            } else {
                field<f32>(ba8, 0x4) = 0.0f;
                ((sead::Vector3f*)ba8)->normalize();
                ((sead::Vector3f*)ba8)->setMul(*(sead::Vector3f*)ba8, 1.0f);
                ((sead::Vector3f*)((s32)ba8 + 16))->setAdd(*(sead::Vector3f*)((s32)ba8 + 16), *(sead::Vector3f*)ba8);
            }
            ((sead::Vector3f*)((s32)ba8 + 0x70))->setAdd(*(sead::Vector3f*)((s32)ba8 + 16), *(sead::Vector3f*)((s32)ba8 + 0x1C));
            copy<3>((void*)((s32)ba8 + 0x2C), (void*)((s32)ba8 + 0x70));
            ((sead::Vector3f*)((s32)ba8 + 0x2C))->setMul(*(sead::Vector3f*)((s32)ba8 + 0x2C), 0.5f);
            body2Shape->mLastPosition = body2Shape->mPosition;
            body2Shape->mPrevPosition = body2Shape->mPosition;
            copy<3>(&body2Shape->mPosition, (void*)((s32)ba8 + 0x2C));
            s32 v12 = field<s32>(ba8, 0x18);
            s32 v13 = field<s32>(ba8, 0x1C);
            s32 v14 = field<s32>(ba8, 0x14);
            s32 v15 = field<s32>(ba8, 0x20);
            s32 v16 = field<s32>(ba8, 0x24);
            field<f32>(body2Shape, 0x58) = field<f32>(ba8, 0x10);
            field<s32>(body2Shape, 0x60) = v12;
            field<s32>(body2Shape, 0x64) = v13;
            field<s32>(body2Shape, 0x68) = v15;
            field<s32>(body2Shape, 0x6C) = v16;
            field<s32>(body2Shape, 0x5C) = v14;
            field<f32>(body2Shape, 0x70) = 0.8f;
            body2Shape->update();
            CollisionShape* attack2Shape2 = mAttack2Shape;
            CollisionShapeCapsule* collisionShapeCapsule2 = sead::DynamicCast<CollisionShapeCapsule>(attack2Shape2);
            v = (s32)collisionShapeCapsule2;
            if (v != 0) {
                copy<3>((void*)(v + 0x1C), (void*)(v + 4));
                copy<3>((void*)(v + 16), (void*)(v + 4));
                copy<3>((void*)(v + 4), (void*)((s32)ba8 + 0x2C));
                f32 x69 = field<f32>(ba8, 0x14);
                f32 x70 = field<f32>(ba8, 0x18);
                f32 x71 = field<f32>(ba8, 0x1C);
                f32 x72 = field<f32>(ba8, 0x20);
                f32 x73 = field<f32>(ba8, 0x24);
                field<f32>(v, 0x58) = field<f32>(ba8, 0x10);
                field<f32>(v, 0x5C) = x69;
                field<f32>(v, 0x60) = x70;
                field<f32>(v, 0x64) = x71;
                field<f32>(v, 0x68) = x72;
                field<f32>(v, 0x6C) = x73;
                field<f32>(v, 0x70) = 0.8f;
                ((CollisionShape*)v)->update();
            }
        }
    }
}

void EnemyDeguRock::exitCarapaceAttackAfter(s32 next)
{

}

void EnemyDeguRock::exitHotBlastAttackAfter(s32 next)
{

}

void EnemyDeguRock::exitPrepareStraightStep(s32 next)
{

}

void EnemyDeguRock::enterCarapaceAttackAfter()
{
    unkBF4 = mAngle;
    playAnim(0x12, 6, 0);
}

void EnemyDeguRock::enterHotBlastAttackAfter()
{
    mHeadHitNum = 0;
    playAnim(0x19, 1, 0);
}

void EnemyDeguRock::enterPrepareStraightStep()
{
    playAnim(0xD, 6, 0);
}
