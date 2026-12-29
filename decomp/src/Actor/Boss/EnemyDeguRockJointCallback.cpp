#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyDeguRockJointCallback.hpp"
#include "Actor/Boss/EnemyJewelRockJointCallback.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

extern s32 data_0069625C;
extern s32 data_00696260;
extern s32 data_00696264;
extern s32 data_00696268;
extern s32 data_0069626C;
extern s32 data_00696270;

bool EnemyDeguRockJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    s32 work[58];
    nn::math::MTX34Copy((sead::Matrix34f*)work, &sZeroMatrix34);
    s32 rootJoint = mRootJoint;
    if (rootJoint == joint) {
        s32 tilt = mTilt;
        if (tilt != 0) {
            nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0x98), &mModel->mSkeletonState->mMatrices[rootJoint]);
            s32 tiltDirection = mTiltDirection;
            f32* sinEntry = &sSinCosTable[((u32)tiltDirection >> 0x18) * 4];
            f32 sinSlope = sinEntry[1];
            f32 sinBase = *sinEntry;
            field<f32>(work, 0xC8) = sinEntry[2] + sinEntry[3] * ((f32)(u32)(tiltDirection & 0xFFFFFF) * 5.9604645e-8f);
            field<f32>(work, 0xCC) = 0.0f;
            field<f32>(work, 0xD0) = -(sinBase + sinSlope * ((f32)(u32)(tiltDirection & 0xFFFFFF) * 5.9604645e-8f));
            makeQuat((sead::Quatf*)((s32)work + 0xD8), (sead::Vector3f*)((s32)work + 0xC8), mTilt);
            makeRotation((sead::Matrix34f*)((s32)work + 0x68), (sead::Quatf*)((s32)work + 0xD8));
            multiplyMatrix((sead::Matrix34f*)((s32)work + 0x98), (sead::Matrix34f*)((s32)work + 0x98), (sead::Matrix34f*)((s32)work + 0x68));
            s32 rootJoint2 = mRootJoint;
            copyMatrix(&mModel->mSkeletonState->mMatrices[rootJoint2], (sead::Matrix34f*)((s32)work + 0x98));
            tilt = 1;
        }
        return tilt;
    }
    if (mHeadJoint != joint) {
        if (mFaceJoint != joint) {
            s32 v2 = data_0069625C;
            s32 v3 = data_00696260;
            s32 v5 = data_00696264;
            s32 v6 = data_00696268;
            s32 v4 = data_0069626C;
            field<s32>(work, 0x7C) = data_00696270;
            field<s32>(work, 0x68) = v2;
            field<s32>(work, 0x6C) = v3;
            field<s32>(work, 0x70) = v5;
            field<s32>(work, 0x74) = v6;
            field<s32>(work, 0x78) = v4;
            s32 i = 0;
            while (mNeckJoints[i] != joint) {
                i++;
                if ((u32)i >= 6) goto LFD;
            }
            f32 neckStretch = mNeckStretch;
            f32 stretchRate = field<f32>(work, i * 4 + 0x68);
            field<f32>(work, 0x0) = 1.0f;
            field<f32>(work, 0x4) = 0.0f;
            field<f32>(work, 0x8) = 0.0f;
            field<f32>(work, 0x10) = 0.0f;
            field<f32>(work, 0x14) = 1.0f;
            field<f32>(work, 0x18) = 0.0f;
            field<f32>(work, 0x20) = 0.0f;
            field<f32>(work, 0x24) = 0.0f;
            field<f32>(work, 0x28) = 1.0f;
            field<f32>(work, 0xC) = 0.0f;
            field<f32>(work, 0x1C) = 0.0f;
            field<f32>(work, 0x2C) = stretchRate * neckStretch;
        } else {
            if (!mIsIceKnockBack) {
                if (!mLooksAtPlayer) {
                    approach(&mFaceYaw, 0, 0.03f);
                } else {
                    field<s32>(work, 0x30) = 0;
                    s32 foreheadJoint = mForeheadJoint;
                    nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0x78), &mModel->mSkeletonState->mMatrices[foreheadJoint]);
                    field<s32>(work, 0x68) = field<s32>(work, 0x84);
                    field<s32>(work, 0x6C) = field<s32>(work, 0x94);
                    field<s32>(work, 0x70) = field<s32>(work, 0xA4);
                    copy<3>((void*)((s32)work + 0xC0), &mFacePosition);
                    ((sead::Vector3f*)((s32)work + 0xCC))->setSub(*(sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0xC0));
                    copy<3>((void*)((s32)work + 0xB4), (void*)((s32)work + 0xCC));
                    s32 faceAngle = angleOf(*(sead::Vector3f*)((s32)work + 0xB4));
                    ((sead::Vector3f*)((s32)work + 0xCC))->setSub(*sPlayerMgr->mPlayerPosition, *(sead::Vector3f*)((s32)work + 0x68));
                    copy<3>((void*)((s32)work + 0xA8), (void*)((s32)work + 0xCC));
                    field<s32>(work, 0x30) = angleOf(*(sead::Vector3f*)((s32)work + 0xA8)) - faceAngle;
                    if ((u32)absAngle((s32*)((s32)work + 0x30)) > 0x15555540) {
                        if (field<s32>(work, 0x30) <= 0) {
                            field<s32>(work, 0x30) = -0x15555540;
                        } else {
                            field<s32>(work, 0x30) = 0x15555540;
                        }
                    }
                    s32 targetYaw = toInt((f32)field<s32>(work, 0x30) * 1.2f);
                    field<s32>(work, 0x30) = targetYaw;
                    approach(&mFaceYaw, targetYaw, 0.05f);
                }
            }
            if (mIsSwinging && !mIsIceKnockBack) {
                s32 swingAngle = mSwingAngle;
                makeRotation((sead::Matrix34f*)work, toUInt((f32)swingAngle * 1.5f), mFaceYaw + swingAngle, 0);
            } else {
                sinCos((f32*)((s32)work + 0x30), (f32*)((s32)work + 0x34), mFaceYaw);
                f32 faceSin = field<f32>(work, 0x30);
                s32 faceCos = field<s32>(work, 0x34);
                field<f32>(work, 0x24) = 0.0f;
                field<f32>(work, 0x10) = 0.0f;
                field<f32>(work, 0x14) = 1.0f;
                field<f32>(work, 0x18) = 0.0f;
                field<f32>(work, 0x4) = 0.0f;
                field<s32>(work, 0x0) = faceCos;
                field<f32>(work, 0x8) = faceSin;
                field<f32>(work, 0x20) = -faceSin;
                field<s32>(work, 0x28) = faceCos;
            }
        }
    } else {
        sinCos((f32*)((s32)work + 0x34), (f32*)((s32)work + 0x30), mHeadYaw);
        f32 headSin = field<f32>(work, 0x34);
        s32 headCos = field<s32>(work, 0x30);
        field<f32>(work, 0x24) = 0.0f;
        field<f32>(work, 0x10) = 0.0f;
        field<f32>(work, 0x14) = 1.0f;
        field<f32>(work, 0x18) = 0.0f;
        field<f32>(work, 0x4) = 0.0f;
        field<s32>(work, 0x0) = headCos;
        field<f32>(work, 0x8) = headSin;
        field<f32>(work, 0x20) = -headSin;
        field<s32>(work, 0x28) = headCos;
    }
LFD:;
    s32 row = joint * 3;
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0x38), (sead::Matrix34f*)mModel->mSkeletonState->mMatrices->m[row]);
    multiplyMatrix((sead::Matrix34f*)((s32)work + 0x38), (sead::Matrix34f*)((s32)work + 0x38), (sead::Matrix34f*)work);
    copyMatrix((sead::Matrix34f*)mModel->mSkeletonState->mMatrices->m[row], (sead::Matrix34f*)((s32)work + 0x38));
    return true;
}
