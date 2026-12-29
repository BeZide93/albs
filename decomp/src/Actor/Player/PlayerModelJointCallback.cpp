#include "Actor/Player/PlayerModelJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

f32 SpringVector3f::update(sead::Vector3f* target, f32 rate, f32 damping)
{
    sead::Vector3f acceleration;
    sead::Vector3f vector2;
    sead::Vector3f value;
    sead::Vector3f vector;
    sead::Vector3f difference;
    f32 x;
    f32 y = mValue.y;
    f32 z = mValue.z;
    value.x = mValue.x;
    value.y = y;
    value.z = z;
    difference.setSub(*target, value);
    vector2 = difference;
    acceleration.setMul(vector2, rate);
    vector = acceleration;
    mVelocity.setAdd(mVelocity, vector);
    f32 x12 = mValue.y + mVelocity.y;
    f32 x13 = mValue.z + mVelocity.z;
    mValue.x += mVelocity.x;
    mValue.y = x12;
    mValue.z = x13;
    mVelocity.setMul(mVelocity, damping);
    return damping;
}

// True once the value moves slower than stopSpeed.
bool SpringVector3f::updateUntilStill(sead::Vector3f* target, f32 rate, f32 damping, f32 stopSpeed)
{
    sead::Vector3f acceleration;
    sead::Vector3f vector2;
    sead::Vector3f value;
    sead::Vector3f vector;
    sead::Vector3f difference;
    f32 x;
    f32 y = mValue.y;
    f32 z = mValue.z;
    value.x = mValue.x;
    value.y = y;
    value.z = z;
    difference.setSub(*target, value);
    vector2 = difference;
    acceleration.setMul(vector2, rate);
    vector = acceleration;
    mVelocity.setAdd(mVelocity, vector);
    f32 x12 = mValue.y + mVelocity.y;
    f32 x13 = mValue.z + mVelocity.z;
    mValue.x += mVelocity.x;
    mValue.y = x12;
    mValue.z = x13;
    mVelocity.setMul(mVelocity, damping);
    f32 x17 = mVelocity.x;
    f32 y2 = mVelocity.y;
    f32 z2 = mVelocity.z;
    return __builtin_sqrtf(x17 * x17 + y2 * y2 + z2 * z2) < stopSpeed ? 1 : 0;
}

