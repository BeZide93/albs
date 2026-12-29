#include "Actor/TagSoundPlayer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagSoundPlayerKind.hpp"
#include "Actor/TagSoundPlayerSound.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Library/VramArea.hpp"
#include "Menu/MapMgr.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sTagSoundPlayerSoundNames[5];
extern u8 data_00725F18[];

void SndObj::setPanBySpeed(f32 pan, f32 speed)
{
    mPan = pan;
    bool v = mHandle->isAttachedSound();
    if (!v) return;
    (mParamFaders.at(0))->setBySpeed(pan, speed);
}

void SndObj::setSurroundPanBySpeed(f32 surroundPan, f32 speed)
{
    mSurroundPan = surroundPan;
    bool v = mHandle->isAttachedSound();
    if (!v) return;
    (mParamFaders.at(1))->setBySpeed(surroundPan, speed);
}

void SoundHandle::setPanBySpeed(f32 pan, f32 speed)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setPanBySpeed(pan, speed);
}

void SoundHandle::setSurroundPanBySpeed(f32 surroundPan, f32 speed)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setSurroundPanBySpeed(surroundPan, speed);
}

void SoundHandle::setPlayerId(u32 playerId)
{
    if (playerId > 0x4000001 && 0x400000B > playerId) {
        SndObj* sndObj = mSndObj;
        mStartInfo.mEnableFlags |= 2;
        mStartInfo.mPlayerId = playerId;
        if (sndObj) sndObj->setPlayerId(playerId);
    }
}

void SoundHandle::setPan(s32 frames, f32 pan)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setPan(frames, pan);
}

void SoundHandle::setPitch_0025B824(f32 pitch)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setPitch(pitch);
}

void SoundHandle::setVolume(s32 frames, f32 volume)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setVolume(frames, volume);
}

void TagSoundPlayer::postCalc(s32 result)
{
    if (mKind == cTagSoundPlayerKind_RoomLink || !mIsInitialized) return;
    mIsInLinkedRoom = false;
    mCanPlay = true;
    mIsPauseWanted = false;
    s32 roomIndex = -1;
    MapRoom* mapRoom = sMapMgr->getCurrentMapRoom();
    if (mapRoom) {
        roomIndex = mapRoom->mIndex;
        if (mLinkedRooms.mCount != 0) {
            s32 v = (s32)((u8*)mLinkedRooms.mStartEnd.mNext + -0x4);
            while ((u32)v != (u32)(s32)&mMoverNodeBuffer[92]) {
                s32 v2 = field<s32>(v, 0x0) == roomIndex ? 1 : 0;
                mIsInLinkedRoom = v2;
                if (v2 != 0) break;
                v = field<s32>(v, 0x8) - 4;
            }
        }
        s32 railTurnCondition = mRailTurnCondition;
        if (railTurnCondition == 1) {
            if (mapRoom->mParam.mRailTurnFrames != 0) goto L39;
        } else if (railTurnCondition != 2 || mapRoom->mParam.mRailTurnFrames == 0) {
            goto L39;
        }
        mCanPlay = false;
    }
L39:;
    if (mKind == cTagSoundPlayerKind_EnvSound) {
        SoundHandle envHandle;
        s16 room = mRoom;
        if (mPlaysInAllRooms || mIsInLinkedRoom || roomIndex == room || room == -1) playSE2(sead::SafeString("SE_ENV_CALC_3D_POS"), &envHandle);
        bool v5 = envHandle.isAttached();
        if (!v5) {
            sSoundMgr->setEnvSoundPan(0.0f);
            sSoundMgr->setEnvSoundSurroundPan(0.0f);
        } else {
            nw::snd::SoundAmbientParam* ambientParam = envHandle.getAmbientParam();
            sSoundMgr->setEnvSoundPan(ambientParam->mPan);
            sSoundMgr->setEnvSoundSurroundPan(ambientParam->mSurroundPan);
        }
    } else {
        updateMoverSounds(roomIndex);
    }
    Actor::postCalc(result);
    if (!mIsPauseWanted) {
        resumeSounds();
        return;
    }
    pauseSounds();
}

