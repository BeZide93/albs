#include "Actor/Object/ObjSquirrelJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool ObjSquirrelJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    s32 work[36];
    f32 x;
    s32 headJoint = mHeadJoint;
    if (headJoint == joint && mAngle != 0) {
        ActorModel* headModel = mModel;
        nn::math::MTX34Copy((sead::Matrix34f*)work, &headModel->mSkeletonState->mMatrices[headJoint]);
        mHeadPosition.x = field<f32>(work, 0xC);
        mHeadPosition.y = field<f32>(work, 0x1C);
        mHeadPosition.z = field<f32>(work, 0x2C);
        sinCos((f32*)((s32)work + 0x48), (f32*)((s32)work + 0x4C), mAngle);
        f32 x9 = field<f32>(work, 0x4C);
        f32 x10 = field<f32>(work, 0x48);
        f32 x11 = field<f32>(work, 0x0);
        f32 x12 = field<f32>(work, 0x10);
        f32 x13 = field<f32>(work, 0x20);
        f32 x14 = field<f32>(work, 0x24);
        f32 x15 = field<f32>(work, 0x4);
        f32 x16 = field<f32>(work, 0x14);
        f32 x17 = field<f32>(work, 0x28);
        f32 x18 = field<f32>(work, 0x8);
        f32 x19 = field<f32>(work, 0x18);
        field<f32>(work, 0x28) = x13 * x10 + x14 * 0.0f + x17 * x9;
        field<f32>(work, 0x0) = x11 * x9 + x15 * 0.0f + x18 * -x10;
        field<f32>(work, 0x4) = x11 * 0.0f + x15 * 1.0f + x18 * 0.0f;
        field<f32>(work, 0x8) = x11 * x10 + x15 * 0.0f + x18 * x9;
        field<f32>(work, 0x10) = x12 * x9 + x16 * 0.0f + x19 * -x10;
        field<f32>(work, 0x14) = x12 * 0.0f + x16 * 1.0f + x19 * 0.0f;
        field<f32>(work, 0x18) = x12 * x10 + x16 * 0.0f + x19 * x9;
        field<f32>(work, 0x20) = x13 * x9 + x14 * 0.0f + x17 * -x10;
        field<f32>(work, 0x24) = x13 * 0.0f + x14 * 1.0f + x17 * 0.0f;
        s32 headJoint2 = mHeadJoint;
        copyMatrix(&headModel->mSkeletonState->mMatrices[headJoint2], (sead::Matrix34f*)work);
    }
    s32 bodyJoint = mBodyJoint;
    if (bodyJoint == joint && mAngle != 0) {
        ActorModel* bodyModel = mModel;
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 64), &bodyModel->mSkeletonState->mMatrices[bodyJoint]);
        sinCos((f32*)((s32)work + 0xC), (f32*)((s32)work + 0x1C), mAngle);
        f32 x32 = field<f32>(work, 0x1C);
        f32 x33 = field<f32>(work, 0xC);
        f32 x34 = field<f32>(work, 0x40);
        f32 x35 = field<f32>(work, 0x50);
        f32 x36 = field<f32>(work, 0x60);
        f32 x37 = field<f32>(work, 0x64);
        f32 x38 = field<f32>(work, 0x44);
        f32 x39 = field<f32>(work, 0x54);
        f32 x40 = field<f32>(work, 0x68);
        f32 x41 = field<f32>(work, 0x48);
        f32 x42 = field<f32>(work, 0x58);
        field<f32>(work, 0x68) = x36 * x33 + x37 * 0.0f + x40 * x32;
        field<f32>(work, 0x40) = x34 * x32 + x38 * 0.0f + x41 * -x33;
        field<f32>(work, 0x44) = x34 * 0.0f + x38 * 1.0f + x41 * 0.0f;
        field<f32>(work, 0x48) = x34 * x33 + x38 * 0.0f + x41 * x32;
        field<f32>(work, 0x50) = x35 * x32 + x39 * 0.0f + x42 * -x33;
        field<f32>(work, 0x54) = x35 * 0.0f + x39 * 1.0f + x42 * 0.0f;
        field<f32>(work, 0x58) = x35 * x33 + x39 * 0.0f + x42 * x32;
        field<f32>(work, 0x60) = x36 * x32 + x37 * 0.0f + x40 * -x33;
        field<f32>(work, 0x64) = x36 * 0.0f + x37 * 1.0f + x40 * 0.0f;
        s32 bodyJoint2 = mBodyJoint;
        copyMatrix(&bodyModel->mSkeletonState->mMatrices[bodyJoint2], (sead::Matrix34f*)((s32)work + 64));
    }
    s32 followJoint = mFollowJoint;
    if (followJoint == joint) {
        ActorModel* followModel = mModel;
        nn::math::MTX34Copy((sead::Matrix34f*)work, &followModel->mSkeletonState->mMatrices[followJoint]);
        mFollowPosition.x = field<f32>(work, 0xC);
        mFollowPosition.y = field<f32>(work, 0x1C);
        mFollowPosition.z = field<f32>(work, 0x2C);
        ((sead::Vector3f*)((s32)work + 0x30))->setSub(mHeadPosition, mFollowPosition);
        copy<3>((void*)((s32)work + 0x6C), (void*)((s32)work + 0x30));
        sinCos((f32*)((s32)work + 0x44), (f32*)((s32)work + 0x48), angleOf(*(sead::Vector3f*)((s32)work + 0x6C)));
        f32 x62 = field<f32>(work, 0x0);
        f32 x63 = field<f32>(work, 0x10);
        f32 x64 = field<f32>(work, 0x20);
        f32 x65 = x62 * 0.0f;
        f32 x66 = x63 * 0.0f;
        f32 x67 = x64 * 0.0f;
        f32 x68 = field<f32>(work, 0x4);
        f32 x69 = -field<f32>(work, 0x44);
        f32 x70 = field<f32>(work, 0x48);
        f32 x71 = field<f32>(work, 0x14);
        f32 x72 = field<f32>(work, 0x18);
        f32 x73 = field<f32>(work, 0x24);
        f32 x74 = field<f32>(work, 0x28);
        f32 x75 = field<f32>(work, 0x8);
        field<f32>(work, 0x0) = x62 * 1.0f + x68 * 0.0f + x75 * 0.0f;
        field<f32>(work, 0x4) = x65 + x68 * x70 + x75 * -x69;
        field<f32>(work, 0x8) = x65 + x68 * x69 + x75 * x70;
        field<f32>(work, 0x10) = x63 * 1.0f + x71 * 0.0f + x72 * 0.0f;
        field<f32>(work, 0x14) = x66 + x71 * x70 + x72 * -x69;
        field<f32>(work, 0x18) = x66 + x71 * x69 + x72 * x70;
        field<f32>(work, 0x20) = x64 * 1.0f + x73 * 0.0f + x74 * 0.0f;
        field<f32>(work, 0x24) = x67 + x73 * x70 + x74 * -x69;
        field<f32>(work, 0x28) = x67 + x73 * x69 + x74 * x70;
        s32 followJoint2 = mFollowJoint;
        copyMatrix(&followModel->mSkeletonState->mMatrices[followJoint2], (sead::Matrix34f*)work);
    }
    s32 followJoint22 = mFollowJoint2;
    if (followJoint22 == joint) {
        ActorModel* followModel2 = mModel;
        nn::math::MTX34Copy((sead::Matrix34f*)work, &followModel2->mSkeletonState->mMatrices[followJoint22]);
        field<s32>(work, 0x6C) = field<s32>(work, 0xC);
        field<s32>(work, 0x70) = field<s32>(work, 0x1C);
        field<s32>(work, 0x74) = field<s32>(work, 0x2C);
        ((sead::Vector3f*)((s32)work + 0x30))->setSub(mFollowPosition, *(sead::Vector3f*)((s32)work + 0x6C));
        copy<3>((void*)((s32)work + 0x78), (void*)((s32)work + 0x30));
        sinCos((f32*)((s32)work + 0x44), (f32*)((s32)work + 0x48), angleOf(*(sead::Vector3f*)((s32)work + 0x78)));
        f32 x95 = field<f32>(work, 0x10);
        f32 x96 = field<f32>(work, 0x20);
        f32 x97 = field<f32>(work, 0x0);
        f32 x98 = x95 * 0.0f;
        f32 x99 = x96 * 0.0f;
        f32 x100 = x97 * 0.0f;
        f32 x101 = field<f32>(work, 0x4);
        f32 x102 = field<f32>(work, 0x14);
        f32 x103 = -field<f32>(work, 0x44);
        f32 x104 = field<f32>(work, 0x48);
        f32 x105 = field<f32>(work, 0x24);
        f32 x106 = field<f32>(work, 0x8);
        f32 x107 = field<f32>(work, 0x18);
        f32 x108 = field<f32>(work, 0x28);
        field<f32>(work, 0x0) = x97 * 1.0f + x101 * 0.0f + x106 * 0.0f;
        field<f32>(work, 0x10) = x95 * 1.0f + x102 * 0.0f + x107 * 0.0f;
        field<f32>(work, 0x14) = x98 + x102 * x104 + x107 * -x103;
        field<f32>(work, 0x18) = x98 + x102 * x103 + x107 * x104;
        field<f32>(work, 0x20) = x96 * 1.0f + x105 * 0.0f + x108 * 0.0f;
        field<f32>(work, 0x24) = x99 + x105 * x104 + x108 * -x103;
        field<f32>(work, 0x28) = x99 + x105 * x103 + x108 * x104;
        field<f32>(work, 0x4) = x100 + x101 * x104 + x106 * -x103;
        field<f32>(work, 0x8) = x100 + x101 * x103 + x106 * x104;
        s32 followJoint23 = mFollowJoint2;
        copyMatrix(&followModel2->mSkeletonState->mMatrices[followJoint23], (sead::Matrix34f*)work);
    }
    return false;
}
