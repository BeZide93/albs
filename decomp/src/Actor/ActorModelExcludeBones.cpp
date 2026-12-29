#include "Actor/ActorModelExcludeBones.hpp"

#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/ThreadStart.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 ActorModel::getTiltBackRate()
{
    return mTiltBackRate;
}

// The animator leaves alone this joint and all that hang on it.
void ActorModel::excludeBones(Animator* animator, const sead::SafeString& jointName)
{
    s32 excludedBoneNum;
    H3dModel* model = mModelData->mModel;
    const char* nameText = jointName.cstr();
    s32 joint = model->mBoneNames.find(nameText, getStringLength(nameText));
    H3dSkeletonState* skeletonState = mSkeletonState;
    if (skeletonState) skeletonState = (H3dSkeletonState*)skeletonState->mParentNum;
    if ((s32)skeletonState >= joint) {
        s32 bone = 0;
        for (;;) {
            H3dSkeletonState* skeletonState2 = mSkeletonState;
            s32 parentNum = skeletonState2->mParentNum;
            if ((u32)parentNum <= (u32)bone) break;
            if (bone != joint) {
                s32 parents = (u16)skeletonState2->mParents[bone];
                if ((u32)parentNum <= (u32)parents || !((JointParents*)skeletonState2)->isBelow(parents, joint)) goto L30;
            }
            excludedBoneNum = animator->mExcludedBoneNum;
            if (animator->mExcludedBoneNumMax > excludedBoneNum) {
                u16* excludedBones = animator->mExcludedBones;
                animator->mExcludedBoneNum = excludedBoneNum + 1;
                excludedBones[excludedBoneNum] = bone;
            }
        L30:;
            bone = (u16)(bone + 1);
        }
    }
}
