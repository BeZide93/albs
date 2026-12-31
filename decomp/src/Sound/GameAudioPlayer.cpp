#include "Sound/GameAudioPlayerParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/AngleTables.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmPlay.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/NewSoundListIsPlaying.hpp"
#include "Sound/SequenceSound.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "Sound/StreamSoundInfo.hpp"
#include "Sound/VolumeNode.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_006A36C8;
extern f32 data_006A36CC;
extern u8 data_006E07EC[];
extern u8 data_006F7BCC[];
extern const char* sBgmNameFieldLightIntro;
extern const char* sBgmNameKinSta2;
extern const char* sBgmNameBossMediumGanon2nd2;
extern const char* sBgmNameEventZora;
extern const char* sBgmNameEventTriforce;
extern const char* sBgmNameEscape2;
extern const char* sBgmNameHyruleRace;

GameAudioPlayer::GameAudioPlayer()
{
    unk11C = (s32)data_006E07EC;
    mVolumes.mPtrNum = 0;
    mVolumes.mPtrNumMax = 0;
    mVolumes.mPtrs = NULL;
    unk178 = 0;
    unk17C = 0;
    mVolumePlayers.mPtrNum = 0;
    mVolumePlayers.mPtrNumMax = 0;
    mVolumePlayers.mPtrs = NULL;
    unk18C = 0;
    unk190 = 0;
    mVolumeCallbacks.mPtrNum = 0;
    mVolumeCallbacks.mPtrNumMax = 0;
    mVolumeCallbacks.mPtrs = NULL;
    unk1A0 = 0;
    unk1A4 = 0;
}

void SndObj::update()
{
    if (!mIsPaused) {
        nw::snd::internal::BasicSound* sound = mHandle->mSound;
        if (!sound || !sound->isPause()) {
            if (!mIsStarted) {
                if (mIsWaiting && !mIsStartSuspended) {
                    s32 groupDelay = mGroupDelay;
                    if (groupDelay <= 0) {
                        s32 v = mStartDelay - 1;
                        mStartDelay = v;
                        if (v > 0) return;
                    } else {
                        mGroupDelay = groupDelay - 1;
                        if (groupDelay != 1 || mStartDelay != 0) return;
                    }
                    startNow();
                }
            } else {
                s32 stopDelay = mStopDelay;
                if (stopDelay != 0xFFFFFF) {
                    mStopDelay = stopDelay - 1;
                    if (stopDelay - 1 <= 0) {
                        s32 stopFadeFrames = mStopFadeFrames;
                        if (mIsWaiting) mIsWaiting = false;
                        mStopDelay = 0xFFFFFF;
                        mStopFadeFrames = 0;
                        mHandle->stop(stopFadeFrames);
                    }
                }
                for (s32 i = 0; i < 5; i++) {
                    Fader* fader = mParamFaders.at(i);
                    fader->update();
                }
                mPlayFrames++;
            }
        }
    }
}

bool SndObj::startNow()
{
    s32 b20[1];
    f32 appliedVolume;
    s32 v;
    mPlayFrames = 0;
    bool isWaiting = mIsWaiting;
    if (isWaiting) {
        nw::snd::SoundStartable* startable = mStartable;
        mIsStarted = true;
        mIsWaiting = false;
        if (startable) {
            if (!mUsesOtherHandle) {
                s32 soundId = mSoundId;
                nw::snd::SoundHandle* handle = mHandle;
                if ((s32)mStartInfo.mEnableFlags == 0) {
                    v = startable->startSound(handle, soundId, NULL);
                    mStartResult = v;
                } else {
                    v = startable->startSound(handle, soundId, &mStartInfo);
                    mStartResult = v;
                }
                if ((u8)v != 0) goto L37;
                f32 volume = mVolume;
                if (mIsStarted || !(volume < volume)) {
                    if (mUsesOtherHandle) volume *= volume;
                    mAppliedVolume = volume;
                    bool v4 = mHandle->isAttachedSound();
                    if (v4) mHandle->setVolume(0, mAppliedVolume);
                }
                f32 pitch = mPitch;
                bool v7 = mHandle->isAttachedSound();
                if (v7) mHandle->setPitch(pitch);
            } else {
                nw::snd::internal::BasicSound* sound = mHandle->mSound;
                if (sound) sound->start();
                bool v10 = mHandle->isAttachedSound();
                if (!v10) {
                    appliedVolume = mAppliedVolume;
                } else {
                    appliedVolume = mHandle->mSound->getMoveVolume();
                }
                f32 x13 = appliedVolume * mVolume;
                mVolume = x13;
                mHandle->setVolume(0, x13);
            }
            f32 pan = mPan;
            bool v13 = mHandle->isAttachedSound();
            if (v13) (mParamFaders.at(0))->set(0, pan);
            f32 surroundPan = mSurroundPan;
            bool v16 = mHandle->isAttachedSound();
            if (v16) (mParamFaders.at(1))->set(0, surroundPan);
            f32 lowPassFilterFrequency = mLowPassFilterFrequency;
            bool v19 = mHandle->isAttachedSound();
            if (v19) (mParamFaders.at(2))->set(0, lowPassFilterFrequency);
            f32 mainSend = mMainSend;
            bool v22 = mHandle->isAttachedSound();
            if (v22) {
                nw::snd::internal::BasicSound* sound2 = mHandle->mSound;
                if (sound2) sound2->mMainSend = mainSend;
            }
            f32 fxSendA = mFxSendA;
            bool v23 = mHandle->isAttachedSound();
            if (v23) (mParamFaders.at(3))->set(0, fxSendA);
            f32 fxSendB = mFxSendB;
            bool v26 = mHandle->isAttachedSound();
            if (v26) (mParamFaders.at(4))->set(0, fxSendB);
            f32 tempoRatio = mTempoRatio;
            bool v29 = mHandle->isAttachedSound();
            if (v29) {
                new (b20) nw::snd::SequenceSoundHandle(mHandle);
                nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b20, 0x0);
                if (sequenceSound) sequenceSound->setTempoRatio(tempoRatio);
                ((nw::snd::SequenceSoundHandle*)b20)->detachSound();
            }
            mStartDelay = 0;
            mBaseStartDelay = 0;
            mGroupDelay = 0;
            return true;
        }
    L37:;
        isWaiting = false;
    }
    return isWaiting;
}

