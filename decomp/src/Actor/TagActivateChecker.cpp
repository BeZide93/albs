#include "Actor/TagActivateChecker.hpp"

#include "Actor/ActivateCondition.hpp"
#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Library/ListSort.hpp"
#include "Math/CurveFunctions.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void TagActivateChecker::calc()
{
    update();
}

void TagActivateChecker::update()
{
    findTargets();
    if (mIsFulfilled) {
        s16 delay = mDelay;
        if (delay > 0) {
            mDelay = delay - 1;
        } else {
            ActivateCondition condition = mCondition;
            if (condition == cActivateCondition_All || condition == cActivateCondition_InOrder || condition == cActivateCondition_Number) {
                setFlag(0, true);
            } else if (condition == cActivateCondition_NumberClears) {
                setFlag(0, false);
            }
            if ((u16)mArgs[1] == 0) {
                ((ActorParam*)&mParamProfile)->markRemoved();
                mIsDead = true;
                mIsDone = true;
            }
        }
    }
    if (!mIsDone) {
        ActivateCondition condition2 = mCondition;
        if (condition2 == cActivateCondition_All) {
            checkAll();
            return;
        }
        if (condition2 == cActivateCondition_InOrder) {
            checkInOrder();
            return;
        }
        if (condition2 == cActivateCondition_Number) {
            s32 onNum = 0;
            s32 target = (s32)((u8*)mTargets.mStartEnd.mNext + -0x8);
            while (target != (s32)((u8*)this + 0x318)) {
                Actor* actor = sActorMgr->mTable.findById(field<s32>(target, 0x0));
                if (actor && ((ActorParam*)&actor->mParamProfile)->isFlagOn(0)) onNum++;
                target = field<s32>(target, 0xC) - 8;
            }
            bool isOn = isFlagOn(0);
            u8 neededNum = mNeededNum;
            if (!isOn) {
                if (neededNum > onNum) return;
                goto L7E;
            }
            if (neededNum <= onNum) return;
            if ((u16)mArgs[1] == 1) setFlag(0, false);
        } else {
            if (condition2 != cActivateCondition_NumberClears) return;
            s32 onNum2 = 0;
            s32 target2 = (s32)((u8*)mTargets.mStartEnd.mNext + -0x8);
            while (target2 != (s32)((u8*)this + 0x318)) {
                Actor* actor2 = sActorMgr->mTable.findById(field<s32>(target2, 0x0));
                if (actor2 && ((ActorParam*)&actor2->mParamProfile)->isFlagOn(0)) onNum2++;
                target2 = field<s32>(target2, 0xC) - 8;
            }
            bool isOn2 = isFlagOn(0);
            u8 neededNum2 = mNeededNum;
            if (isOn2) {
                if (neededNum2 <= onNum2) goto L7E;
                return;
            }
            if (neededNum2 <= onNum2) return;
            if ((u16)mArgs[1] == 1) setFlag(0, true);
        }
        mIsFulfilled = false;
        return;
    L7E:;
        mIsFulfilled = true;
        mDelay = (u16)mArgs[3];
    }
}

void TagActivateChecker::checkInOrder()
{
    s32 target = (s32)((u8*)mTargets.mStartEnd.mNext + -0x8);
    while (target != (s32)((u8*)this + 0x318)) {
        if (field<u8>(target, 0x6) == 0) {
            Actor* actor = sActorMgr->mTable.findById(field<s32>(target, 0x0));
            if (actor) {
                if (!((ActorParam*)&actor->mParamProfile)->isFlagOn(0)) break;
                field<u8>(target, 0x6) = 1;
            }
        }
        target = field<s32>(target, 0xC) - 8;
    }
    s32 lastTarget = (s32)((u8*)mTargets.mStartEnd.mPrev + -0x8);
    while (lastTarget != (s32)((u8*)this + 0x318)) {
        if (field<u8>(lastTarget, 0x6) == 0) return;
        lastTarget = field<s32>(lastTarget, 0x8) - 8;
    }
    mIsFulfilled = true;
    mDelay = (u16)mArgs[3];
}

void TagActivateChecker::checkAll()
{
    bool isOn = isFlagOn(0);
    s32 target = (s32)((u8*)mTargets.mStartEnd.mNext + -0x8);
    if (!isOn) {
        while (target != (s32)((u8*)this + 0x318)) {
            Actor* actor = sActorMgr->mTable.findById(field<s32>(target, 0x0));
            if (actor && !((ActorParam*)&actor->mParamProfile)->isFlagOn(0)) return;
            target = field<s32>(target, 0xC) - 8;
        }
        mIsFulfilled = true;
        return;
    }
    while (target != (s32)((u8*)this + 0x318)) {
        Actor* actor2 = sActorMgr->mTable.findById(field<s32>(target, 0x0));
        if (actor2 && !((ActorParam*)&actor2->mParamProfile)->isFlagOn(0)) {
            setFlag(0, false);
            mIsFulfilled = false;
        }
        target = field<s32>(target, 0xC) - 8;
    }
}

void TagActivateChecker::findTargets()
{
    if (!mHasTargets) {
        s32 i = 0;
        s32 v = i;
        do {
            s32 linkIndex = i * 3;
            s16* link = &mLinks[linkIndex];
            if (*link <= 0) break;
            s16 placementId = mLinks[linkIndex];
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
            if (actorBase) {
                f32 id = flt(actorBase->mId);
                s32 orderBits = ((u32)placementId >> 16 << 16 | (u16)link[1]) & ~0xFF0000 | v << 16 & 0xFF0000;
                if (mTargetMax > mTargets.mCount) {
                    ActivateTarget* target = mFreeTarget;
                    if (target) {
                        mFreeTarget = (ActivateTarget*)target->mActorId;
                        target->mActorId = v;
                        target->mOrder = v;
                        target->mIsOn = v;
                        target->mListNode.mPrev = (sead::ListNode*)v;
                        target->mListNode.mNext = (sead::ListNode*)v;
                    }
                    mTargets.mStartEnd.insertFront(&target->mListNode);
                    mTargets.mCount++;
                    (f32&)target->mActorId = id;
                    field<s32>(target, 0x4) = orderBits;
                }
            }
            i++;
        } while (i < 0x60);
        if (mTargets.mCount == 0) {
            mIsDead = true;
        } else {
            func_0049F434(&mTargets, 8, (s32)&compareTargetOrder);
            mNeededNum = (u16)mArgs[2];
            mHasTargets = true;
        }
    }
}

// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

TagActivateChecker::TagActivateChecker(ActorParam* param)
    : ActorBase(param),
      mFreeTarget((ActivateTarget*)linkBlocks(mTargetBuffer, sizeof(ActivateTarget), 96)),
      mTargetMemory((ActivateTarget*)mTargetBuffer),
      mTargetMax(96),
      mCondition((ActivateCondition)param->mArgs[0]),
      mDelay(param->mArgs[3]),
      mHasTargets(false),
      mIsFulfilled(false),
      mIsDone(false),
      mNeededNum(1)
{
}