// Each mover has one bit in the four masks, so that a sound starts only when what it does changes.
void TagSoundPlayer::updateMoverSounds(s32 room)
{
    u32* p;
    s32 v15;
    s32 restBit;
    s32 i = 0;
    s32 node = (s32)((u8*)mMoverIds.mStartEnd.mNext + -0x4);
    while ((u32)node != (u32)(s32)&mKind) {
        Actor* actor = sActorMgr->mTable.findById(field<s32>(node, 0x0));
        if (actor) {
            actor = sead::DynamicCast<MapPartsMoveBase>(actor);
            if (actor) {
                s32 isAudible = 0;
                if (mCanPlay) {
                    s16 room2 = actor->mRoom;
                    isAudible = !mPlaysInAllRooms && !mIsInLinkedRoom && room2 != -1 && room2 != room ? 0 : 1;
                }
                RailMover* railMover = (RailMover*)field<s32>(actor, 0x414);
                if (railMover) {
                    TagSoundPlayer* tagSoundPlayer = mPlaysHere ? this : (TagSoundPlayer*)actor;
                    bool v3 = railMover->isAtRest();
                    if (!v3) {
                        s8 state = railMover->mStateMachine.mState;
                        if (state != 1 && state != 2 && !railMover->mIsTriggerMoving) {
                            s32 stopBit = lsl(1, i);
                            if ((s32)(mStoppedMovers & stopBit) != 0) goto LFB;
                            if (isAudible != 0 && mSoundIds[4] != -1) playMoverSound(tagSoundPlayer, cTagSoundPlayerSound_Stop);
                            mStoppedMovers |= stopBit;
                            mMovingMovers &= ~stopBit;
                            goto LFB;
                        }
                        s32 moveBit = lsl(1, i);
                        if ((s32)(mStartedMovers & moveBit) != 0) {
                            if ((s32)(mMovingMovers & moveBit) != 0) goto LB1;
                        } else if (isAudible == 0) {
                            mStartedMovers |= moveBit;
                            mMovingMovers |= moveBit;
                            mRestingMovers &= ~moveBit;
                            mStoppedMovers &= ~moveBit;
                            if ((s32)(mMovingMovers & moveBit) != 0) goto LB1;
                        } else if (mSoundIds[0] == -1 || (s32)(mRestingMovers & moveBit) == 0) {
                            if (mSoundIds[3] == -1) {
                                mStartedMovers |= moveBit;
                                mMovingMovers |= moveBit;
                                mRestingMovers &= ~moveBit;
                                mStoppedMovers &= ~moveBit;
                                if ((s32)(mMovingMovers & moveBit) != 0) goto LB1;
                            } else {
                                playMoverSound(tagSoundPlayer, cTagSoundPlayerSound_Start);
                                mStartedMovers |= moveBit;
                                mMovingMovers |= moveBit;
                                mRestingMovers &= ~moveBit;
                                mStoppedMovers &= ~moveBit;
                                if ((s32)(mMovingMovers & moveBit) != 0) goto LB1;
                            }
                        } else {
                            playMoverSound(tagSoundPlayer, cTagSoundPlayerSound_StartUp);
                            mStartedMovers |= moveBit;
                            mMovingMovers |= moveBit;
                            mRestingMovers &= ~moveBit;
                            mStoppedMovers &= ~moveBit;
                            if ((s32)(mMovingMovers & moveBit) != 0) goto LB1;
                        }
                        if (isAudible != 0 && mSoundIds[3] != -1) playMoverSound(tagSoundPlayer, cTagSoundPlayerSound_Start);
                        mMovingMovers |= moveBit;
                        mRestingMovers &= ~moveBit;
                        p = &mStoppedMovers;
                        v15 = mStoppedMovers & ~moveBit;
                        goto LE1;
                    LB1:;
                        if (isAudible == 0) goto LFB;
                        s32 soundIds = mSoundIds[2];
                        if (soundIds == -1) goto LFB;
                        tagSoundPlayer->playSE2(soundIds, &mSoundHandles[2]);
                        bool v18 = mSoundHandles[2].isAttached();
                        if (!v18) goto LFB;
                        mSoundHandles[2].setVolume(0, mLocators[2].calcVolume(NULL));
                        mSoundHandles[2].setPitch_0025B824(mLocators[2].calcPitch(NULL));
                        goto LFB;
                    }
                    restBit = lsl(1, i);
                    if ((s32)(mRestingMovers & restBit) != 0) goto LFB;
                    if (isAudible != 0 && mSoundIds[1] != -1) playMoverSound(tagSoundPlayer, cTagSoundPlayerSound_Rest);
                    mRestingMovers |= restBit;
                    mStoppedMovers |= restBit;
                    mStartedMovers &= ~restBit;
                    p = &mMovingMovers;
                    v15 = mMovingMovers & ~restBit;
                LE1:;
                    *p = v15;
                }
            LFB:;
                if (mPlaysHere && actor->mIsSoundPaused) mIsPauseWanted = true;
            }
        }
        i++;
        node = field<s32>(node, 0x8) - 4;
    }
}

