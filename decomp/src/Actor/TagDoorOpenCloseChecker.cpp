#include "Actor/TagDoorOpenCloseChecker.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/DoorCheck.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void TagDoorOpenCloseChecker::checkOpened()
{
    s32 openedNum = 0;
    s32 check = (s32)((u8*)mDoors.mStartEnd.mNext + -0x8);
    while (check != (s32)((u8*)this + 0x318)) {
        if (field<u8>(check, 0x4) == 0) {
            Actor* actor = sActorMgr->mTable.findById(field<s32>(check, 0x0));
            if (actor) {
                actor = sead::DynamicCast<DoorBase>(actor);
                if (actor && field<u8>(actor, 0x496) != 0) {
                    openedNum++;
                    field<u8>(check, 0x4) = 1;
                }
            }
        }
        check = field<s32>(check, 0xC) - 8;
    }
    if (mDoorNum <= openedNum) mIsDone = true;
}

void TagDoorOpenCloseChecker::checkClosed()
{
    s32 closedNum = 0;
    s32 check = (s32)((u8*)mDoors.mStartEnd.mNext + -0x8);
    while (check != (s32)((u8*)this + 0x318)) {
        if (field<u8>(check, 0x4) == 0) {
            Actor* actor = sActorMgr->mTable.findById(field<s32>(check, 0x0));
            if (actor) {
                actor = sead::DynamicCast<DoorBase>(actor);
                if (actor && field<u8>(actor, 0x495) != 0) {
                    closedNum++;
                    field<u8>(check, 0x4) = 1;
                }
            }
        }
        check = field<s32>(check, 0xC) - 8;
    }
    if (mDoorNum <= closedNum) mIsDone = true;
}

void TagDoorOpenCloseChecker::findDoors()
{
    S_004FC5F8 newCheck;
    DoorCheck* doorCheck;
    if (!mHasDoors) {
        s32 doorNum = 0;
        s32 link = doorNum;
        do {
            s32 linkIndex = link * 3;
            if (mLinks[linkIndex] <= 0) break;
            ActorBase* door = sActorMgr->mTable.findByPlacementId(mLinks[linkIndex], 0);
            if (door) {
                s32 actorId = ((Actor*)door)->getActorId();
                if (actorId == cActorId_MojDoorHolocaust || actorId == cActorId_MojDoorSwitch || actorId == cActorId_MojDoorSwitchGanon) {
                    if (mDoors.mCount >= mDoorMax) {
                        doorCheck = NULL;
                    } else {
                        DoorCheck* freeDoor = mFreeDoor;
                        if (freeDoor) {
                            mFreeDoor = (DoorCheck*)freeDoor->mActorId;
                            freeDoor->mActorId = 0;
                            freeDoor->mIsCounted = false;
                            freeDoor->mListNode.mPrev = NULL;
                            freeDoor->mListNode.mNext = NULL;
                        }
                        mDoors.mStartEnd.insertFront(&freeDoor->mListNode);
                        doorCheck = freeDoor;
                        mDoors.mCount++;
                    }
                    newCheck.unk0 = door->mId;
                    newCheck.unk4 = 0;
                    ((FlowFileEntry*)doorCheck)->copyFrom(&newCheck);
                    doorNum = (u8)(doorNum + 1);
                }
            }
            link++;
        } while (link < 0x60);
        if (mDoors.mCount == 0) {
            mIsDead = true;
        } else {
            mDoorNum = doorNum;
            mHasDoors = true;
        }
    }
}

void TagDoorOpenCloseChecker::calc()
{
    findDoors();
    if (mIsDone) {
        setFlag(0, true);
        mIsDead = true;
    }
    u16 waitsForOpening = mWaitsForOpening;
    if (waitsForOpening == 0) {
        checkClosed();
        return;
    }
    if (waitsForOpening != 1) return;
    checkOpened();
}

TagDoorOpenCloseChecker::~TagDoorOpenCloseChecker()
{

}
