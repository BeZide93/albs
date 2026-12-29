#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Event/CatchInsectEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startSwimFlowing(sead::Vector3f* velocity)
{
    if (!mPlayer->isDead()) {
        s16 state = mState;
        PlayerStateGroup group = sPlayerStateInfos[state].mGroup;
        if (group != cPlayerStateGroup_Die) {
            if (group == cPlayerStateGroup_HookShot) {
                if (state != 0x4C) return false;
            } else if (state == 0x42 || state == 0xA6 || group == cPlayerStateGroup_PreWall || group == cPlayerStateGroup_Item) {
                return false;
            }
            CatchInsectEvent* catchInsectEvent = mCatchInsectEvent;
            Event* current = sEventMgr->mCurrent;
            if ((!current || current != catchInsectEvent) && group != cPlayerStateGroup_GetDemo) {
                if (state == 0x43) {
                    PlayerMover* mover = mMover;
                    mover->mIsFlowing = true;
                    mover->mPushVelocity.x = velocity->x;
                    mover->mPushVelocity.y = velocity->y;
                    mover->mPushVelocity.z = velocity->z;
                    return true;
                }
                mCurrentState->changeState(cPlayerState_SwimFlowing);
                PlayerMover* mover2 = mMover;
                mover2->mSafePoint.mPosition = mover2->mSafePoint.mPrevPosition;
                PlayerMover* mover3 = mMover;
                if (mover3->mIsCorrected) mover3->restoreOldSafePoint();
                return true;
            }
        }
    }
    return false;
}
