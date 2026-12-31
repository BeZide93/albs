#include "Gfx/H3dPose.hpp"

#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Billboard.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/H3dMaterialStateInit.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Math/SinCosSample.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_003E6760();

void resetPose(H3dModel* model, H3dSkeletonState* skeleton)
{
    sead::Matrix34f translation;
    s32 index = 0;
    if (skeleton->mTransformNum != 0) {
        do {
            H3dBoneTransform* transform = &skeleton->mTransforms[index];
            H3dBone* bone = &model->mBones[index];
            transform->mScale = bone->mScale;
            f32 angleX = bone->mRotation.x * 40.743664f;
            f32 angleY = bone->mRotation.y * 40.743664f;
            f32 angleZ = bone->mRotation.z * 40.743664f;
            f32 absX = __builtin_fabsf(angleX);
            s32 isNegativeX = angleX < 0.0f ? 1 : 0;
            f32 absY = __builtin_fabsf(angleY);
            s32 isNegativeY = angleY < 0.0f ? 1 : 0;
            f32 absZ = __builtin_fabsf(angleZ);
            s32 isNegativeZ = angleZ < 0.0f ? 1 : 0;
            while (absX >= 65536.0f) {
                absX -= 65536.0f;
            }
            while (absY >= 65536.0f) {
                absY -= 65536.0f;
            }
            while (absZ >= 65536.0f) {
                absZ -= 65536.0f;
            }
            nn::math::SinCosSample* sampleX = &sMathSinCosTable[(u8)(u16)toUInt(absX)];
            nn::math::SinCosSample* sampleZ = &sMathSinCosTable[(u8)(u16)toUInt(absZ)];
            f32 fractionX = absX - (f32)(u32)(u16)toUInt(absX);
            nn::math::SinCosSample* sampleY = &sMathSinCosTable[(u8)(u16)toUInt(absY)];
            f32 fractionY = absY - (f32)(u32)(u16)toUInt(absY);
            f32 fractionZ = absZ - (f32)(u32)(u16)toUInt(absZ);
            f32 sinX = sampleX->mSin + fractionX * sampleX->mSinStep;
            f32 sinY = sampleY->mSin + fractionY * sampleY->mSinStep;
            f32 sinZ = sampleZ->mSin + fractionZ * sampleZ->mSinStep;
            f32 cosX = sampleX->mCos + fractionX * sampleX->mCosStep;
            f32 cosY = sampleY->mCos + fractionY * sampleY->mCosStep;
            f32 cosZ = sampleZ->mCos + fractionZ * sampleZ->mCosStep;
            if (isNegativeX != 0) sinX = -sinX;
            if (isNegativeY != 0) sinY = -sinY;
            if (isNegativeZ != 0) sinZ = -sinZ;
            transform->mMatrix.m[0][0] = cosZ * cosY;
            transform->mMatrix.m[1][0] = sinZ * cosY;
            transform->mMatrix.m[2][1] = sinX * cosY;
            transform->mMatrix.m[2][2] = cosX * cosY;
            transform->mMatrix.m[1][2] = cosX * sinZ * sinY - sinX * cosZ;
            transform->mMatrix.m[1][1] = cosX * cosZ + sinX * sinZ * sinY;
            transform->mMatrix.m[2][0] = -sinY;
            transform->mMatrix.m[0][1] = sinX * cosZ * sinY - cosX * sinZ;
            transform->mMatrix.m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
            transform->mMatrix.m[0][3] = 0.0f;
            transform->mMatrix.m[1][3] = 0.0f;
            transform->mMatrix.m[2][3] = 0.0f;
            translation.m[0][1] = 0.0f;
            translation.m[0][0] = 1.0f;
            translation.m[0][2] = 0.0f;
            translation.m[0][3] = bone->mTranslation.x;
            translation.m[1][0] = 0.0f;
            translation.m[1][1] = 1.0f;
            translation.m[1][2] = 0.0f;
            translation.m[1][3] = bone->mTranslation.y;
            translation.m[2][0] = 0.0f;
            translation.m[2][1] = 0.0f;
            translation.m[2][2] = 1.0f;
            translation.m[2][3] = bone->mTranslation.z;
            nn::math::MTX34Mult(&transform->mMatrix, &translation, &transform->mMatrix);
            transform->mFlags = bone->mFlags;
            H3dBoneTransform* transforms = skeleton->mTransforms;
            u32 flags = transforms[index].mFlags;
            H3dBoneTransform* transform2 = &transforms[index];
            index++;
            transform2->mFlags = flags | 2;
        } while ((u32)skeleton->mTransformNum > (u32)index);
    }
}

