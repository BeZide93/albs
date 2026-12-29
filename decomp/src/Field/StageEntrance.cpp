#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Field/MapEntrance.hpp"
#include "Types.hpp"

StageEntrance::StageEntrance()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mStartPosition.x = 0.0f;
    mStartPosition.y = 0.0f;
    mStartPosition.z = 0.0f;
    mAngle = 0;
    mIsRestart = 0;
    mRoom = -1;
    mPlacementId = -1;
    mLinkId = -1;
    mName = NULL;
}

void MapSagesPlace::executeAppear()
{
    Animator* changeAnimator = mChangeAnimator;
    if (changeAnimator) {
        changeAnimator->update();
        mChangeAnimator->apply(mModel, 0);
        AnimTrack* tracks = mChangeAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            mModel->setMeshVisible(false, mAuroraMesh);
            mStateMachine.change(cState_Hold);
        }
    }
}

void MapSagesPlace::enterHold()
{

}
