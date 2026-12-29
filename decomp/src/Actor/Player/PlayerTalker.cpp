#include "Actor/Player/PlayerTalker.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Player/DeadTimer.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerAnimInfo.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"
#include "Actor/Player/PlayerStateTalkParts.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// The name may hold two animations with a colon between them; the second one follows the first.
void PlayerObject::playFlowAnim(const sead::SafeString& name)
{
    s32 string[19];
    PlayerAnimId anim;
    s32 j;
    s32 isSeparator;
    PlayerAnimId nextAnim = (PlayerAnimId)-1;
    s32 nameLength = name.calcLength();
    s32 separatorLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->calcLength();
    s32 i = 0;
    if (nameLength - separatorLength >= 0) {
        do {
            new (((sead::FixedSafeString<64>*)string)) sead::SafeString(&name.mStringTop[i]);
            s32 v4 = separatorLength;
            ((void (*)(s32))data_006F5990)((s32)((sead::FixedSafeString<64>*)string));
            const char* p = ((sead::FixedSafeString<64>*)string)->cstr();
            const char* p2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->cstr();
            if (p != p2) {
                if (v4 > 0x40000) {
                    v4 = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (v4 <= 0) goto L59;
                }
                const char* stringTop = ((sead::FixedSafeString<64>*)string)->mStringTop;
                for (;;) {
                    s32 stringTop2 = (s8)stringTop[j];
                    if (stringTop2 == 0 && p2[j] == 0) goto L59;
                    if (stringTop2 == 0) break;
                    s32 p22 = (s8)p2[j];
                    if (p22 == 0 || stringTop2 != p22) break;
                    j++;
                    if (j >= v4) goto L59;
                }
                isSeparator = 0;
                goto L5C;
            }
        L59:;
            isSeparator = 1;
        L5C:;
            if (isSeparator != 0) goto L62;
            i++;
        } while (nameLength - separatorLength >= i);
    }
    i = -1;
L62:;
    if (i == -1) {
        anim = findPlayerAnim(name);
    } else {
        new (((sead::FixedSafeString<64>*)string)) sead::FixedSafeString<64>();
        sead::FixedSafeString<64> nextName;
        for (s32 k = 0; k < i; k++) {
            s32 v10 = name.calcLength();
            s32 v11 = (s8)*(k >= 0 && v10 >= k ? &name.mStringTop[k] : (const char*)data_006C57E0);
            s32 v12 = ((sead::FixedSafeString<64>*)string)->calcLength();
            if (((sead::FixedSafeString<64>*)string)->mBufferSize - 1 > v12) {
                const char* stringTop3 = ((sead::FixedSafeString<64>*)string)->mStringTop;
                ((char*)stringTop3)[v12] = v11;
                ((char*)stringTop3)[v12 + 1] = 0;
            }
        }
        s32 v13 = name.calcLength();
        s32 v14 = i + 1;
        while (v14 < v13) {
            s32 v15 = name.calcLength();
            s32 v16 = (s8)*(v14 >= 0 && v15 >= v14 ? &name.mStringTop[v14] : (const char*)data_006C57E0);
            s32 v17 = nextName.calcLength();
            if (nextName.mBufferSize - 1 > v17) {
                const char* stringTop4 = nextName.mStringTop;
                ((char*)stringTop4)[v17] = v16;
                ((char*)stringTop4)[v17 + 1] = 0;
            }
            v14++;
        }
        anim = findPlayerAnim((*(sead::FixedSafeString<64>*)string));
        nextAnim = findPlayerAnim(nextName);
    }
    if (anim != (PlayerAnimId)-1) {
        if (anim == cPlayerAnim_Dash || nextAnim == cPlayerAnim_Dash) mStateMgr->mIsDashWanted = true;
        PlayerStateMgr* stateMgr = mStateMgr;
        if ((u16)stateMgr->mState != 0x97 || anim == cPlayerAnim_KnockDownGuri) {
            void* flowAnims = stateMgr->changeState(0x96);
            if (flowAnims) {
                field<u16>(flowAnims, 0x8) = anim;
                field<u16>(flowAnims, 0xA) = nextAnim;
            }
        } else {
            stateMgr->changeFlowAnim(anim, nextAnim);
        }
    }
}

