#include "Cutscene/DemoModel.hpp"
#include "Types.hpp"

DemoModel::DemoModel()
{
    mResource = NULL;
    mModel = NULL;
    mBaseAnimator = NULL;
    mVisibilityAnimator = NULL;
    mMaterialAnimator = NULL;
    mNextBaseAnim = -1;
    mNextBaseAnimBlend = 0;
    mNextMaterialAnim = -1;
    mFrontTilt = 0;
    mCenterNode = -1;
    mBackTilt = 0;
    mIsBasePlaying = false;
    mIsVisibilityPlaying = false;
    mIsMaterialPlaying = false;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mActorIndex = -1;
    mActorNode = -1;
    mIsAttached = true;
    mIsMoved = false;
}