// Starts the sound unless something still holds it back.
bool SndObj::startIfReady()
{
    if (mIsStartSuspended || mGroupDelay != 0 || mStartDelay != 0) return false;
    return startNow();
}

void GameAudio3DMgr::update()
{
    mEngine->update();
}

// Some pieces have a state of their own, which their sound id decides.
void Bgm::onStart(s32 soundId)
{
    s32 b80[1];
    nw::snd::StreamDataInfo streamDataInfo;
    mIsStarted = mStartResult == 0 ? 1 : 0;
    mStartDelay = 0;
    mNextSoundId = -1;
    mStartOffset = 0;
    mLoopCheckPosition = 0;
    mSyncStartFrame = 0;
    mLastPosition = 0;
    mSyncWaitFrames = 0;
    new (b80) nw::snd::StreamSoundHandle(&mHandle);
    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(b80, 0x0);
    s32 v2 = 0;
    if (streamSound) {
        v2 = streamSound->readStreamDataInfo(&streamDataInfo);
        if (v2 != 0) {
            bool isLoop = streamDataInfo.mIsLoop;
            mIsLoop = isLoop;
            s32 v4 = (u16)streamDataInfo.mSampleRate;
            mSampleRate = v4;
            if (isLoop) {
                s32 v5 = streamDataInfo.mLoopEnd + -v4 * 0xA;
                mLoopCheckPosition = v5;
                u32 loopStart = streamDataInfo.mLoopStart;
                if (loopStart > (u32)v5) mLoopCheckPosition = loopStart;
            }
        }
    }
    if (!mIsInterrupting) {
        if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
            mStateMachine.change(3);
            mKeepsVolumeInTalk = true;
        } else {
            bool v8 = DemoMgr::isDemoStage();
            if (!v8) {
                s32 soundId2 = sSoundMgr->getSoundId(sBgmNameKinSta2);
                s32 v9 = soundId2 == soundId ? 1 : 0;
                if (v9 == 0) {
                    s32 soundId8 = sSoundMgr->getSoundId(sBgmNameEventZora);
                    s32 v10 = soundId8 != soundId ? 0 : 1;
                    if (v10 == 0) {
                        s32 soundId14 = sSoundMgr->getSoundId(sBgmNameDungeonCastle);
                        s32 v11 = soundId14 != soundId ? 0 : 1;
                        if (v11 == 0) {
                            s32 soundId20 = sSoundMgr->getSoundId(sBgmNameEventTriforce);
                            s32 v12 = soundId20 != soundId ? 0 : 1;
                            if (v12 == 0) {
                                s32 soundId26 = sSoundMgr->getSoundId(sBgmNameEscape2);
                                s32 v13 = soundId26 != soundId ? 0 : 1;
                                if (v13 == 0) {
                                    s32 soundId32 = sSoundMgr->getSoundId(sBgmNameHyruleRace);
                                    s32 v14 = soundId32 != soundId ? 0 : 1;
                                    if (v14 == 0) {
                                        if ((mFlags & 64) == 0) {
                                            s32 soundId38 = sSoundMgr->getSoundId(sBgmNameBossMediumGanon2nd2);
                                            s32 v15 = soundId38 != soundId ? 0 : 1;
                                            if (v15 != 0) {
                                                mStateMachine.change(9);
                                                goto L128;
                                            }
                                            s32 soundId44 = sSoundMgr->getSoundId(sBgmNameBossMediumGanon2ndEvent2);
                                            s32 v16 = soundId44 != soundId ? 0 : 1;
                                            if (v16 != 0) {
                                                mStateMachine.change(0xA);
                                                goto L128;
                                            }
                                            s32 soundId50 = sSoundMgr->getSoundId(sBgmNameFieldLightIntro);
                                            s32 v17 = soundId50 != soundId ? 0 : 1;
                                            if (v17 != 0) {
                                                EventMgr* sEventMgr2 = sEventMgr;
                                                if (!sEventMgr2) goto L128;
                                                sEventMgr2->setFlag(0xA6, true);
                                                goto L128;
                                            }
                                            StageMgr* sStageMgr2 = sStageMgr;
                                            if (!sStageMgr2) goto L128;
                                            Course course = sStageMgr2->mLocation.mCourse;
                                            if ((u32)(course - 2) > 3 && (u32)(course - 0x16) > 1) goto L128;
                                            s32 flags = mFlags;
                                            if ((flags & 3) != 0 && (flags & 0x100) == 0) {
                                                mMgr->startIndoorVolume(0);
                                                goto L128;
                                            }
                                        } else {
                                            mStateMachine.change(1);
                                        }
                                        mMgr->endIndoorVolume(0);
                                    } else {
                                        StageMgr* sStageMgr3 = sStageMgr;
                                        if (sStageMgr3) {
                                            Course course2 = sStageMgr3->mLocation.mCourse;
                                            if (((u32)(course2 - 2) <= 3 || (u32)(course2 - 0x16) <= 1) && (mFlags & 0x100) == 0) mMgr->startIndoorVolume(0);
                                        }
                                        mStateMachine.change(4);
                                    }
                                } else {
                                    sSoundMgr->addKeptCourse(cCourse_DungeonHagure);
                                }
                            } else {
                                mStateMachine.change(8);
                            }
                        } else {
                            mStateMachine.change(7);
                        }
                    } else {
                        mStateMachine.change(6);
                    }
                } else {
                    mStateMachine.change(5);
                }
            } else if (v2 != 0) {
                mStateMachine.change(2);
                mKeepsVolumeInTalk = true;
                s32 soundId56 = sSoundMgr->getSoundId("BGM_Demo8_mov5");
                s32 v46 = soundId56 == soundId ? 1 : 0;
                if (v46 != 0) sSoundMgr->addKeptCourse(cCourse_Demo);
            }
        }
    L128:;
        if (!mIsInterrupting && sSoundMgr->isBgmPlayingAnyOf(0xC) && !mIsPaused) {
            mHandle.pause(0);
            mIsPaused = true;
        }
    }
    ((nw::snd::StreamSoundHandle*)b80)->detachSound();
}

