#include "Actor/TagHolocaustChecker.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void BgmMgr::endBattleRoom()
{
    if (isPlayingAnyOf(4)) mBattleRoomEndTimer = 0x1E;
}

void TagHolocaustChecker::calc()
{
    checkEnemies();
}

void TagHolocaustChecker::checkEnemies()
{
    listEnemies();
    if (mEnemies.mCount > mAllowedEnemyNum) {
        sead::ListNode* next = mEnemies.mStartEnd.mNext;
        s32 node = (s32)((u8*)next + -0x4);
        sead::ListNode* nextNode = next->mNext;
        while ((u32)node != (u32)(s32)&mEventReceiver.mIsRegistered) {
            if (!sActorMgr->mTable.findById(field<s32>(node, 0x0))) {
                ((sead::ListNode*)(node + 4))->erase();
                mEnemies.mCount--;
                field<s32>(node, 0x0) = (s32)mFreeNode;
                mFreeNode = (ActiveActorNode*)node;
            }
            node = (s32)((u8*)nextNode + -0x4);
            nextNode = nextNode->mNext;
        }
    } else {
        sPlayerMgr->setEscapeDisabled(true);
        s16 waitFrames = mWaitFrames;
        if (waitFrames > 0) {
            mWaitFrames = waitFrames - 1;
        } else {
            if (!mSkipsBgmEnd) {
                if (!mHasEndedBgm) {
                    sSoundMgr->endBattleRoom();
                    mHasEndedBgm = true;
                }
                if (!sSoundMgr->isBattleRoomEnded()) return;
            }
            sMapMgr->setFlag(mFlagNums[0], mFlagKinds[0], true);
            s32 endFrames = mEndFrames;
            if (endFrames > 0) {
                mEndFrames = endFrames - 1;
            } else {
                if ((u16)mArgs[2] == 0) sPlayerMgr->setEscapeDisabled(false);
                mIsDead = true;
            }
        }
    }
}

void TagHolocaustChecker::listEnemies()
{
    if (!mHasListedEnemies) {
        for (s32 i = 0; mLinkCount > i; i++) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[i * 3], 0);
            if (actorBase) {
                f32 id = flt(actorBase->mId);
                if (mEnemies.mCount < mNodeNum) {
                    ActiveActorNode* freeNode = mFreeNode;
                    if (freeNode) {
                        mFreeNode = (ActiveActorNode*)freeNode->mActorId;
                        freeNode->mActorId = 0;
                        freeNode->unk4.mPrev = NULL;
                        freeNode->unk4.mNext = NULL;
                    }
                    mEnemies.mStartEnd.insertFront(&freeNode->unk4);
                    mEnemies.mCount++;
                    (f32&)freeNode->mActorId = id;
                }
                if (mEnemies.mCount > mAllowedEnemyNum) mWaitFrames = (u16)mArgs[3];
            }
        }
        mHasEndedBgm = false;
        mHasListedEnemies = true;
    }
}

void TagHolocaustChecker::setLinks(ActorParam* param)
{
    sead::ListNode* nextNode;
    if (!param) return;
    sead::ListNode* next = mEnemies.mStartEnd.mNext;
    if ((s32)next != (s32)&mEnemies) {
        do {
            nextNode = next->mNext;
            next->erase();
            mEnemies.mCount--;
            field<s32>(next, -0x4) = (s32)mFreeNode;
            mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = nextNode;
        } while ((s32)nextNode != (s32)&mEnemies);
    }
    for (s32 i = 0; param->mLinkCount > i; i++) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(param->mLinks[i * 3], 0);
        if (actorBase) {
            f32 id = flt(actorBase->mId);
            if (mEnemies.mCount < mNodeNum) {
                ActiveActorNode* freeNode = mFreeNode;
                if (freeNode) {
                    mFreeNode = (ActiveActorNode*)freeNode->mActorId;
                    freeNode->mActorId = 0;
                    freeNode->unk4.mPrev = NULL;
                    freeNode->unk4.mNext = NULL;
                }
                mEnemies.mStartEnd.insertFront(&freeNode->unk4);
                mEnemies.mCount++;
                (f32&)freeNode->mActorId = id;
            }
            if (mEnemies.mCount > mAllowedEnemyNum) mWaitFrames = (u16)mArgs[3];
        }
    }
    mHasEndedBgm = false;
}

// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

TagHolocaustChecker::TagHolocaustChecker(ActorParam* param)
    : ActorBase(param),
      mFreeNode((ActiveActorNode*)linkBlocks(mNodeBuffer, sizeof(ActiveActorNode), 96)),
      mNodes((ActiveActorNode*)mNodeBuffer),
      mNodeNum(96),
      mAllowedEnemyNum(param->mArgs[0]),
      mWaitFrames(param->mArgs[3]),
      mEndFrames(180),
      mHasListedEnemies(false),
      mSkipsBgmEnd(param->mArgs[1] == 1),
      mHasEndedBgm(false),
      unk7C3(1)
{
}

void SoundMgr::endBattleRoom()
{
    mBgmMgr->endBattleRoom();
    Course course = sStageMgr->mLocation.mCourse;
    if ((course == cCourse_EnemyAttackS || course == cCourse_EnemyAttackM || course == cCourse_EnemyAttackL) && (mSndObjPool->isPlayingAnyWith("SE_ENV_ENEMY_ATTACK_AUDIENCE_LAST") ^ 1) != 0) mSEPlayer->play(sead::SafeString("SE_ENV_ENEMY_ATTACK_AUDIENCE"));
}

bool SoundMgr::isBattleRoomEnded()
{
    return mBgmMgr->isBattleRoomEnded();
}
