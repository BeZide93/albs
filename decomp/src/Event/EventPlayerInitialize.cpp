#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EventPlayer::initialize(EventPlayerArg* arg, void* soundHost)
{
    xlink::CreateArgELink effectArg;
    s32 soundArg[6];
    if (!mEffects) {
        EventPlayerHost* host = arg->mHost;
        sead::Matrix34f* matrix = arg->mMatrix;
        sead::Vector3f* position = arg->mPosition;
        sead::Vector3f* scale = arg->mScale;
        effectArg.mName = arg->mName;
        effectArg.mActionSlotNum = 3;
        effectArg.mHost = host;
        effectArg.mMatrix = matrix;
        effectArg.mPosition = position;
        effectArg.mScale = scale;
        if (soundHost) {
            xlink::SystemSLink* soundLink = sEffectMgr->mSoundLink;
            new (soundArg) xlink::CreateArgSLink(effectArg.mName, soundHost);
            field<s32>(soundArg, 0x8) = (s32)effectArg.mMatrix;
            field<s32>(soundArg, 0xC) = (s32)effectArg.mPosition;
            field<s32>(soundArg, 0x10) = effectArg.mActionSlotNum;
            xlink::ResUserHeaderSLink* soundHeader = soundLink->mResourceBuffer->searchSoundUser(arg->mName);
            xlink::ResUserHeaderSLink* resUserHeaderSLink2 = soundHeader;
            s32 v2 = 0;
            if ((u32)(s32)resUserHeaderSLink2 != (u32)v2) {
                resUserHeaderSLink2 = (xlink::ResUserHeaderSLink*)soundHeader->mActionNum;
                v2 = 0;
            }
            if ((u32)(s32)resUserHeaderSLink2 == (u32)v2) {
                field<s32>(soundArg, 0x10) = 0;
                mFollowsSoundFrame = false;
            } else {
                mFollowsSoundFrame = true;
            }
            xlink::UserInstanceSLink* sounds_ = soundLink->createUser((xlink::CreateArgSLink*)soundArg, NULL);
            mSounds = sounds_;
            EffectMgr* sEffectMgr2 = sEffectMgr;
            sounds_->mResource->mConditionNames[0] = sEffectMgr2->mSoundMaterialNames;
            mSounds->mResource->mConditionNames[1] = sEffectMgr2->mSoundOptionNames;
            mSounds->setUp(NULL);
        }
        xlink::SystemELink* effectLink = sEffectMgr->mEffectLink;
        xlink::ResUserHeaderELink* effectHeader = effectLink->mResourceBuffer->searchUser(arg->mName);
        if (!effectHeader) {
            if (mSounds) goto LC8;
        } else {
            if (effectHeader->mSetNum != 0) {
                if (effectHeader->mActionNum == 0) goto LC8;
                mFollowsEffectFrame = true;
                goto L48;
            }
            if (mSounds) goto LC8;
        }
        mEffects = NULL;
        return;
    LC8:;
        effectArg.mActionSlotNum = 0;
        mFollowsEffectFrame = false;
    L48:;
        xlink::UserInstanceELink* effects_ = effectLink->createUser(&effectArg, NULL);
        mEffects = effects_;
        effects_->mPlayer = this;
        EffectMgr* sEffectMgr3 = sEffectMgr;
        mEffects->mResource->mConditionNames[0] = sEffectMgr3->mMaterialNames;
        mEffects->mResource->mConditionNames[1] = sEffectMgr3->mOptionNames;
        mEffects->mResource->mConditionNames[2] = sEffectMgr3->mEnvironmentNames;
        mEffects->setUp(NULL);
        unk3A = 1;
        void* oldList = unk1C;
        sead::ListImpl* playerList = &sEffectMgr->mEventPlayers;
        if (oldList) {
            unk1C = NULL;
            mNode.erase();
            field<s32>(oldList, 0x8)--;
        }
        unk1C = playerList;
        playerList->mStartEnd.insertFront(&mNode);
        playerList->mCount++;
        s32 variation = arg->mVariation;
        if (variation != -1) {
            xlink::UserInstanceELink* effects = mEffects;
            if (effects) {
                effects->mConditions[1] = variation;
                xlink::UserInstanceSLink* sounds = mSounds;
                if (sounds) sounds->mCondition1 = variation;
            }
        }
        s32 material = arg->mMaterial;
        if (material != -1) {
            xlink::UserInstanceELink* effects2 = mEffects;
            if (effects2) {
                effects2->mConditions[0] = material;
                xlink::UserInstanceSLink* sounds2 = mSounds;
                if (sounds2) sounds2->mCondition0 = material;
            }
        }
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2) {
            xlink::UserInstanceELink* effects3 = mEffects;
            Course course = sStageMgr2->mLocation.mCourse;
            if (effects3) effects3->mConditions[2] = course;
        }
        Animator* animator = mAnimator;
        if (animator) animator->mEventPlayer = this;
        StateMachineBase* stateMachine = mStateMachine;
        if (stateMachine) stateMachine->mEvents = this;
        playEvents("onInitialize", 2, 0.0f);
        StateMachineBase* stateMachine2 = mStateMachine;
        if (stateMachine2) {
            s8 state = stateMachine2->mState;
            if (state >= 0) {
                sead::SafeString* safeString = (sead::SafeString*)field<s32>(stateMachine2, 0xC);
                if ((u32)field<s32>(stateMachine2, 0x8) > (u32)state) safeString = (sead::SafeString*)((u8*)safeString + state * 36);
                playEvents(*safeString, 1, 0.0f);
            }
        }
        Animator* playingAnimator = mAnimator;
        if (playingAnimator && playingAnimator->mTrackNum > 0) {
            const char* animName = playingAnimator->getAnimName(playingAnimator->mTracks->mAnim);
            playEvents(animName, 0, mAnimator->mTracks->mFrame);
        }
    }
}
