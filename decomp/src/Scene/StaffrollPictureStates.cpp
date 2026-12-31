#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Scene/StaffrollPicture.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void StaffrollPicture::executeSleep()
{
    if ((s32)mStateMachine.mTimer != 2) return;
    mChangeAnimator->apply(mPictureModel, 0);
}

void StaffrollPicture::executeBackRoll()
{
    if (!mIsLast) {
        mHasTurnedToBack = false;
        AnimTrack* tracks = mRollAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            u8* p = &sWorldRenderer->mListSkipFlags;
            *p |= 1;
            u8* p2 = &sWorldRenderer->mFlags;
            *p2 |= 2;
            sWorldRenderer->mIsWorldHidden = true;
            sEventMgr->setFlag(0x37E, false);
            mHasTurnedToBack = true;
            mStateMachine.change(cState_FrontWait);
        }
    }
}

void StaffrollPicture::executeBackWait()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_BackRoll);
}