void initMaterialStates(H3dBuildResult* out, H3dModel* model, H3dMaterialStates* materials, s32 buffer, s32 commandBuffer, H3dModelBufferSizes* sizes)
{
    WorkBuffer work;
    WorkBlock block;
    s32 commands;
    s32 commandPosition = commandBuffer;
    s32 materialBufferSize = sizes->mMaterialBufferSize;
    work.mPosition = buffer;
    work.mEnd = materialBufferSize + buffer;
    takeWork(&block, &work, sizes->mMaterialStateSize, 4);
    s32 size = block.mSize;
    materials->mStates = (H3dMaterialState*)block.mAddress;
    s32 num = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xC0C0C0C1 * (u32)size)) >> 32) >> 8;
    materials->mNum = num;
    for (s32 i = 0; (u32)num > (u32)i; i++) {
        s32 v2 = i * 0x11;
        H3dMaterialState* states = materials->mStates;
        s32 v3 = v2 * 5;
        s32 state = (s32)((u8*)states + v3 * 4);
        if ((s32)((u8*)states + v3 * 4) != 0) {
            field<u16>(state, 0x0) = 0x100;
            field<u8>(state, 0x2) = 0;
            field<u8>(state, 0x3) = 0;
            field<s32>(state, 0x4) = 0;
            field<s32>(state, 0xC) = 0;
            field<s32>(state, 0x10) = 0;
            field<s32>(state, 0x1C) = 0;
            field<u16>(state, 0x20) = 0;
            field<u16>(state, 0x22) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((void*)(state + 0x24), (void*)&func_003E6760, 4, 0xB);
            new ((void*)(state + 0x50)) sead::Color4u8();
            field<u8>(state, 0xE4) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((void*)(state + 0xE8), (void*)&func_003FB53C, 0x18, 3);
            __aeabi_vec_ctor_nocookie_nodtor((void*)(state + 0x130), (void*)&func_003E6760, 4, 3);
            field<s32>(state, 0x13C) = 0;
            field<s32>(state, 0x140) = 0;
            field<s32>(state, 0x144) = 0;
            field<s32>(state, 0x148) = 0;
            field<s32>(state, 0x14C) = 0;
            field<s32>(state, 0x150) = 0;
            field<s32>(state, 0x14) = 0;
            field<s32>(state, 0x18) = 0;
        }
        num = materials->mNum;
    }
    s32 v9 = num * 0x11;
    H3dMaterialState* states2 = materials->mStates;
    s32 material = 0;
    s32 end = (s32)((u8*)states2 + v9 * 20);
    while ((u32)(s32)states2 != (u32)end) {
        s32 commandBlock = (u32)sizes->mCommandSize / (u32)sizes->mCommandNum;
        s32 commandSize = commandBlock;
        if (commandSize != 0) {
            commandBlock = commandPosition + 0xF & ~0xF;
            commandPosition = commandBlock + commandSize;
        }
        H3dMaterialState* currentState = states2;
        s32 k = 0;
        states2->mCommandNumMax = (u32)commandSize >> 3;
        do {
            s32 commandNumMax = currentState->mCommandNumMax;
            if (commandNumMax << 2 == 0) {
                commands = 0;
            } else {
                commands = commandBlock + 0xF & ~0xF;
                commandBlock = commands + (commandNumMax << 2);
            }
            s32 side = k;
            k++;
            currentState->mCommands[side] = (u32*)commands;
        } while (k < 2);
        initMaterialState(model, (u16)material, currentState);
        states2 = (H3dMaterialState*)((u8*)states2 + 0x154);
        material++;
    }
    out->mPosition = work.mPosition;
    out->mResult = 0;
}
