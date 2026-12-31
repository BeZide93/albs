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
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// For the wind of the fans. With isFallKept the player loses the speed along the ground, but keeps falling.
bool PlayerStateMgr::startWinded(sead::Vector3f* velocity, bool isFallKept)
{
    PlayerMover* correctedMover;
    if (!mPlayer->isDead()) {
        s16 state = mState;
        PlayerStateGroup group = sPlayerStateInfos[state].mGroup;
        if (group != cPlayerStateGroup_Die) {
            if (group == cPlayerStateGroup_HookShot) {
                if (state != 0x4C) return false;
            } else if (state == 0x46 || state == 0xA6 || group == cPlayerStateGroup_PreWall || group == cPlayerStateGroup_Item) {
                return false;
            }
            CatchInsectEvent* eventOfState = mCatchInsectEvent;
            Event* current = sEventMgr->mCurrent;
            if ((!current || current != eventOfState) && group != cPlayerStateGroup_GetDemo) {
                PlayerMover* mover = mMover;
                mover->mSafePoint.mPosition = mover->mSafePoint.mPrevPosition;
                s16 currentState = mState;
                if (currentState == 0x3C || currentState == 0x3B) {
                    s32* nextStateInAir = mCurrentState->changeState(cPlayerState_TornadeWinded);
                    if (nextStateInAir) field<u8>(nextStateInAir, 0x0) = isFallKept;
                    correctedMover = mMover;
                    if (!correctedMover->mIsCorrected) return true;
                } else {
                    if (currentState == 0x3D || currentState == 0x5E) {
                        if (mMover->isOnGround()) mPlayer->mVelocity.y = 0.2f;
                        PlayerMover* pushedMover = mMover;
                        pushedMover->mIsPushed = true;
                        pushedMover->mAddedVelocity.x = velocity->x;
                        pushedMover->mAddedVelocity.y = velocity->y;
                        pushedMover->mAddedVelocity.z = velocity->z;
                        return true;
                    }
                    if (isFallKept) {
                        mPlayer->mVelocity.x = 0.0f;
                        mPlayer->mVelocity.z = 0.0f;
                    }
                    if (mMover->isOnGround()) mPlayer->mVelocity.y = 0.2f;
                    s32* nextState = mCurrentState->changeState(cPlayerState_TornadeWinded);
                    if (nextState) field<u8>(nextState, 0x0) = isFallKept;
                    correctedMover = mMover;
                    if (!correctedMover->mIsCorrected) return true;
                }
                correctedMover->restoreOldSafePoint();
                return true;
            }
        }
    }
    return false;
}