void Bgm::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    if (mIsPaused) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        if (!sound || sound->getRemainingPauseFadeFrames() == 0) return;
    }
    mPlayFrames++;
}

void Bgm::prepareNext(nw::snd::SoundActor* soundActor)
{
    s32 nextSoundId = mNextSoundId;
    if (nextSoundId == -1) return;
    prepare(soundActor, nextSoundId, mStartOffset);
}

// During an event the music plays its second track.
void Bgm::enterKinSta()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && sEventMgr2->mCurrent) {
        mTrackMask = 2;
        mKeepsVolumeInTalk = true;
    }
}

// Returns true when the music has started.
bool Bgm::countDown()
{
    if (!mIsStarted && !mIsPaused && !mIsPausedForInterruption && (mHandle.isAttachedSound() || mNextSoundId != -1) && !mIsStarted && mStartDelay > 0 && (!mWaitsForInterruption || !sSoundMgr->isBgmInterrupted())) {
        if (mWaitsForEvent) {
            EventMgr* sEventMgr2 = sEventMgr;
            if ((sEventMgr2 && sEventMgr2->mCurrent) || sSoundMgr->isWaitingForEventBgm()) return false;
        }
        s32 startDelay = mStartDelay;
        if (startDelay > 0) {
            mStartDelay = startDelay - 1;
            if (startDelay == 1) {
                bool v = mHandle.isAttachedSound();
                if (v) {
                    nw::snd::internal::BasicSound* sound = mHandle.mSound;
                    if (sound) sound->start();
                    nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
                    onStart(sound2 ? (s32)sound2->mSoundId : -1);
                }
                return true;
            }
        }
    }
    return false;
}

// The kind of the room decides how loud the lava is.
void EnvSoundMgr::update()
{
    if ((u8)mStateMachine.mState != 0) {
        s32 isFirst = mPrevRoomKind == -1 ? 1 : 0;
        mPrevRoomKind = mRoomKind;
        mPrevFloor = mFloor;
        bool prevD9 = mIsOutdoors;
        MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
        if (!currentMapRoom) {
            mRoomKind = -1;
            mIsOutdoors = false;
            mFloor = -1;
        } else {
            mRoomKind = currentMapRoom->mParam.mArgs[3];
            mFloor = currentMapRoom->mParam.mArgs[1];
            mIsOutdoors = currentMapRoom->mParam.mRailTurnFrames == 0 ? 1 : 0;
        }
        if (mIsOutdoors != prevD9) {
            mIsOutdoorsChanged = true;
        } else {
            mIsOutdoorsChanged = false;
        }
        mStateMachine.execute();
        s32 roomKind = mRoomKind;
        if (roomKind == 4) {
            StageMgr* sStageMgr2 = sStageMgr;
            if (sStageMgr2) {
                Course course = sStageMgr2->mLocation.mCourse;
                if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (sPlayerMgr2 && sPlayerMgr2->isChangingRoom()) goto L74;
                }
            }
            sSoundMgr->holdEnvSound("SE_ENV_LAVA", &mSound);
        L74:;
            if (mPrevRoomKind != mRoomKind) mSound.setVolume(isFirst != 0 ? 0 : 0x3C, 1.0f);
        } else if (roomKind == 5) {
            sSoundMgr->holdEnvSound("SE_ENV_LAVA", &mSound);
            if (mPrevRoomKind != mRoomKind) mSound.setVolume(isFirst != 0 ? 0 : 0x3C, 0.75f);
        } else if (roomKind == 6) {
            sSoundMgr->holdEnvSound("SE_ENV_LAVA", &mSound);
            if (mPrevRoomKind != mRoomKind) mSound.setVolume(isFirst == 0 ? 0x3C : 0, 0.5f);
        }
    }
}

// Called by the player when its sounds are up to date.
void SoundMgr::updateAfterPlayer()
{
    mBgmMgr->update();
    mSndObjPool->update();
    mSourceMgr->update();
    mSEPlayer->update();
}

