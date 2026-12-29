#include "Actor/Boss/BlackShueyesTriangleJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool BlackShueyesTriangleJointCallback::onJoint(H3dSkeletonState* skeletonState, s32 joint)
{
    sead::Vector3f ballPosition;
    s32 group;
    EnemyBlackShueyes* owner = mOwner;
    bool isMain = mIsMain;
    ActorModel* triangleModel = isMain ? owner->mMainBalls.mTriangleModel : owner->mSubBalls.mTriangleModel;
    if (triangleModel->mIsVisible) {
        if (mTopJoint == joint) {
            group = 1;
        } else if (mLeftJoint == joint) {
            group = 2;
        } else {
            if (mRightJoint != joint) return false;
            group = 0;
        }
        s32 ball = (isMain ? 0 : 3) + group;
        s32 ballIndex = ball;
        if ((u32)ballIndex < 3) group = (s32)&owner->mMainBalls;
        if ((u32)ballIndex >= 3) {
            ball -= 3;
            group = (s32)&owner->mSubBalls;
        }
        ((BlackShueyesBallGroup*)group)->getBallPosition(&ballPosition, ball);
        f32 cornerY = ballPosition.y + 1.0f;
        sead::Matrix34f* jointMatrix = &triangleModel->mSkeletonState->mMatrices[joint];
        jointMatrix->m[0][3] = ballPosition.x;
        jointMatrix->m[1][3] = cornerY;
        jointMatrix->m[2][3] = ballPosition.z;
        return true;
    }
    return false;
}