void TagSoundPlayer::calc()
{
    initialize();
}

void TagSoundPlayer::initialize()
{
    xlink::UserInstanceSLink* sounds;
    s32 v6;
    const char* sTagSoundPlayerSoundNames2;
    s32 k;
    if (!mIsInitialized) {
        TagSoundPlayerKind kind = mKind;
        mIsInitialized = true;
        if (kind == cTagSoundPlayerKind_RoomLink) {
            u8 v = mLinkCount;
            if (v != 0) {
                s32 i = 0;
                if (v > 0) {
                    do {
                        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[i * 3], 0);
                        ActorBase* actorBase2 = actorBase;
                        if (actorBase2) {
                            s32 actorId = ((Actor*)actorBase)->getActorId();
                            if (actorId == cActorId_TagSoundPlayer) {
                                actorBase2 = sead::DynamicCast<TagSoundPlayer>(actorBase2);
                                if (actorBase2) {
                                    s32 v2 = field<s32>(actorBase2, 0x4BC);
                                    s16 room = mRoom;
                                    if (v2 != 0) {
                                        s32 v3 = (s32)((u8*)actorBase2 + 0x4B0);
                                        s32 v4 = field<s32>(actorBase2, 0x4B8) - 4;
                                        while (v4 != v3) {
                                            if (field<s32>(v4, 0x0) == room) goto L62;
                                            v4 = field<s32>(v4, 0x8) - 4;
                                        }
                                    }
                                    if (v2 < field<s32>(actorBase2, 0x4C8)) {
                                        sead::ListNode* listNode = (sead::ListNode*)((u8*)actorBase2 + 0x4B4);
                                        s32 v5 = field<s32>(listNode, 0xC);
                                        if (v5 != 0) {
                                            field<s32>(listNode, 0xC) = field<s32>(v5, 0x0);
                                            field<s32>(v5, 0x0) = room;
                                            field<s32>(v5, 0x4) = 0;
                                            field<s32>(v5, 0x8) = 0;
                                        }
                                        listNode->insertFront((sead::ListNode*)(v5 + 4));
                                        field<s32>(listNode, 0x8)++;
                                    }
                                }
                            }
                        }
                    L62:;
                        i++;
                    } while (mLinkCount > i);
                }
            }
        } else if (kind != cTagSoundPlayerKind_EnvSound && mLinkCount != 0) {
            s32 j = 0;
        L69:;
            for (;;) {
                sounds = mEventPlayer.mSounds;
                v6 = (s32)((u8*)this + j * 20);
                sTagSoundPlayerSoundNames2 = sTagSoundPlayerSoundNames[j];
                if (sounds) sounds->searchAsset((xlink::LocatorSLink*)(v6 + 0x50C), sTagSoundPlayerSoundNames2);
                ((xlink::LocatorSLink*)(v6 + 0x50C))->updateKind();
                mSoundIds[j] = field<s32>(v6, 0x518);
                for (;;) {
                    j++;
                    s32 v10 = j;
                    if (v10 >= 5) break;
                    if ((u32)v10 < 5) goto L69;
                }
                k = 0;
                if (mLinkCount <= 0) return;
            L7F:;
                do {
                    ActorBase* actorBase3 = sActorMgr->mTable.findByPlacementId(mLinks[k * 3], 0);
                    ActorBase* actorBase4 = actorBase3;
                    if (actorBase4) {
                        s32 actorId2 = ((Actor*)actorBase3)->getActorId();
                        if (actorId2 != cActorId_TagSoundPlayer) {
                            if (mMoverNodeMax > mMoverIds.mCount) {
                                ActorBase* actorBase5 = (ActorBase*)actorBase4->checkDerivedRuntimeTypeInfo(MapPartsMoveBase::getRuntimeTypeInfoStatic());
                                if (actorBase5) actorBase5 = actorBase4;
                                if (actorBase5) {
                                    s32 id = actorBase4->mId;
                                    if (mMoverNodeMax > mMoverIds.mCount) {
                                        TagSoundPlayerNode* freeMoverNode = mFreeMoverNode;
                                        if (freeMoverNode) {
                                            mFreeMoverNode = (TagSoundPlayerNode*)freeMoverNode->mValue;
                                            freeMoverNode->mValue = id;
                                            freeMoverNode->mListNode.mPrev = NULL;
                                            freeMoverNode->mListNode.mNext = NULL;
                                        }
                                        mMoverIds.mStartEnd.insertFront(&freeMoverNode->mListNode);
                                        mMoverIds.mCount++;
                                    }
                                }
                            }
                        } else {
                            actorBase4 = sead::DynamicCast<TagSoundPlayer>(actorBase4);
                            if (actorBase4) {
                                s32 count = mLinkedRooms.mCount;
                                s16 room2 = actorBase4->mRoom;
                                if (count != 0) {
                                    s32 v12 = (s32)((u8*)mLinkedRooms.mStartEnd.mNext + -0x4);
                                    while ((u32)v12 != (u32)(s32)&mMoverNodeBuffer[92]) {
                                        if (field<s32>(v12, 0x0) == room2) goto LFC;
                                        v12 = field<s32>(v12, 0x8) - 4;
                                    }
                                }
                                if (count < mRoomNodeMax) {
                                    TagSoundPlayerNode* freeRoomNode = mFreeRoomNode;
                                    if (freeRoomNode) {
                                        mFreeRoomNode = (TagSoundPlayerNode*)freeRoomNode->mValue;
                                        freeRoomNode->mValue = room2;
                                        freeRoomNode->mListNode.mPrev = NULL;
                                        freeRoomNode->mListNode.mNext = NULL;
                                    }
                                    mLinkedRooms.mStartEnd.insertFront(&freeRoomNode->mListNode);
                                    mLinkedRooms.mCount++;
                                }
                            }
                        }
                    }
                LFC:;
                    k++;
                } while (mLinkCount > k);
                return;
            }
            k = 0;
            if (mLinkCount > 0) goto L7F;
        }
    }
}

