#include "Actor/TagSwitchSoundPlayer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/S_00725B44.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSource.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern const char* sTagSwitchSoundNames[2];

void Actor::stopSE(s32 soundId, s32 fadeFrames)
{
    if (mSoundSources.mCount != 0 && soundId != -1) {
        s32 soundSourcesOffset = mSoundSourcesOffset;
        SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
        s32 v = (s32)((u8*)this + -mSoundSourcesOffset + 0x3F8);
        while ((u32)(s32)soundSource != (u32)v) {
            soundSource->stop(soundId, fadeFrames);
            soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
        }
    }
}

void TagSwitchSoundPlayer::postCalc(s32 result)
{
    s32 v5;
    bool isStopped;
    if (!mIsInitialized) return;
    s32 isWaiting = 0;
    mIsInCurrentRoom = false;
    MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
    if (currentMapRoom) mIsInCurrentRoom = mRoom == currentMapRoom->mIndex ? 1 : 0;
    s32 soundActorId = mSoundActorId;
    bool v2 = mPlaysInAllRooms;
    s32 v3 = 0;
    if (v2 == v3) {
        v2 = mIsInCurrentRoom;
        v3 = 0;
    }
    s32 isAudible = v2 != v3 ? 1 : 0;
    Actor* actor = sActorMgr->mTable.findById(soundActorId);
    actor = sead::DynamicCast<Actor>(actor);
    bool isContinuous = mIsContinuous;
    if (!actor) actor = this;
    Actor* soundActor = actor;
    if (!isContinuous) {
        s32 i = 0;
        for (;;) {
            v5 = (s32)((u8*)this + i);
            if (field<u8>(v5, 0x52C) != 0 && field<u8>(v5, 0x52E) == 0) {
                bool isOn = isFlagOn(i);
                if (!isOn) {
                    isWaiting = 1;
                } else {
                    if (mSoundIds[i] != -1 && isAudible != 0) playSound(soundActor, i);
                    field<u8>(v5, 0x52E) = 1;
                    if (i == 1) break;
                }
            }
            i++;
            if (i < 2) continue;
        L8E:;
            if (isWaiting != 0) goto L9D;
            goto L9C;
        }
        if (!mStopsFirst) goto L8E;
        s32 soundIds = mSoundIds[0];
        if (soundIds == -1) goto L8E;
        soundActor->stopSE(soundIds, 0);
        goto L8E;
    }
    if (isAudible == 0 || mSoundIds[0] == -1 || (mHasFlag[0] && !isFlagOn(0))) goto L9D;
    isStopped = isFlagOn(1);
    if (!isStopped) {
        soundActor->playSE2(mSoundIds[0], &mSoundHandles[0]);
        bool isPlaying = mSoundHandles[0].isAttached();
        if (!isPlaying) goto L9D;
        mSoundHandles[0].setVolume(0, mLocators[0].calcVolume(NULL));
        mSoundHandles[0].setPitch_0025B824(mLocators[0].calcPitch(NULL));
        goto L9D;
    }
L9C:;
    mIsDead = true;
L9D:;
    Actor::postCalc(result);
}

void TagSwitchSoundPlayer::calc()
{
    initialize();
}