void BgmMgr::update()
{
    bool v = sSoundMgr->mIsPaused;
    if (mStopping.mCount != 0) {
        s32 offset = mStopping.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mStopping.mStartEnd.mNext + -offset);
        s32 v2 = field<s32>(bgm, offset + 0x4);
        s32 v3 = (s32)((u8*)this + -mStopping.mOffset + 0x44);
        while ((u32)(s32)bgm != (u32)v3) {
            if (!bgm->mHandle.isAttachedSound()) {
                bgm->reset();
                ((sead::ListNode*)((u8*)bgm + mStopping.mOffset))->erase();
                mStopping.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
                mFree.mCount++;
            }
            bgm = (Bgm*)(v2 - offset);
            v2 = field<s32>(v2, 0x4);
        }
    }
    if (mPreparing.mCount != 0) {
        s32 v7 = 0;
        s32 offset2 = mPreparing.mOffset;
        s32 v8 = 1;
        Bgm* bgm2 = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset2);
        s32 v9 = (s32)((u8*)this + -offset2 + 0x24);
        s32 v10 = field<s32>(bgm2, offset2 + 0x4);
        while ((u32)(s32)bgm2 != (u32)v9) {
            bool v11 = false;
            if (mCanStart && !v) v11 = bgm2->countDown();
            if (v8 == 0) {
                if (v11) {
                    ((sead::ListNode*)((u8*)bgm2 + mPreparing.mOffset))->erase();
                    mPreparing.mCount--;
                    mPlaying.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mPlaying.mOffset));
                    mPlaying.mCount++;
                } else if (v7 != 0) {
                    bgm2->prepareNext(&mSoundActor);
                }
                v7 = 0;
            } else {
                if (v11) {
                    ((sead::ListNode*)((u8*)bgm2 + mPreparing.mOffset))->erase();
                    mPreparing.mCount--;
                    mPlaying.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mPlaying.mOffset));
                    mPlaying.mCount++;
                } else if (bgm2->mNextSoundId == -1) {
                    nw::snd::internal::BasicSound* sound = bgm2->mHandle.mSound;
                    if (sound && sound->isPrepared()) {
                        ((sead::ListNode*)((u8*)bgm2 + mPreparing.mOffset))->erase();
                        mPreparing.mCount--;
                        mPrepared.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mPrepared.mOffset));
                        v7 = 1;
                        mPrepared.mCount++;
                    } else if (!bgm2->mHandle.isAttachedSound()) {
                        bgm2->reset();
                        ((sead::ListNode*)((u8*)bgm2 + mPreparing.mOffset))->erase();
                        mPreparing.mCount--;
                        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mFree.mOffset));
                        v7 = 1;
                        mFree.mCount++;
                    }
                } else if (mPlaying.mCount == 0 || mStopping.mCount == 0) {
                    bgm2->prepareNext(&mSoundActor);
                }
                v8 = 0;
            }
            bgm2 = (Bgm*)(v10 - offset2);
            v10 = field<s32>(v10, 0x4);
        }
    }
    if (mPrepared.mCount != 0) {
        s32 offset3 = mPrepared.mOffset;
        Bgm* bgm3 = (Bgm*)((u8*)mPrepared.mStartEnd.mNext + -offset3);
        s32 v24 = field<s32>(bgm3, offset3 + 0x4);
        s32 v25 = (s32)((u8*)this + -mPrepared.mOffset + 0x34);
        while ((u32)(s32)bgm3 != (u32)v25) {
            if (!bgm3->mHandle.isAttachedSound()) {
                bgm3->reset();
                ((sead::ListNode*)((u8*)bgm3 + mPrepared.mOffset))->erase();
                mPrepared.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm3 + mFree.mOffset));
                mFree.mCount++;
            } else if (mCanStart && !v && bgm3->countDown()) {
                ((sead::ListNode*)((u8*)bgm3 + mPrepared.mOffset))->erase();
                mPrepared.mCount--;
                mPlaying.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm3 + mPlaying.mOffset));
                mPlaying.mCount++;
            }
            bgm3 = (Bgm*)(v24 - offset3);
            v24 = field<s32>(v24, 0x4);
        }
    }
    if (mPlaying.mCount != 0) {
        s32 offset4 = mPlaying.mOffset;
        s32 v31 = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset4);
        s32 v32 = field<s32>(v31, offset4 + 0x4);
        s32 v33 = (s32)((u8*)this + -offset4 + 0x14);
        while (v31 != v33) {
            Bgm* bgm4 = (Bgm*)v31;
            if (!((nw::snd::SoundHandle*)(v31 + 0xC))->isAttachedSound()) {
                bgm4->reset();
                ((sead::ListNode*)(mPlaying.mOffset + v31))->erase();
                mPlaying.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)(mFree.mOffset + v31));
                mFree.mCount++;
            } else {
                bgm4->update();
            }
            v31 = v32 - offset4;
            v32 = field<s32>(v32, 0x4);
        }
    }
}

void SoundSourceMgr::update()
{
    mFxSendFader.Fader::update();
    sead::OffsetListHead* value = (sead::OffsetListHead*)bits(mFxSendFader.mValue);
    s32 count = mUsed.mCount;
    unk90 = (SoundSource*)value;
    if (count != 0) {
        s32 offset = mUsed.mOffset;
        SoundSource* soundSource = (SoundSource*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v3 = field<s32>(soundSource, offset + 0x4);
        value = &mUsed;
        s32 v4 = (s32)((u8*)value + -offset);
        while ((u32)(s32)soundSource != (u32)v4) {
            soundSource->removeStoppedSounds();
            value = (sead::OffsetListHead*)soundSource;
            if (!soundSource->mIsUsed) {
                value = (sead::OffsetListHead*)((SoundSource*)value)->hasSounds();
                if (!value) {
                    value = (sead::OffsetListHead*)soundSource->mActorId;
                    if (!value) {
                        ((sead::ListNode*)((u8*)soundSource + mUsed.mOffset))->erase();
                        mUsed.mCount--;
                        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)soundSource + mFree.mOffset));
                        value = (sead::OffsetListHead*)(mFree.mCount + 1);
                        mFree.mCount = (s32)value;
                    }
                }
            }
            soundSource = (SoundSource*)(v3 - offset);
            v3 = field<s32>(v3, 0x4);
        }
    }
}

void SndObjPool::update()
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        bool isPaused = sSoundMgr->mIsPaused;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = field<s32>(sndObj, offset + 0x4);
        s32 v2 = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (!sndObj->isActive()) {
                free(sndObj);
            } else if (!isPaused) {
                sndObj->update();
            }
            sndObj = (SndObj*)(v - offset);
            v = field<s32>(v, 0x4);
        }
    }
}

// Called by a fader when its value changes.
void setSoundPlayerVolume(nw::snd::SoundPlayer** soundPlayer, f32 volume)
{
    (*soundPlayer)->setVolume(volume);
}

void GameAudioPlayer::resetPlayerVolumes()
{
    u32 v = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    for (s32 i = 0; (u32)i < v; i++) {
        ((u32)mVolumes.mPtrNum > (u32)i ? (Fader*)mVolumes.mPtrs[i] : NULL)->set(0, 1.0f);
    }
}

void GameAudioPlayer::calc()
{
    if (!nw::snd::isSoundSystemInitialized()) return;
    void** ptrs = mVolumes.mPtrs;
    void** p = &ptrs[mVolumes.mPtrNum];
    while (ptrs != p) {
        void* ptrs2 = *ptrs;
        vcall<void>(ptrs2, 0x8);
        ptrs = &ptrs[1];
    }
    sSoundMgr->update();
    sead::AudioPlayer::calc();
    sSoundMgr->updateAfterPlayer();
}

