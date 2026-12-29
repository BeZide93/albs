#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcLookCallbackTypes.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool NpcLookCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f jointMatrix;
    sead::Matrix34f rotation;
    sead::Vector3f translation;
    f32 x;
    s32 headJoint = mHeadJoint;
    s32 currentJoint = joint;
    if (headJoint != currentJoint) {
        skeleton = (H3dSkeletonState*)mSpineJoint;
        if ((u32)(s32)skeleton != (u32)currentJoint) return false;
        joint = (s32)((u8*)skeleton + -0xFFFF);
        if (joint == 0) return false;
    }
    NpcBase* owner = mOwner;
    if (headJoint == currentJoint) {
        skeleton = (H3dSkeletonState*)mHeadPitch;
        joint = mHeadYaw;
    }
    s32 npcFlags = owner->mNpcFlags;
    if (headJoint != currentJoint) {
        joint = mSpineYaw;
        skeleton = NULL;
    }
    if ((npcFlags & 128) == 0) {
        translation.x = 0.0f;
        translation.y = 0.0f;
        translation.z = 0.0f;
        makeMatrix(&rotation, (s32)skeleton, joint, &translation);
    } else {
        makeRotationZXY(&rotation, joint, 0, (s32)skeleton);
    }
    s32 v6 = currentJoint * 3;
    ActorModel* model = mOwner->mModel;
    nn::math::MTX34Copy(&jointMatrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v6]);
    multiplyMatrix(&jointMatrix, &jointMatrix, &rotation);
    copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v6], &jointMatrix);
    return false;
}
