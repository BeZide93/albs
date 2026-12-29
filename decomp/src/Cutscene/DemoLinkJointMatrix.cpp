#include "Actor/ActorModel.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Matrix34f* DemoActor::getJointMatrix(const char* name)
{
    sead::Matrix34f* matrix34f;
    ActorModel* model = mEventPlayer.mModel;
    if (model) {
        if (!model->mUsesBoneMatrix) {
            matrix34f = &model->mViewMatrix;
        } else {
            s32 v = mEventPlayer.mModel->findJoint(name);
            if (v - 0xFF00 == 0xFF) return NULL;
            matrix34f = &mEventPlayer.mModel->mSkeletonState->mMatrices[v];
        }
        return matrix34f;
    }
    return NULL;
}