PlayerAnimId findPlayerAnim(const sead::SafeString& name)
{
    s32 i = 0xAF;
    for (;;) {
        PlayerAnimInfo* playerAnimInfo = &sPlayerAnimInfos[i];
        vcall<void>(playerAnimInfo, 0x8);
        const char* p = playerAnimInfo->mName.cstr();
        const char* p2 = name.cstr();
        if (p == p2) break;
        const char* stringTop = playerAnimInfo->mName.mStringTop;
        s32 j = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[j];
            if (stringTop2 == 0 && p2[j] == 0) return (PlayerAnimId)(s16)i;
            if (stringTop2 == 0) break;
            s32 p22 = (s8)p2[j];
            if (p22 == 0 || stringTop2 != p22) break;
            j++;
            if (j >= 0x40000) return (PlayerAnimId)(s16)i;
        }
        i--;
        if (i <= -1) return (PlayerAnimId)-1;
    }
    return (PlayerAnimId)(s16)i;
}

void PlayerTalker::onJoin()
{
    Talker::onJoin();
    mPlayer->mStateMgr->startTalk();
}

void PlayerStateMgr::startTalk()
{
    s32* p = (s32*)mPlayer->isDead();
    if (!p) {
        PlayerState* currentState = mCurrentState;
        if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Talk) {
            func_002DD8F4();
            return;
        }
        p = currentState->changeState(cPlayerState_Talk);
        if (p) *p = 0;
    }
}

// Whether the angles are more than 100 degrees apart.
bool isAngleBehind(s32 angle, s32 otherAngle)
{
    s32 b8;
    s32 isBehind;
    b8 = angle - otherAngle;
    if ((u32)absAngle(&b8) > 0x471C71C7) {
        isBehind = 1;
    } else {
        isBehind = 0;
    }
    return isBehind;
}

void PlayerStateMgr::enterStage()
{
    bool v = DemoMgr::isDemoStage();
    if (v || sSceneMgr->mSceneKind != cSceneKind_MainGame) mIsRoomChangeWanted = false;
    FilterMgr* sFilterMgr2 = sFilterMgr;
    sFilterMgr2->mIsGlassFilterOff = DemoMgr::isDemoStage();
    if (mHasStartedBell) mIsCameraEventWanted = true;
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    mIsSwordPutAway = ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) && (u32)(course - 4) > 1 && (u32)(course - 0x16) > 1 ? 1 : 0;
    if (sStageMgr2->mLocation.mCourse == cCourse_IndoorLight) {
        if (sStageMgr2->mLocation.mStage == 6) {
            mIsSwordPutAway = false;
            if (sStageMgr2->mLocation.mCourse != cCourse_IndoorLight) goto L3A;
        }
        if (sStageMgr2->mLocation.mStage != 0xB) goto L3F;
        bool v2 = sEventMgr->isFlagOn(0xFB);
        if (v2) mIsSwordPutAway = false;
    }
L3A:;
    if (sStageMgr2->mLocation.mCourse == cCourse_IndoorDark && sStageMgr2->mLocation.mStage == 4) mIsSwordPutAway = false;