void TagSoundPlayer::playMoverSound(Actor* actor, TagSoundPlayerSound sound)
{
    if ((u32)sound >= 5) return;
    s32 soundIds = mSoundIds[sound];
    if (soundIds != -1) {
        SoundHandle* soundHandle = &mSoundHandles[sound];
        actor->playSE(soundIds, soundHandle);
        if (soundHandle->isAttached()) {
            xlink::LocatorSLink* locatorSLink = &mLocators[sound];
            soundHandle->setVolume(0, locatorSLink->calcVolume(NULL));
            soundHandle->setPitch_0025B824(locatorSLink->calcPitch(NULL));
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

TagSoundPlayer::TagSoundPlayer(ActorParam* param)
    : Actor(param),
      mKind(cTagSoundPlayerKind_Mover),
      mFreeMoverNode((TagSoundPlayerNode*)linkBlocks(mMoverNodeBuffer, sizeof(TagSoundPlayerNode), 8)),
      mMoverNodes((TagSoundPlayerNode*)mMoverNodeBuffer),
      mMoverNodeMax(8),
      mFreeRoomNode((TagSoundPlayerNode*)linkBlocks(mRoomNodeBuffer, sizeof(TagSoundPlayerNode), 4)),
      mRoomNodes((TagSoundPlayerNode*)mRoomNodeBuffer),
      mRoomNodeMax(4),
      mIsInitialized(false),
      mPlaysHere(param->mArgs[1] != 0),
      mPlaysInAllRooms(param->mArgs[2] == 1),
      mIsInLinkedRoom(false),
      mCanPlay(true),
      mIsPauseWanted(false)
{
    mName.format("TagSoundPlayer/%d", param->mArgs[0]);
    if (param->mArgs[0] == 2000) {
        mKind = cTagSoundPlayerKind_RoomLink;
    } else if (param->mArgs[0] == 4000) {
        mKind = cTagSoundPlayerKind_EnvSound;
    }
    if (param->mArgs[2] == 1) {
        mRailTurnCondition = 1;
    } else if (param->mArgs[2] == 2) {
        mRailTurnCondition = 2;
    }
    mStartedMovers = 0;
    mRestingMovers = 0xFFFFFFFF;
    mMovingMovers = 0;
    mStoppedMovers = 0xFFFFFFFF;
    for (s32 i = 0; i < 5; i++) mSoundIds[i] = -1;
}

TagSoundPlayer::~TagSoundPlayer()
{
}

void SoundMgr::setEnvSoundPan(f32 pan)
{
    mEnvSoundMgr->mSound.setPanBySpeed(pan, 0.05f);
}

void SoundMgr::setEnvSoundSurroundPan(f32 surroundPan)
{
    mEnvSoundMgr->mSound.setSurroundPanBySpeed(surroundPan, 0.05f);
}

sead::SafeString* TagSoundPlayer::getEventPlayerName()
{
    return &mName;
}