void TagSwitchSoundPlayer::initialize()
{
    bool isInCurrentRoom;
    ActorBase* soundActor;
    s32 hasSound;
    if (!mIsInitialized) {
        mIsInitialized = true;
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
        S_00725B44* s_00725B44 = data_00725B44;
        if (((s32)s_00725B44 & 1) == 0) {
            s_00725B44 = (S_00725B44*)__cxa_guard_acquire((s32*)&data_00725B44);
            if (s_00725B44) {
                data_00725B48 = (s32)data_006F64F4;
                s_00725B44 = (S_00725B44*)&data_00725B44;
            }
        }
        if (actorBase) {
            s_00725B44 = (S_00725B44*)actorBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48);
            if (s_00725B44) goto L29;
        }
        actorBase = NULL;
    L29:;
        ActorBase* actorBase2 = actorBase;
        if (!actorBase2) {
            soundActor = this;
        } else {
            soundActor = actorBase;
            s_00725B44 = (S_00725B44*)actorBase->mId;
        }
        s32 hasAnySound = 0;
        s32 index = hasAnySound;
        if (actorBase2) mSoundActorId = (s32)s_00725B44;
        do {
            if ((u32)index >= 2) {
                hasSound = 0;
            } else {
                xlink::UserInstanceSLink* sounds = mEventPlayer.mSounds;
                s32 v6 = (s32)((u8*)this + index * 20);
                const char* soundName = sTagSwitchSoundNames[index];
                if (sounds) sounds->searchAsset((xlink::LocatorSLink*)(v6 + 0x43C), soundName);
                ((xlink::LocatorSLink*)(v6 + 0x43C))->updateKind();
                s32 v10 = (s32)((u8*)this + index * 4);
                s32 v11 = field<s32>(v6, 0x448);
                if (field<s32>(v10, 0x464) != v11) field<s32>(v10, 0x464) = v11;
                hasSound = field<s32>(v10, 0x464) != -1 ? 1 : 0;
            }
            index++;
            hasAnySound |= hasSound;
        } while (index < 2);
        s32 isWaiting = 0;
        if (!mIsContinuous) {
            mIsInCurrentRoom = false;
            MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
            if (currentMapRoom) mIsInCurrentRoom = mRoom == currentMapRoom->mIndex ? 1 : 0;
            s32 i = 0;
            if (!mPlaysInAllRooms) {
                isInCurrentRoom = mIsInCurrentRoom;
                if (!isInCurrentRoom) goto L65;
            }
            isInCurrentRoom = true;
        L65:;
            s32 isAudible = isInCurrentRoom;
            for (;;) {
                s32 v14 = (s32)((u8*)this + i);
                if (field<u8>(v14, 0x52C) != 0) {
                    bool isOn = isFlagOn(i);
                    if (!isOn) {
                        isWaiting = 1;
                    } else {
                        field<u8>(v14, 0x52C) = 0;
                        field<u8>(v14, 0x52E) = 1;
                        if (mPlaysAtStart && mSoundIds[i] != -1) {
                            if (i == 0) {
                                if ((!mStopsFirst || !mHasFlag[1] || !isFlagOn(1)) && isAudible != 0) playSound((Actor*)soundActor, i);
                                i = 1;
                                continue;
                            }
                            if (isAudible != 0) playSound((Actor*)soundActor, i);
                        }
                    }
                }
                i++;
                if (i >= 2) break;
            }
            if (isWaiting == 0) mIsDead = true;
        }
        if (hasAnySound == 0) mIsDead = true;
    }
}

void TagSwitchSoundPlayer::playSound(Actor* actor, s32 index)
{
    if ((u32)index >= 2) return;
    s32 soundIds = mSoundIds[index];
    if (soundIds != -1) {
        SoundHandle* soundHandle = &mSoundHandles[index];
        actor->playSE(soundIds, soundHandle);
        if (soundHandle->isAttached()) {
            xlink::LocatorSLink* locatorSLink = &mLocators[index];
            soundHandle->setVolume(0, locatorSLink->calcVolume(NULL));
            soundHandle->setPitch_0025B824(locatorSLink->calcPitch(NULL));
        }
    }
}

TagSwitchSoundPlayer::TagSwitchSoundPlayer(ActorParam* param)
    : Actor(param)
{
    mSoundActorId = 0;
    mIsInitialized = false;
    mIsContinuous = (u16)param->mArgs[1] == 2 ? 1 : 0;
    s32 args = (u16)param->mArgs[1];
    if (args != 1) args = 0;
    mStopsFirst = args;
    s32 args2 = (u16)param->mArgs[2];
    if (args2 != 1) args2 = 0;
    mPlaysAtStart = args2;
    s32 args3 = (u16)param->mArgs[3];
    if (args3 != 1) args3 = 0;
    mPlaysInAllRooms = args3;
    mIsInCurrentRoom = false;
    mName.format("TagSwitchSoundPlayer/%d", param->mArgs[0]);
    mSoundIds[0] = -1;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mHasFlag[0] = flagNums;
    mIsDone[0] = false;
    mSoundIds[1] = -1;
    s32 flagNums2 = param->mFlagNums[1];
    s32 v5 = flagNums != 0 ? 1 : 0;
    s32 v6 = flagNums2;
    if (v6 != 0) flagNums2 = 1;
    mHasFlag[1] = flagNums2;
    mIsDone[1] = false;
    if ((v5 | flagNums2) == 0 && !mIsContinuous) mIsDead = true;
}

TagSwitchSoundPlayer::~TagSwitchSoundPlayer()
{
}

sead::SafeString* TagSwitchSoundPlayer::getEventPlayerName()
{
    return &mName;
}
