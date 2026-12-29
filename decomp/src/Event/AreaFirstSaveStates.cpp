#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/AreaFirstSave.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void AreaFirstSave::executeEvent()
{
    Event* current = sEventMgr->mCurrent;
    if (current && current == &mAreaTalkEvent) return;
    mStateMachine.change(cState_Enable);
}

// Event 0 of the flowchart walks the player to the target and is over when it is reached.
bool AreaFirstSave::handleEvent(s32 event)
{
    s32 isDone;
    if (event != 0) {
        isDone = 1;
    } else {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (mIsPlayerWalking) return sPlayerMgr2->hasReachedTarget();
        mIsPlayerWalking = sPlayerMgr2->startWalkToTarget(&mWalkTarget, mWalkAngle);
        isDone = 0;
    }
    return isDone;
}

void AreaFirstSave::executeEnable()
{
    if (sSaveMgr->mLastSaveFrame != 0) {
        sMapMgr->setFlag(mFlagNums[0], mFlagKinds[0], false);
        mStateMachine.change(cState_Idle);
    }
    if (!mIsTalkWanted) {
        if (!sPlayerMgr->isOnGroundCode4() && checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) return;
        mIsTalkWanted = true;
    }
}