void GameAudioPlayer::createPlayerVolumes()
{
    u32 v = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if ((s32)v > 0) {
        void* p = operator new[](v * 7 << 2, NULL, 4);
        if (p) {
            unk178 = (s32)p;
            if ((s32)((s32)v - 1) > 0) {
                s32 v3 = 0;
                s32 v4 = (s32)v - 1;
                do {
                    v4--;
                    field<s32>(p, v3 * 4) = (s32)((u8*)p + v3 * 4 + 0x18);
                    v3 += 6;
                } while (v4 != 0);
            }
            field<s32>(p, v * 24 - 0x18) = 0;
            unk17C = (s32)p;
            mVolumes.setBuffer(v, (u8*)p + v * 24);
        }
    }
    bool v6 = sead::isRoomInPtrArray(&mVolumes, 0, v);
    if (v6) {
        s32 ptrNum = mVolumes.mPtrNum;
        if (ptrNum > 0) {
            void** ptrs = mVolumes.mPtrs;
            memmove(&ptrs[v], ptrs, ptrNum << 2);
        }
        s32 i = 0;
        if ((s32)v > 0) {
            do {
                s32 v9 = unk178;
                if (v9 != 0) {
                    unk178 = field<s32>(v9, 0x0);
                    new ((void*)v9) Fader(1.0f);
                }
                s32 v10 = i;
                i++;
                mVolumes.mPtrs[v10] = (void*)v9;
            } while (i < (s32)v);
        }
        mVolumes.mPtrNum += v;
    }
    if ((s32)v > 0) {
        void* p2 = operator new[](v << 3, NULL, 4);
        if (p2) {
            unk18C = (s32)p2;
            if ((s32)((s32)v - 1) > 0) {
                s32 v12 = 0;
                s32 v13 = (s32)v - 1;
                do {
                    v13--;
                    field<s32>(p2, v12 * 4) = (s32)((u8*)p2 + v12 * 4 + 0x4);
                    v12++;
                } while (v13 != 0);
            }
            field<s32>(p2, v * 4 - 0x4) = 0;
            unk190 = (s32)p2;
            mVolumePlayers.setBuffer(v, (u8*)p2 + v * 4);
        }
    }
    for (s32 j = 0; (u32)j < v; j++) {
        nw::snd::SoundPlayer* soundPlayer2 = sSoundMgr->getSoundPlayer(j);
        bool v15 = sead::isRoomInPtrArray(&mVolumePlayers, j, 1);
        if (v15) {
            s32 ptrNum2 = mVolumePlayers.mPtrNum;
            s32 v16 = j;
            if (ptrNum2 > v16) {
                void** ptrs2 = mVolumePlayers.mPtrs;
                memmove(&ptrs2[v16 + 1], &ptrs2[j], (ptrNum2 - v16) * 4);
            }
            s32 v19 = unk18C;
            if (v19 != 0) {
                unk18C = field<s32>(v19, 0x0);
                field<s32>(v19, 0x0) = (s32)soundPlayer2;
            }
            mVolumePlayers.mPtrs[j] = (void*)v19;
            mVolumePlayers.mPtrNum++;
        }
    }
    if ((s32)v > 0) {
        void* p3 = operator new[](v * 0x14, NULL, 4);
        if (p3) {
            unk1A0 = (s32)p3;
            if ((s32)((s32)v - 1) > 0) {
                s32 v21 = 0;
                s32 v22 = (s32)v - 1;
                do {
                    v22--;
                    field<s32>(p3, v21 * 4) = (s32)((u8*)p3 + v21 * 4 + 0x10);
                    v21 += 4;
                } while (v22 != 0);
            }
            field<s32>(p3, v * 16 - 0x10) = 0;
            unk1A4 = (s32)p3;
            mVolumeCallbacks.setBuffer(v, (u8*)p3 + v * 16);
        }
    }
    s32 k = 0;
    if ((s32)v != 0) {
        do {
            void** ptrNum3 = (void**)mVolumePlayers.mPtrNum;
            void** p4 = ptrNum3;
            s32 v24 = k;
            if ((u32)(s32)p4 > (u32)v24) ptrNum3 = mVolumePlayers.mPtrs;
            f32 x21 = data_006A36C8;
            f32 x22 = data_006A36CC;
            void* p5 = (u32)(s32)p4 > (u32)v24 ? ptrNum3[k] : NULL;
            bool v25 = sead::isRoomInPtrArray(&mVolumeCallbacks, k, 1);
            if (v25) {
                s32 ptrNum4 = mVolumeCallbacks.mPtrNum;
                s32 v26 = k;
                if (ptrNum4 > v26) {
                    void** ptrs3 = mVolumeCallbacks.mPtrs;
                    memmove(&ptrs3[v26 + 1], &ptrs3[k], (ptrNum4 - v26) * 4);
                }
                s32 v29 = unk1A0;
                if (v29 != 0) {
                    unk1A0 = field<s32>(v29, 0x0);
                    field<s32>(v29, 0x4) = (s32)p5;
                    field<f32>(v29, 0x8) = x21;
                    field<f32>(v29, 0xC) = x22;
                    field<s32>(v29, 0x0) = (s32)data_006F7BCC;
                }
                mVolumeCallbacks.mPtrs[k] = (void*)v29;
                mVolumeCallbacks.mPtrNum++;
            }
            s32 ptrNum5 = mVolumeCallbacks.mPtrNum;
            void* p6 = (u32)mVolumes.mPtrNum > (u32)k ? mVolumes.mPtrs[k] : NULL;
            void* p7 = (u32)ptrNum5 > (u32)k ? mVolumeCallbacks.mPtrs[k] : NULL;
            k++;
            field<s32>(p6, 0x14) = (s32)p7;
        } while ((u32)k < v);
    }
}

void SoundGroup::normalizeVolume()
{
    if ((mFlags & 4) != 0) {
        s32 soundsOffset = mSoundsOffset;
        f32 x = 1.0f;
        f32 x2 = 0.0f;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = (s32)((u8*)this + -soundsOffset + 0x8);
        if ((u32)(s32)sndObj != (u32)v) {
            do {
                if (!sndObj->mIsStarted || sndObj->mPlayFrames != 0) {
                    nw::snd::SoundAmbientParam* ambientParam = sndObj->getAmbientParam();
                    if (ambientParam) x2 = ambientParam->mVolume + x2;
                }
                sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
            } while ((u32)(s32)sndObj != (u32)v);
            if (x2 > 1.0f) x = x / (logTable(x2) + x);
        }
        if (mPrevStartedNum == 0) {
            mVolume.set(0, x);
        } else {
            mVolume.setBySpeed(x, 0.05f);
        }
        mVolume.Fader::update();
        s32 soundsOffset2 = mSoundsOffset;
        SndObj* sndObj2 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset2);
        while ((u32)(s32)sndObj2 != (u32)v) {
            sndObj2->scaleVolume(mVolume.mValue);
            sndObj2 = (SndObj*)(field<s32>(sndObj2, soundsOffset2 + 0x4) - soundsOffset2);
        }
    }
}