// Called after a joint's matrix was calculated, before those of its children.
bool PlayerModelJointCallback::onJoint(H3dSkeletonState* skeletonState, s32 joint)
{
    s32 bd8[38];
    f32 x;
    s32 y;
    s32 z;
    PlayerModel* playerModel = mPlayerModel;
    s32 leftShoulderJoint = playerModel->mLeftShoulderJoint;
    if (leftShoulderJoint == joint) {
        PlayerAnimId anim = playerModel->mUpperAnim.mAnim;
        if ((anim != cPlayerAnim_CutRF && anim != cPlayerAnim_CutRFS && anim != cPlayerAnim_CutTurn && anim != cPlayerAnim_CutTurnL && anim != cPlayerAnim_CutRFtoKeep && anim != cPlayerAnim_CutRFStoKeep && anim != cPlayerAnim_Net) || playerModel->mSlopeAngle >= 0x20000000) {
            nn::math::MTX34Copy((sead::Matrix34f*)bd8, &playerModel->mModel->mSkeletonState->mMatrices[leftShoulderJoint]);
            PlayerModel* playerModel2 = mPlayerModel;
            playerModel2->mLeftShoulderUp.x = field<f32>(bd8, 0x4);
            playerModel2->mLeftShoulderUp.y = field<f32>(bd8, 0x14);
            playerModel2->mLeftShoulderUp.z = field<f32>(bd8, 0x24);
        } else {
            chaseRate(&playerModel->mLeftShoulderUp, playerModel->mGroundNormal, 0.1f, 0.05f, 3.40282347e38f);
            mPlayerModel->mLeftShoulderUp.normalize();
            PlayerModel* playerModel3 = mPlayerModel;
            s32 leftShoulderJoint2 = playerModel3->mLeftShoulderJoint;
            nn::math::MTX34Copy((sead::Matrix34f*)bd8, &playerModel3->mModel->mSkeletonState->mMatrices[leftShoulderJoint2]);
            PlayerModel* playerModel4 = mPlayerModel;
            s32 x17 = bits(playerModel4->mLeftShoulderUp.x);
            field<s32>(bd8, 0x4) = x17;
            y = bits(playerModel4->mLeftShoulderUp.y);
            field<s32>(bd8, 0x14) = y;
            z = bits(playerModel4->mLeftShoulderUp.z);
            field<s32>(bd8, 0x24) = z;
            field<s32>(bd8, 0x3C) = x17;
            field<s32>(bd8, 0x40) = y;
            field<s32>(bd8, 0x44) = z;
            s32 v5 = field<s32>(bd8, 0x10);
            s32 v6 = field<s32>(bd8, 0x20);
            field<s32>(bd8, 0x48) = field<s32>(bd8, 0x0);
            field<s32>(bd8, 0x4C) = v5;
            field<s32>(bd8, 0x50) = v6;
            s32 v7 = field<s32>(bd8, 0x18);
            s32 v8 = field<s32>(bd8, 0x28);
            field<s32>(bd8, 0x30) = field<s32>(bd8, 0x8);
            field<s32>(bd8, 0x34) = v7;
            field<s32>(bd8, 0x38) = v8;
            ((sead::Vector3f*)((s32)bd8 + 0x3C))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x30), (sead::Vector3f*)((s32)bd8 + 0x48), (sead::Vector3f*)((s32)bd8 + 0x3C));
            ((sead::Vector3f*)((s32)bd8 + 0x30))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x48), (sead::Vector3f*)((s32)bd8 + 0x3C), (sead::Vector3f*)((s32)bd8 + 0x30));
            field<s32>(bd8, 0x4) = field<s32>(bd8, 0x3C);
            field<s32>(bd8, 0x14) = field<s32>(bd8, 0x40);
            field<s32>(bd8, 0x24) = field<s32>(bd8, 0x44);
            field<s32>(bd8, 0x0) = field<s32>(bd8, 0x48);
            field<s32>(bd8, 0x10) = field<s32>(bd8, 0x4C);
            field<s32>(bd8, 0x20) = field<s32>(bd8, 0x50);
            field<s32>(bd8, 0x8) = field<s32>(bd8, 0x30);
            field<s32>(bd8, 0x18) = field<s32>(bd8, 0x34);
            field<s32>(bd8, 0x28) = field<s32>(bd8, 0x38);
            PlayerModel* playerModel5 = mPlayerModel;
            s32 leftShoulderJoint3 = playerModel5->mLeftShoulderJoint;
            copyMatrix(&playerModel5->mModel->mSkeletonState->mMatrices[leftShoulderJoint3], (sead::Matrix34f*)bd8);
        }
    }
    PlayerModel* playerModel6 = mPlayerModel;
    s32 leftHandJoint = playerModel6->mLeftHandJoint;
    if (leftHandJoint == joint) {
        PlayerAnimId anim2 = playerModel6->mUpperAnim.mAnim;
        if ((anim2 != cPlayerAnim_Compete && anim2 != cPlayerAnim_CompeteS && anim2 != cPlayerAnim_KeepWait && anim2 != cPlayerAnim_KeepWaitS && anim2 != cPlayerAnim_HookshotWait && anim2 != cPlayerAnim_HookshotAttack) || playerModel6->mSlopeAngle >= 0x20000000) {
            nn::math::MTX34Copy((sead::Matrix34f*)bd8, &playerModel6->mModel->mSkeletonState->mMatrices[leftHandJoint]);
            PlayerModel* playerModel7 = mPlayerModel;
            playerModel7->mLeftHandForward.x = field<f32>(bd8, 0x8);
            playerModel7->mLeftHandForward.y = field<f32>(bd8, 0x18);
            playerModel7->mLeftHandForward.z = field<f32>(bd8, 0x28);
        } else {
            f32 x42 = -playerModel6->mGroundNormal.y;
            f32 x43 = -playerModel6->mGroundNormal.z;
            field<f32>(bd8, 0x54) = -playerModel6->mGroundNormal.x;
            field<f32>(bd8, 0x58) = x42;
            field<f32>(bd8, 0x5C) = x43;
            chaseRate(&mPlayerModel->mLeftHandForward, *(sead::Vector3f*)((s32)bd8 + 0x54), 0.1f, 0.05f, 3.40282347e38f);
            mPlayerModel->mLeftHandForward.normalize();
            PlayerModel* playerModel8 = mPlayerModel;
            s32 leftHandJoint2 = playerModel8->mLeftHandJoint;
            nn::math::MTX34Copy((sead::Matrix34f*)bd8, &playerModel8->mModel->mSkeletonState->mMatrices[leftHandJoint2]);
            PlayerModel* playerModel9 = mPlayerModel;
            s32 x56 = bits(playerModel9->mLeftHandForward.x);
            field<s32>(bd8, 0x8) = x56;
            s32 y2 = bits(playerModel9->mLeftHandForward.y);
            field<s32>(bd8, 0x18) = y2;
            s32 z2 = bits(playerModel9->mLeftHandForward.z);
            field<s32>(bd8, 0x28) = z2;
            field<s32>(bd8, 0x30) = x56;
            field<s32>(bd8, 0x34) = y2;
            field<s32>(bd8, 0x38) = z2;
            s32 v13 = field<s32>(bd8, 0x14);
            s32 v14 = field<s32>(bd8, 0x24);
            field<s32>(bd8, 0x48) = field<s32>(bd8, 0x4);
            field<s32>(bd8, 0x4C) = v13;
            field<s32>(bd8, 0x50) = v14;
            s32 v15 = field<s32>(bd8, 0x10);
            s32 v16 = field<s32>(bd8, 0x20);
            field<s32>(bd8, 0x3C) = field<s32>(bd8, 0x0);
            field<s32>(bd8, 0x40) = v15;
            field<s32>(bd8, 0x44) = v16;
            ((sead::Vector3f*)((s32)bd8 + 0x30))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x3C), (sead::Vector3f*)((s32)bd8 + 0x48), (sead::Vector3f*)((s32)bd8 + 0x30));
            ((sead::Vector3f*)((s32)bd8 + 0x3C))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x48), (sead::Vector3f*)((s32)bd8 + 0x30), (sead::Vector3f*)((s32)bd8 + 0x3C));
            field<s32>(bd8, 0x8) = field<s32>(bd8, 0x30);
            field<s32>(bd8, 0x18) = field<s32>(bd8, 0x34);
            field<s32>(bd8, 0x28) = field<s32>(bd8, 0x38);
            field<s32>(bd8, 0x4) = field<s32>(bd8, 0x48);
            field<s32>(bd8, 0x14) = field<s32>(bd8, 0x4C);
            field<s32>(bd8, 0x24) = field<s32>(bd8, 0x50);
            field<s32>(bd8, 0x0) = field<s32>(bd8, 0x3C);
            field<s32>(bd8, 0x10) = field<s32>(bd8, 0x40);
            field<s32>(bd8, 0x20) = field<s32>(bd8, 0x44);
            PlayerModel* playerModel10 = mPlayerModel;
            s32 leftHandJoint3 = playerModel10->mLeftHandJoint;
            copyMatrix(&playerModel10->mModel->mSkeletonState->mMatrices[leftHandJoint3], (sead::Matrix34f*)bd8);
        }
    }
    PlayerModel* playerModel11 = mPlayerModel;
    s32 headJoint = playerModel11->mHeadJoint;
    if (headJoint == joint) {
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)bd8 + 0x38), &playerModel11->mModel->mSkeletonState->mMatrices[headJoint]);
        f32 x81 = field<f32>(bd8, 0x3C);
        field<f32>(bd8, 0x14) = x81;
        f32 x82 = field<f32>(bd8, 0x4C);
        field<f32>(bd8, 0x18) = x82;
        f32 x83 = field<f32>(bd8, 0x5C);
        field<f32>(bd8, 0x1C) = x83;
        f32 x84 = field<f32>(bd8, 0x38);
        f32 x85 = field<f32>(bd8, 0x48);
        f32 x86 = field<f32>(bd8, 0x58);
        PlayerModel* playerModel12 = mPlayerModel;
        f32 x87 = field<f32>(bd8, 0x60);
        f32 x88 = field<f32>(bd8, 0x40);
        f32 x89 = field<f32>(bd8, 0x50);
        if (!playerModel12->mIsHeadTurned) {
            copy<3>(&playerModel12->mHeadDirection, (void*)((s32)bd8 + 0x14));
            mPlayerModel->mIsLookingAt = false;
        } else {
            field<s32>(bd8, 0x0) = field<s32>(bd8, 0x44);
            field<s32>(bd8, 0x4) = field<s32>(bd8, 0x54);
            field<s32>(bd8, 0x8) = field<s32>(bd8, 0x64);
            ((sead::Vector3f*)((s32)bd8 + 32))->setSub(mPlayerModel->mLookAtPosition, *(sead::Vector3f*)bd8);
            copy<3>(bd8, (void*)((s32)bd8 + 32));
            ((sead::Vector3f*)bd8)->normalize();
            s32 v18 = 0;
            s32 angle = angleOf(*(sead::Vector3f*)bd8);
            f32 x101 = field<f32>(bd8, 0x0) * 0.0f + field<f32>(bd8, 0x4) * 1.0f + field<f32>(bd8, 0x8) * 0.0f;
            if (x101 > 0.8f || x101 < -0.8f) {
                angle = mPlayerModel->mAngle;
                rotateY((sead::Vector3f*)bd8, angle - angleOf(*(sead::Vector3f*)bd8));
                ((sead::Vector3f*)((s32)bd8 + 0x74))->setAdd(*(sead::Vector3f*)bd8, *(sead::Vector3f*)((s32)bd8 + 0x14));
                copy<3>((void*)((s32)bd8 + 0x2C), (void*)((s32)bd8 + 0x74));
                ((sead::Vector3f*)((s32)bd8 + 0x74))->setDiv(*(sead::Vector3f*)((s32)bd8 + 0x2C), 2.0f);
                copy<3>(bd8, (void*)((s32)bd8 + 0x74));
                ((sead::Vector3f*)bd8)->normalize();
            }
            copy<3>((void*)((s32)bd8 + 32), bd8);
            field<f32>(bd8, 0x24) = 0.0f;
            ((sead::Vector3f*)((s32)bd8 + 32))->normalize();
            makeVector((sead::Vector3f*)((s32)bd8 + 0x68), mPlayerModel->mAngle, 1.0f);
            field<f32>(bd8, 0x6C) = 0.0f;
            if (field<f32>(bd8, 0x20) * field<f32>(bd8, 0x68) + field<f32>(bd8, 0x24) * 0.0f + field<f32>(bd8, 0x28) * field<f32>(bd8, 0x70) < -0.5f) {
                angle = mPlayerModel->mAngle;
                rotateY((sead::Vector3f*)bd8, angle - angleOf(*(sead::Vector3f*)bd8));
                v18 = 1;
            }
            s32 v28 = angle;
            field<s32>(bd8, 0x90) = mPlayerModel->mAngle - angle;
            s32 v29 = absAngle((s32*)((s32)bd8 + 0x90));
            if (v18 == 0) {
                s32 sHeadTurnMax2 = sHeadTurnMax;
                if ((u32)sHeadTurnMax2 < (u32)v29) {
                    s32 angle2 = mPlayerModel->mAngle;
                    angle = angle2 - sHeadTurnMax2;
                    field<s32>(bd8, 0x2C) = angle2 + sHeadTurnMax2 - v28;
                    s32 v30 = absAngle((s32*)((s32)bd8 + 0x2C));
                    field<s32>(bd8, 0x30) = angle - v28;
                    if ((u32)v30 < (u32)absAngle((s32*)((s32)bd8 + 0x30))) angle = angle2 + sHeadTurnMax2;
                    rotateY((sead::Vector3f*)bd8, angle - angleOf(*(sead::Vector3f*)bd8));
                }
            }
            f32 x142 = 0.8f;
            field<s32>(bd8, 0x20) = mPlayerModel->mAngle + (s32)(s32)0x80000000;
            s32 v34 = absAngle((s32*)((s32)bd8 + 32));
            f32 x143 = field<f32>(bd8, 0x0);
            f32 x144 = field<f32>(bd8, 0x4);
            f32 x145 = field<f32>(bd8, 0x8);
            if ((f32)(u32)v34 * 4.656613e-10f < 0.5f) x142 = 0.6f;
            f32 x146 = x143 * 0.0f + x144 * 1.0f + x145 * 0.0f;
            if (x146 > x142 || x146 < -0.6f) {
                if (__builtin_sqrtf(x143 * x143 + x145 * x145) < 0.01f) {
                    makeVector((sead::Vector3f*)bd8, angle, 1.0f);
                    field<f32>(bd8, 0x4) = 5.0f;
                }
                f32 x151 = field<f32>(bd8, 0x4) * 0.4f;
                field<f32>(bd8, 0x4) = x151;
                if (x146 < 0.0f) field<f32>(bd8, 0x4) = x151 * 0.4f;
                ((sead::Vector3f*)bd8)->normalize();
            }
            PlayerModel* playerModel13 = mPlayerModel;
            if (!playerModel13->mIsTurning) {
                if (!playerModel13->mIsLookingAt) {
                    f32 x156 = field<f32>(bd8, 0x14);
                    if (-0.01f <= x156 && x156 <= 0.01f) {
                        f32 x157 = field<f32>(bd8, 0x18);
                        if (x157 >= -0.01f && x157 <= 0.01f) {
                            f32 x158 = field<f32>(bd8, 0x1C);
                            if (x158 >= -0.01f && x158 <= 0.01f) {
                                playerModel13->mIsHeadTurned = false;
                                copy<3>(&mPlayerModel->mHeadDirection, (void*)((s32)bd8 + 0x14));
                                goto L21E;
                            }
                        }
                    }
                    if (playerModel13->mHeadDirection.updateUntilStill((sead::Vector3f*)((s32)bd8 + 0x14), playerModel13->mLookAtRate, playerModel13->mLookAtDamping, 0.01f)) mPlayerModel->mIsHeadTurned = false;
                } else {
                    playerModel13->mHeadDirection.update((sead::Vector3f*)bd8, playerModel13->mLookAtRate, playerModel13->mLookAtDamping);
                }
            } else {
                copy<3>(&playerModel13->mHeadDirection, bd8);
                playerModel13->mHeadDirection.mVelocity.x = 0.0f;
                playerModel13->mHeadDirection.mVelocity.y = 0.0f;
                playerModel13->mHeadDirection.mVelocity.z = 0.0f;
            }
        L21E:;
            PlayerModel* playerModel14 = mPlayerModel;
            s32 x167 = bits(playerModel14->mHeadDirection.mValue.x);
            field<s32>(bd8, 0x3C) = x167;
            s32 y3 = bits(playerModel14->mHeadDirection.mValue.y);
            field<s32>(bd8, 0x4C) = y3;
            s32 z3 = bits(playerModel14->mHeadDirection.mValue.z);
            field<s32>(bd8, 0x5C) = z3;
            field<s32>(bd8, 0x20) = x167;
            field<s32>(bd8, 0x24) = y3;
            field<s32>(bd8, 0x28) = z3;
            s32 v40 = field<s32>(bd8, 0x48);
            s32 v41 = field<s32>(bd8, 0x58);
            field<s32>(bd8, 0x2C) = field<s32>(bd8, 0x38);
            field<s32>(bd8, 0x30) = v40;
            field<s32>(bd8, 0x34) = v41;
            s32 v42 = field<s32>(bd8, 0x50);
            s32 v43 = field<s32>(bd8, 0x60);
            field<s32>(bd8, 0x68) = field<s32>(bd8, 0x40);
            field<s32>(bd8, 0x6C) = v42;
            field<s32>(bd8, 0x70) = v43;
            ((sead::Vector3f*)((s32)bd8 + 32))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x68), (sead::Vector3f*)((s32)bd8 + 0x2C), (sead::Vector3f*)((s32)bd8 + 32));
            ((sead::Vector3f*)((s32)bd8 + 0x68))->normalize();
            crossProduct((sead::Vector3f*)((s32)bd8 + 0x2C), (sead::Vector3f*)((s32)bd8 + 32), (sead::Vector3f*)((s32)bd8 + 0x68));
            field<s32>(bd8, 0x3C) = field<s32>(bd8, 0x20);
            field<s32>(bd8, 0x4C) = field<s32>(bd8, 0x24);
            field<s32>(bd8, 0x5C) = field<s32>(bd8, 0x28);
            field<s32>(bd8, 0x38) = field<s32>(bd8, 0x2C);
            field<s32>(bd8, 0x48) = field<s32>(bd8, 0x30);
            field<s32>(bd8, 0x58) = field<s32>(bd8, 0x34);
            field<s32>(bd8, 0x40) = field<s32>(bd8, 0x68);
            field<s32>(bd8, 0x50) = field<s32>(bd8, 0x6C);
            field<s32>(bd8, 0x60) = field<s32>(bd8, 0x70);
            scaleMatrix((sead::Matrix34f*)((s32)bd8 + 0x38), __builtin_sqrtf(x84 * x84 + x85 * x85 + x86 * x86), __builtin_sqrtf(x81 * x81 + x82 * x82 + x83 * x83), __builtin_sqrtf(x88 * x88 + x89 * x89 + x87 * x87));
            PlayerModel* playerModel15 = mPlayerModel;
            s32 headJoint2 = playerModel15->mHeadJoint;
            copyMatrix(&playerModel15->mModel->mSkeletonState->mMatrices[headJoint2], (sead::Matrix34f*)((s32)bd8 + 0x38));
        }
    }
    PlayerModel* playerModel16 = mPlayerModel;
    s32 chestJoint = playerModel16->mChestJoint;
    if (chestJoint == joint) {
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)bd8 + 8), &playerModel16->mModel->mSkeletonState->mMatrices[chestJoint]);
        PlayerModel* playerModel17 = mPlayerModel;
        makeRotation((sead::Matrix34f*)((s32)bd8 + 0x38), playerModel17->mChestAngleX, playerModel17->mChestAngleY, 0);
        multiplyMatrix((sead::Matrix34f*)((s32)bd8 + 8), (sead::Matrix34f*)((s32)bd8 + 8), (sead::Matrix34f*)((s32)bd8 + 0x38));
        PlayerModel* playerModel18 = mPlayerModel;
        s32 chestJoint2 = playerModel18->mChestJoint;
        copyMatrix(&playerModel18->mModel->mSkeletonState->mMatrices[chestJoint2], (sead::Matrix34f*)((s32)bd8 + 8));
    }
    return false;
}