L3F:;
    mAreaChange = NULL;
    mAction.reset();
    s16 state = mState;
    mIsOnRaft = false;
    mWasOnRaft = false;
    mWasPeaceful = true;
    mCanPlayIdleAnim = true;
    mIsDashWanted = false;
    mCanSetSafePoint = true;
    mCanRingBell = false;
    mIsMoveBlocked = false;
    mHasSafePoints = true;
    mWallInSide = 0;
    if (state != 0x58) {
        s32 nextState = 0x58;
        if (state == 0x64) {
            nextState = 0x66;
        } else if (state == 0x63) {
            nextState = 0x65;
        } else if (state == 0x5E) {
            nextState = 0x5B;
        } else if (state == 0x83) {
            nextState = 0x84;
        } else if (state == 0x85) {
            nextState = 0x86;
        } else if (state == 0x87) {
            nextState = 0x88;
        }
        if (mPrevStage.mCourse == cCourse_CaveDark && mPrevStage.mStage == 9) nextState = 0x84;
        if (state == 0x62) {
            nextState = 0x61;
        } else {
            if (state != 0x5D) {
                if (state == 0x8B) {
                    nextState = 0x8C;
                    goto LA1;
                }
                if (state == 0x89) {
                    nextState = 0x8C;
                    mPlayer->mIsVisible = false;
                }
                if ((u16)mState == 0x5C) {
                    PlayerStateStageChange* playerStateStageChange = sead::DynamicCast<PlayerStateStageChange>(mCurrentState);
                    if (playerStateStageChange->mIsSwimming) nextState = 0x5A;
                }
                if ((u16)mState != 0x22) goto LA1;
                PlayerObject* player = mPlayer;
                bool v7 = player->hasNoGround(&player->mPosition, true, 1.0f);
                if (!v7) goto LA1;
            }
            nextState = 0x59;
        }
    LA1:;
        StageMgr* sStageMgr3 = sStageMgr;
        Course course2 = sStageMgr3->mLocation.mCourse;
        if (course2 == cCourse_CaveLight) {
            if (sStageMgr3->mLocation.mStage == 0x11 && (u16)sStageMgr3->mLocation.mEntrance == 7) nextState = 0x66;
        } else if (course2 == cCourse_IndoorLight && sStageMgr3->mLocation.mStage == 0xA && (u16)sStageMgr3->mLocation.mEntrance == 0) {
            nextState = 0x58;
        }
        bool v9 = PlayerObject::isMiniGameStage();
        if (v9) {
            mMiniGameItem = 0x17;
            s8 item = mPlayer->mItemSlots[2].mItem;
            if (item == 7 || item == 8 || item == 9 || item == 0xA) mMiniGameItem = item;
            nextState = 0xAD;
        }
        s32* p = mCurrentState->changeState((PlayerStateId)nextState);
        if (p) {
            applyStateChange();
            mCurrentState->clearNextState();
        }
    }
    StageMgr* sStageMgr4 = sStageMgr;
    if ((s8)field<s32>(sStageMgr4, 0x18) == 0 && sStageMgr4->mLocation.mStage == 0x2A) mPlayer->addLife(0x50, 1);
    mHasSafePoints = true;
    StageMgr* sStageMgr5 = sStageMgr;
    Course course3 = sStageMgr5->mLocation.mCourse;
    if (course3 == cCourse_FieldLight) {
        s32 stage = sStageMgr5->mLocation.mStage;
        if (stage != 2 && stage != 0xF && stage != 0x11 && stage != 0x24) goto LF2;
    } else {
        if (course3 != cCourse_FieldDark) goto LF2;
        s32 stage2 = sStageMgr5->mLocation.mStage;
        if (stage2 != 8 && stage2 != 0x11 && stage2 != 0x1A) goto LF2;
    }
    mHasSafePoints = false;
LF2:;
    PlayerModel* model = mModel;
    model->mUpperAnim.resetBlend();
    model->mLowerAnim.resetBlend();
    mModelEffect.mSpring.mValue = 1.0f;
    mModelEffect.mSpring.mVelocity = 0.0f;
    mModelEffect.mOffsetY = 0.0f;
    mModelEffect.mSwordBeamWait = 0;
    mModelEffect.mFrames = 0;
    mModelEffect.mIsInvincible = false;
    mModelEffect.mShadowRate = 0.5f;
    mModelEffect.mShadowRateGoal = 0.5f;
    mDeadTimer.reset();
}

void* PlayerStateMgr::changeState(s32 state)
{
    return mCurrentState->changeState((PlayerStateId)state);
}

void PlayerTalker::onTalkEnd()
{
    Talker::onTalkEnd();
    mPlayer->mStateMgr->endTalk();
}

void PlayerStateMgr::changeFlowAnim(PlayerAnimId anim, PlayerAnimId nextAnim)
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return;
    ((PlayerStateTalk*)currentState)->startRailAnims(anim, nextAnim);
}

void PlayerTalker::onLeave()
{
    Talker::onLeave();
}

void PlayerTalker::onSpeakEnd()
{
    Talker::onSpeakEnd();
}

void PlayerTalker::onSpeakStart()
{
    Talker::onSpeakStart();
}

void DeadTimer::reset()
{
    mFrames = 0;
}

s32 PlayerTalker::playAnimByName(const sead::SafeString& name)
{
    mPlayer->playFlowAnim(name);
    return 1;
}

PlayerTalker::PlayerTalker(PlayerObject* player)
    : Talker(player)
{
    mPlayer = player;
}

Actor* Talker::getActor()
{
    Actor* actor = sActorMgr->mTable.findById(mActorId);
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    return actor2;
}

void PlayerTalker::getPosition(sead::Vector3f* out)
{
    Actor* actor = getActor();
    f32 z = actor->mPosition.z;
    copy<2>(out, &actor->mPosition);
    out->z = z;
}