// Volume, pan and sends of the merged sound come from what the single ones would have.
void SoundGroup::updateMergedSound()
{
    bool areSndObjsPaused;
    s32 sound;
    SoundMgr* sSoundMgr2 = sSoundMgr;
    if (!sSoundMgr2->mIsPaused) {
        areSndObjsPaused = sSoundMgr2->mAreSndObjsPaused;
        if (!areSndObjsPaused) goto LE;
    }
    if (mIsPaused) return;
    areSndObjsPaused = true;
LE:;
    mIsPaused = areSndObjsPaused;
    s32 soundsOffset = mSoundsOffset;
    f32 x = 0.0f;
    s32 i = 0;
    SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
    s32 v = (s32)((u8*)this + -soundsOffset + 0x8);
    f32 x2 = x;
    f32 x3 = x;
    f32 x4 = x;
    f32 x5 = x;
    while ((u32)(s32)sndObj != (u32)v) {
        f32* p = &sndObj->mVolume;
        if (!sndObj->mIsStarted || sndObj->mPlayFrames != 0) {
            if (field<u8>(p, 0xC) != 0) {
                sound = 1;
            } else {
                sound = (s32)sndObj->mHandle->mSound;
                if (sound != 0) {
                    if (((nw::snd::internal::BasicSound*)sound)->isPause()) goto L33;
                    goto L35;
                }
            }
            if (sound == 0) goto L35;
        L33:;
            i++;
            goto L41;
        L35:;
            nw::snd::SoundAmbientParam* ambientParam = sndObj->getAmbientParam();
            f32 volume = ambientParam->mVolume;
            x2 = volume + x2;
            x3 = x3 + ambientParam->mPan * volume;
            x = x + ambientParam->mSurroundPan * volume;
            x4 = x4 + ambientParam->mFxSend * volume;
            x5 = x5 + ambientParam->mLowPassFilterFrequency * volume;
        }
    L41:;
        sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
    }
    SndObj* sndObj2 = sSoundMgr->mSEPlayer->hold(mMergedSoundId);
    if (sndObj2) {
        if (mSounds.mCount != i) {
            sndObj2->resume(5);
        } else {
            sndObj2->pause(1);
        }
        if (x2 > 0.0f) {
            f32 x18 = x3 / x2;
            if (mPrevStartedNum == 0) {
                mPan.set(0, x18);
            } else {
                mPan.setBySpeed(x18, 0.05f);
            }
            f32 x27 = x / x2;
            if (mPrevStartedNum == 0) {
                mSurroundPan.set(0, x27);
            } else {
                mSurroundPan.setBySpeed(x27, 0.05f);
            }
            if (mPrevStartedNum == 0) {
                mFxSend.set(0, x4);
            } else {
                mFxSend.setBySpeed(x4, 0.05f);
            }
            if (mPrevStartedNum == 0) {
                mLowPassFilterFrequency.set(0, x5);
            } else {
                mLowPassFilterFrequency.setBySpeed(x5, 0.05f);
            }
        }
        if (x2 > 1.0f) {
            x2 = logTable(x2) + 1.0f;
            if (x2 > 1.3f) x2 = 1.3f;
        }
        if (mPrevStartedNum == 0) {
            mVolume.set(0, x2);
        } else {
            mVolume.setBySpeed(x2, 0.05f);
        }
        mPan.Fader::update();
        mSurroundPan.Fader::update();
        mFxSend.Fader::update();
        mLowPassFilterFrequency.Fader::update();
        mVolume.Fader::update();
        sndObj2->setVolume(0, mVolume.mValue);
        sndObj2->setPan(0, mPan.mValue);
        sndObj2->setSurroundPan(0, mSurroundPan.mValue);
        sndObj2->setFxSendA(0, mFxSend.mValue);
        sndObj2->setLowPassFilterFrequency(0, mLowPassFilterFrequency.mValue);
        if (mIsPaused) sndObj2->extendHold(3);
    }
}

