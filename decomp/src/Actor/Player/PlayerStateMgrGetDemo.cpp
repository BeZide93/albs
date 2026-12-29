#include "Actor/Item/GetItem.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startGetDemo(GetItem item, s32 giverId, bool isRental, ObjPendantDelegate* onEnd)
{
    GetItem shownItem = item;
    Event* current = sEventMgr->mCurrent;
    FlowEvent* flowEvent = sead::DynamicCast<FlowEvent>(current);
    if (!mPlayer->isDead() || flowEvent) {
        PlayerObject* player = mPlayer;
        if (bits(player->mWallInfo.mScale) == 0x3F800000) {
            EventMgr* eventMgr = sEventMgr;
            RoomChangeEvent* roomChangeEvent = mRoomChangeEvent;
            Event* runningEvent = eventMgr->mCurrent;
            if (!runningEvent || runningEvent != roomChangeEvent) {
                s16 nextState = mCurrentState->mNextState;
                if (nextState < 0 || sPlayerStateInfos[nextState].mGroup != cPlayerStateGroup_StageChange) {
                    s16 state = mState;
                    PlayerStateInfo* group = &sPlayerStateInfos[state];
                    if (group->mGroup != cPlayerStateGroup_StageChange && (state != 0 || (u32)mStateTimer > 2)) {
                        if (shownItem == cGetItem_ClothesBlue || shownItem == cGetItem_ClothesRed) {
                            s32 clothesLevel = player->mItems.mLevels[31];
                            if ((u32)clothesLevel <= 2) {
                                shownItem = cGetItem_ClothesBlue;
                            } else if (clothesLevel == 3) {
                                shownItem = cGetItem_ClothesRed;
                            }
                        }
                        if ((group->mFlags & 0x2000) != 0 && eventMgr->isUnused(mGetDemoEvent)) {
                            GetDemoEvent* getDemoEvent = mGetDemoEvent;
                            if (getDemoEvent->requestWithoutCamera(false)) {
                                mGetDemoEvent->mStartCallback = (EventCallback*)onEnd;
                                s32* demoState = mCurrentState->changeState(cPlayerState_GetDemoBefore);
                                if (demoState) {
                                    demoState[2] = 0;
                                    *demoState = shownItem;
                                    demoState[1] = giverId;
                                    field<u8>(demoState, 0xC) = isRental;
                                    if ((u16)mState == 0x91) {
                                        PlayerState* currentState = mCurrentState;
                                        if (currentState) demoState[2] = field<s32>(currentState, 0x74);
                                    }
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Back to standing still after the item was held up.
void PlayerMgr::startWaitAnim()
{
    mStateMgr->startWaitAnim();
}

bool PlayerStateMgr::startWaitAnim()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Wait;
        arg->mHoldsSword = false;
    }
    return true;
}