// Looks first for one sound that stands for several: NAME_2 for two at once, or NAME_BIND.
void SoundGroup::startSounds()
{
    nw::snd::SoundAmbientParam soundAmbientParam;
    s32 mergedSoundId;
    s32 mergedSoundId2;
    if ((mFlags & 8) != 0) {
        s32 soundsOffset = mSoundsOffset;
        s32 v = (s32)((u8*)this + -soundsOffset + 0x8);
        s32 v2 = (s32)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 newSoundNum = 0;
        if (v2 != v) {
            do {
                s32 v3 = field<s32>(v2, soundsOffset + 0x4);
                if (field<u8>(v2, 0x10E) == 0) newSoundNum++;
                v2 = v3 - soundsOffset;
            } while (v2 != v);
            if (newSoundNum > 1) {
                const char* soundName_ = sSoundMgr->getSoundName(mSoundId);
                sead::FixedSafeString<64> string;
                string.format("%s_%d", soundName_, newSoundNum);
                bool v6 = sSoundMgr->hasSound(string);
                if (!v6) {
                    mergedSoundId = mMergedSoundId;
                } else {
                    mergedSoundId = sSoundMgr->getSoundId(string);
                    mMergedSoundId = mergedSoundId;
                }
                if (mergedSoundId == -1) {
                    string.format("%s_BIND", soundName_);
                    bool v10 = sSoundMgr->hasSound(string);
                    if (!v10) {
                        mergedSoundId2 = mMergedSoundId;
                    } else {
                        mergedSoundId2 = sSoundMgr->getSoundId(string);
                        mMergedSoundId = mergedSoundId2;
                    }
                    if (mergedSoundId2 == -1) goto LAF;
                }
                s32 soundsOffset2 = mSoundsOffset;
                f32 volumeSum = 0.0f;
                SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset2);
                f32 panSum = 0.0f;
                f32 frequencySum = 0.0f;
                s32 next = field<s32>(sndObj, soundsOffset2 + 0x4);
                f32 surroundPanSum = volumeSum;
                f32 x21 = volumeSum;
                s32 v13 = (s32)((u8*)this + -soundsOffset2 + 0x8);
                while ((u32)(s32)sndObj != (u32)v13) {
                    if (!sndObj->mIsGroupHandled) {
                        SoundSource* source = sndObj->mSource;
                        if (!source) {
                            volumeSum += 1.0f;
                        } else {
                            soundAmbientParam.mVolume = 1.0f;
                            soundAmbientParam.mPitch = 1.0f;
                            soundAmbientParam.mPan = 0.0f;
                            soundAmbientParam.mSurroundPan = 0.0f;
                            soundAmbientParam.mFxSend = 0.0f;
                            soundAmbientParam.mLowPassFilterFrequency = 0.0f;
                            soundAmbientParam.mBiquadFilterValue = 0.0f;
                            soundAmbientParam.mBiquadFilterType = 0;
                            soundAmbientParam.mPriority = 0;
                            soundAmbientParam.mUserData = 0;
                            sSoundMgr->calculateAmbientParam(mSoundId, source, &soundAmbientParam);
                            f32 volume = soundAmbientParam.mVolume;
                            volumeSum = volume + volumeSum;
                            panSum = panSum + soundAmbientParam.mPan * volume;
                            surroundPanSum = surroundPanSum + soundAmbientParam.mSurroundPan * volume;
                            x21 = x21 + soundAmbientParam.mFxSend * volume;
                            frequencySum = frequencySum + soundAmbientParam.mLowPassFilterFrequency * volume;
                        }
                        sndObj->stop(0);
                        ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                        mSounds.mCount--;
                    }
                    sndObj = (SndObj*)(next - soundsOffset2);
                    next = field<s32>(next, 0x4);
                }
                SndObj* sndObj2 = sSoundMgr->mSEPlayer->play(mMergedSoundId);
                if (sndObj2) {
                    if (volumeSum > 0.0f) {
                        panSum = panSum / volumeSum;
                        surroundPanSum = surroundPanSum / volumeSum;
                    }
                    if (volumeSum > 1.0f) {
                        volumeSum = logTable(volumeSum) + 1.0f;
                        if (volumeSum > 1.3f) volumeSum = 1.3f;
                    }
                    sndObj2->setVolume(0, volumeSum);
                    sndObj2->setPan(0, panSum);
                    sndObj2->setSurroundPan(0, surroundPanSum);
                    sndObj2->setFxSendA(0, x21);
                    sndObj2->setLowPassFilterFrequency(0, frequencySum);
                }
            }
        }
    }
LAF:;
    s32 soundsOffset3 = mSoundsOffset;
    s32 playingNum = 0;
    s32 startDelay = playingNum;
    SndObj* sndObj3 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset3);
    s32 v33 = (s32)((u8*)this + -soundsOffset3 + 0x8);
    while ((u32)(s32)sndObj3 != (u32)v33) {
        f32* p2 = &sndObj3->mVolume;
        if (!sndObj3->mIsWaiting || field<u8>(p2, 0xA) == 0) {
            if (field<u8>(p2, 0xE) == 0) {
                sndObj3->mIsGroupHandled = true;
                if ((mFlags & 1) != 0 && playingNum > 0) {
                    f32 startVolume = 0.9f - (f32)playingNum * 0.2f;
                    if (startVolume < 0.3f) startVolume = 0.3f;
                    sndObj3->scaleStartVolume(startVolume);
                }
                sndObj3->start((mFlags & 2) == 0 ? 0 : startDelay);
            }
            if (!sndObj3->mIsWaiting) {
                bool v37 = sndObj3->isActive();
                if (!v37) goto L108;
                s32 playFrames = sndObj3->mPlayFrames;
                if (playFrames == 0) {
                    startDelay = 2;
                } else if ((u32)playFrames < 2) {
                    s32 v39 = 2 - playFrames;
                    if (startDelay > v39) v39 = startDelay;
                    startDelay = v39;
                }
                if (mOverlapFrames <= (u32)playFrames) goto L108;
            } else {
                s32 groupDelay = sndObj3->mGroupDelay;
                if (groupDelay == 0) {
                    startDelay = 2;
                } else {
                    s32 v40 = groupDelay + 2;
                    if (startDelay > v40) v40 = startDelay;
                    startDelay = v40;
                }
            }
            playingNum++;
        }
    L108:;
        sndObj3 = (SndObj*)(field<s32>(sndObj3, soundsOffset3 + 0x4) - soundsOffset3);
    }
}

void SoundGroup::reset()
{
    mFlags = 0;
    mStartedNum = 0;
    mPrevStartedNum = 0;
    mMergedSoundId = -1;
    mSoundId = -1;
    mOverlapFrames = 0;
    unk2E = 0;
    mVolume.set(0, 1.0f);
    mPan.set(0, 0.0f);
    mSurroundPan.set(0, 0.0f);
    mFxSend.set(0, 0.0f);
    mLowPassFilterFrequency.set(0, 0.0f);
    mIsPaused = false;
}

void SoundGroup::add(SndObj* sound)
{
    sead::ListNode* listNode = (sead::ListNode*)((u8*)sound + mSoundsOffset);
    if (listNode->mNext || listNode->mPrev) {
        sound->stop(0);
        return;
    }
    mSounds.mStartEnd.insertFront(listNode);
    mSounds.mCount++;
}

void SoundGroup::update()
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        s32 i = 0;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = field<s32>(sndObj, soundsOffset + 0x4);
        s32 v2 = (s32)((u8*)this + -soundsOffset + 0x8);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (!sndObj->isActive()) {
                ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                mSounds.mCount--;
            } else if (!sndObj->mIsStarted || sndObj->mPlayFrames != 0) {
                i++;
            }
            sndObj = (SndObj*)(v - soundsOffset);
            v = field<s32>(v, 0x4);
        }
        s32 count = mSounds.mCount;
        mPrevStartedNum = mStartedNum;
        mStartedNum = i;
        if (count != 0) {
            s32 flags = mFlags;
            if ((flags & 16) != 0) {
                updateMergedSound();
                return;
            }
            if ((flags & 0xB) != 0) startSounds();
            if ((mFlags & 4) != 0) normalizeVolume();
        }
    }
}

// The least volume of the tree times that of the four faders.
void BgmMgr::updateVolume()
{
    mVolume.VolumeNode::update();
    f32 x5 = mVolume.getValue(2);
    s32 i = 0;
    do {
        Fader* fader = mVolumeFaders.at(i);
        fader->update();
        Fader* fader2 = mVolumeFaders.at(i);
        i++;
        x5 = fader2->mValue * x5;
    } while (i < 4);
    mSoundPlayer->setVolume(x5);
}

void nw::snd::SoundPlayer::setVolume(f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    mVolume = volume;
}

void SoundGroupMgr::update()
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SoundGroup* soundGroup = (SoundGroup*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = field<s32>(soundGroup, offset + 0x4);
        s32 v2 = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)soundGroup != (u32)v2) {
            SoundGroup* soundGroup2 = soundGroup;
            if (!soundGroup->hasSounds()) {
                soundGroup2->reset();
                ((sead::ListNode*)((u8*)soundGroup + mUsed.mOffset))->erase();
                mUsed.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)soundGroup + mFree.mOffset));
                mFree.mCount++;
            } else {
                soundGroup2->update();
            }
            soundGroup = (SoundGroup*)(v - offset);
            v = field<s32>(v, 0x4);
        }
    }
    mNewSounds->mList.clear();
}

void SoundStartQueue::startAll()
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        while ((u32)(s32)sndObj != (u32)(s32)((u8*)this + -soundsOffset)) {
            sndObj->startIfReady();
            sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
        }
    }
    ((sead::ListImpl*)this)->clear();
}

void sead::ListImpl::clear()
{
    sead::ListNode* next = mStartEnd.mNext;
    while ((s32)next != (s32)this) {
        sead::ListNode* listNode = next;
        next = next->mNext;
        listNode->mNext = NULL;
        listNode->mPrev = NULL;
    }
    mStartEnd.mNext = &mStartEnd;
    mCount = 0;
    mStartEnd.mPrev = &mStartEnd;
}

// Called by the player before it updates its sounds.
void SoundMgr::update()
{
    if (unk83 != 0) {
        updateStageBgm(false);
        unk83 = 0;
    }
    mBgmMgr->updateVolume();
    mEnvSoundMgr->update();
    mStartQueue->startAll();
    mGroupMgr->update();
    m3DMgr->update();
}

bool SoundMgr::isWaitingForEventBgm()
{
    bool waitsForEventBgm = mWaitsForEventBgm;
    if (waitsForEventBgm) {
        StageMgr* sStageMgr2 = sStageMgr;
        waitsForEventBgm = false;
        switch (sStageMgr2->mLocation.mCourse) {
        case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
            waitsForEventBgm = playsDarkWorldIntro(&sStageMgr2->mLocation);
            if (waitsForEventBgm) return waitsForEventBgm;
            break;
        case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
            break;
        }
        mWaitsForEventBgm = false;
    }
    return waitsForEventBgm;
}

bool SoundMgr::isBgmInterrupted()
{
    return mBgmMgr->isInterrupted();
}

bool SoundGroup::hasSounds()
{
    s32 count = mSounds.mCount;
    if (count != 0) count = 1;
    return count;
}

s32 nw::snd::internal::BasicSound::getRemainingPauseFadeFrames()
{
    s32 frames = mPauseFadeVolume.mFrames;
    s32 counter = mPauseFadeVolume.mCounter;
    return counter >= frames ? 0 : frames - counter;
}

// The operation is 0 for the product, 1 for the sum, 2 for the least and 3 for the greatest value.
f32 VolumeNode::getValue(s32 operation)
{
    f32 value;
    if (operation != 0) {
        value = 0.0f;
        if (operation == 1) goto LD;
    } else {
        value = 1.0f;
        if (operation == 0) goto LD;
    }
    if (operation == 2) {
        value = 3.40282347e38f;
    } else if (operation == 3) {
        value = -3.40282347e38f;
    }
LD:;
    VolumeNode* parent = mParent;
    if (parent && parent->mKind == 1) {
        f32 x = value;
        value = parent->getValue(operation);
        if (operation == 0) {
            value = x * value;
        } else if (operation == 1) {
            value = x + value;
        } else {
            if (operation == 2) {
                if (!(x < value)) goto L29;
            } else if (operation == 3 && !(x > value)) {
                goto L29;
            }
            value = x;
        }
    }
L29:;
    if (mChildren.mCount != 0) {
        sead::ListNode* next = mChildren.mStartEnd.mNext;
        s32 childrenOffset = mChildrenOffset;
        for (;;) {
            VolumeNode* volumeNode = (VolumeNode*)((u8*)next + -childrenOffset);
            if ((u32)(s32)volumeNode == (u32)(s32)((u8*)this + -mChildrenOffset + 0x20)) break;
            if (volumeNode->mKind == 2) {
                f32 x2 = value;
                value = volumeNode->getValue(operation);
                if (operation == 0) {
                    value = x2 * value;
                } else if (operation == 1) {
                    value = x2 + value;
                } else {
                    if (operation == 2) {
                        if (!(x2 < value)) goto L49;
                    } else if (operation == 3 && !(x2 > value)) {
                        goto L49;
                    }
                    value = x2;
                }
            }
        L49:;
            next = (sead::ListNode*)field<s32>(volumeNode, childrenOffset + 0x4);
        }
    }
    f32 value8 = mValue;
    if (operation == 0) {
        value *= value8;
    } else if (operation == 1) {
        value += value8;
    } else {
        if (operation == 2) {
            if (value < value8) return value;
        } else if (operation != 3 || value > value8) {
            return value;
        }
        value = value8;
    }
    return value;
}

nw::snd::SoundPlayer* SoundMgr::getSoundPlayer(s32 index)
{
    GameAudioPlayer* player = mPlayer;
    if ((u32)index >= player->nw::snd::SoundArchivePlayer::mSoundPlayerCount) return NULL;
    return ((nw::snd::SoundArchivePlayer&)*player).getSoundPlayer(index + 0x4000000);
}
