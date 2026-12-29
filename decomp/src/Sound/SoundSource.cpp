#include "Sound/SoundSource.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/Audio3DActorCtr.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/NewSoundListIsPlaying.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/Sound3DActor.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundSourceDestructor.hpp"
#include "Sound/StartInfo.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F59B0[];
extern u8 data_006F59F8[];
extern u8 data_006F5A1C[];

SoundSource::SoundSource()
    : unk4(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    field<s32>(this, 0x4) = (s32)data_006CE0A4;
    void* p2 = operator new(0x88);
    if (p2) {
        new ((u8*)p2 + 0x4) nw::snd::Sound3DActor();
        field<s32>(p2, 0x5C) = (s32)data_006F5A1C;
        field<s32>(p2, 0x4) = (s32)data_006F59F8;
        field<s32>(p2, 0x0) = (s32)data_006F59B0;
    }
    mSoundActor = (sead::Audio3DActorCtr*)p2;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    mSounds.mCount = 0;
    mSounds.mStartEnd.mNext = &mSounds.mStartEnd;
    mSounds.mStartEnd.mPrev = &mSounds.mStartEnd;
    mActorId = 0;
    mNum = -1;
    mMainSend = 0.0f;
    mFxSend = 0.0f;
    mIsPaused = false;
    unk49 = 1;
    unk4A = 1;
    mIsSEBlocked = false;
    unk4C = 0;
    mIsUsed = false;
    mSoundsOffset = 0;
}

SndObj* SoundSource::func_00199C7C(s32 a1, SoundHandle* a2, s32 a3, s32 a4)
{
    SndObj* sndObj3;
    bool v11;
    u8 v = unk4A;
    unk4C = 1;
    if (v != 0 && a1 != -1 && unk49 != 0) {
        if (mIsSEBlocked) {
            s32 v2 = sSoundMgr->getPlayerId(a1) + (s32)(s32)0xFBFFFFFB;
            if (v2 != 0 && v2 != 1 && v2 != 2) return NULL;
        }
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = NULL;
        s32 v3 = (s32)sndObj;
        SndObj* sndObj2 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v4 = (s32)((u8*)this + -soundsOffset + 0x28);
        if ((u32)(s32)sndObj2 != (u32)v4) {
            do {
                bool v5 = sndObj2->isPlaying(a1);
                s32 v6 = (s32)((u8*)sndObj2 + soundsOffset);
                if (v5) sndObj = sndObj2;
                sndObj2 = (SndObj*)(field<s32>(v6, 0x4) - soundsOffset);
            } while ((u32)(s32)sndObj2 != (u32)v4);
            if (sndObj) goto L43;
        }
        sndObj3 = sSoundMgr->allocateSndObj();
        sndObj = sndObj3;
        if (!sndObj) return sndObj3;
        for (;;) {
            s32 v8 = (s32)((u8*)sndObj + mSoundsOffset);
            if (field<s32>(v8, 0x4) == 0 && field<s32>(v8, 0x0) == 0) break;
            sSoundMgr->freeSndObj(sndObj);
            sndObj = sSoundMgr->allocateSndObj();
            if (!sndObj) return NULL;
        }
        v3 = 1;
    L43:;
        if (a2) a2->set(sndObj);
        sead::Audio3DActorCtr* soundActor = mSoundActor;
        if (a3 == 0) {
            v11 = sndObj->hold(soundActor ? (nw::snd::SoundStartable*)&soundActor->mActor : NULL, a1);
        } else {
            v11 = sndObj->holdWithHandle(soundActor ? (nw::snd::SoundStartable*)&soundActor->mActor : NULL, a1, (nw::snd::SoundHandle*)a3);
        }
        s32 v14 = v11;
        if (a4 != 0) {
            s32 v15 = (u8)field<s32>(sndObj, 0x30);
            s32 v16 = v15;
            if ((u32)v16 > 0x15) {
                v15 = 0x15;
            } else if (v16 > 0x15) {
                field<s32>(a4, 0x0) = 0x15;
                goto L69;
            }
            field<s32>(a4, 0x0) = v15;
        }
    L69:;
        if (v14 == 0) {
            if (v3 != 0) sSoundMgr->freeSndObj(sndObj);
            if (!a2) return NULL;
            a2->detach();
            return NULL;
        }
        if (v3 != 0) {
            mSounds.mStartEnd.insertFront((sead::ListNode*)((u8*)sndObj + mSoundsOffset));
            mSounds.mCount++;
            bool v21 = sSoundMgr->hasSoundFlag(a1, 0x40000000);
            if (!v21) {
                sndObj->setMainSend(mMainSend);
                sndObj->setFxSendB(0, mFxSend);
            }
        }
        sndObj3 = sndObj;
        sndObj->mSource = this;
        return sndObj3;
    }
    return NULL;
}

sead::Vector3f* SoundSource::getPosition()
{
    return &mSoundActor->mActor.mPosition;
}

sead::Vector3f* SoundSource::getVelocity()
{
    return &mSoundActor->mActor.mVelocity;
}

void SoundSource::setMainSend(f32 send)
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
        while ((u32)(s32)sndObj != (u32)v) {
            if (!sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 0x40000000)) sndObj->setMainSend(send);
            sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
        }
    }
    mMainSend = send;
}

SndObj* SoundSource::play(const sead::SafeString& name)
{
    return func_0019A020(name, 0, NULL);
}

SndObj* SoundSource::func_0019A020(const sead::SafeString& a1, s32 a2, s32* a3)
{
    bool v4;
    SndObj* sndObj = sSoundMgr->allocateSndObj();
    SndObj* sndObj2 = sndObj;
    if (sndObj2) {
        for (;;) {
            s32 v2 = (s32)((u8*)sndObj2 + mSoundsOffset);
            if (field<s32>(v2, 0x4) == 0 && field<s32>(v2, 0x0) == 0) break;
            sSoundMgr->freeSndObj(sndObj2);
            sndObj2 = sSoundMgr->allocateSndObj();
            if (sndObj2) continue;
            return NULL;
        }
        s32 soundId = sSoundMgr->getSoundId(a1);
        if (soundId != -1) {
            SndObj* sndObj3 = sndObj2;
            if (unk49 != 0) {
                if (mIsSEBlocked) {
                    s32 v3 = sSoundMgr->getPlayerId(soundId) + (s32)(s32)0xFBFFFFFB;
                    if (v3 != 0 && v3 != 1 && v3 != 2) {
                        if (!sndObj3) goto L35;
                        goto L35;
                    }
                }
                sead::Audio3DActorCtr* soundActor = mSoundActor;
                if (a2 == 0) {
                    v4 = sndObj2->prepare(soundActor ? (nw::snd::SoundStartable*)&soundActor->mActor : NULL, a1);
                } else {
                    v4 = sndObj2->prepareWithHandle(soundActor ? (nw::snd::SoundStartable*)&soundActor->mActor : NULL, a1, (nw::snd::SoundHandle*)a2);
                }
                s32 v7 = v4;
                if (a3) {
                    s32 v8 = (u8)field<s32>(sndObj2, 0x30);
                    s32 v9 = v8;
                    if ((u32)v9 > 0x15) {
                        v8 = 0x15;
                    } else if (v9 > 0x15) {
                        *a3 = 0x15;
                        goto L60;
                    }
                    *a3 = v8;
                }
            L60:;
                if (v7 == 0) {
                    sSoundMgr->freeSndObj(sndObj2);
                    return NULL;
                }
                mSounds.mStartEnd.insertFront((sead::ListNode*)((u8*)sndObj2 + mSoundsOffset));
                mSounds.mCount++;
                if (mIsPaused) sndObj2->pause(0);
                bool v14 = sSoundMgr->hasSoundFlag(a1, 0x40000000);
                if (!v14) {
                    sndObj2->setMainSend(mMainSend);
                    sndObj2->setFxSendB(0, mFxSend);
                }
                sndObj2->mSource = this;
                return sndObj2;
            }
            if (sndObj3) {
            }
        }
    L35:;
        sSoundMgr->freeSndObj(sndObj2);
        sndObj = NULL;
    }
    return sndObj;
}

s32 SoundSource::getUserParam()
{
    return mSoundActor->mActor.mUserParam;
}

void SoundSource::setFxSend(f32 send)
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
        while ((u32)(s32)sndObj != (u32)v) {
            if (!sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 0x40000000)) sndObj->setFxSendB(0, send);
            sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
        }
    }
    mFxSend = send;
}

void func_0019A2DC(S_0019A2DC* a0)
{
    S_0019A2DC_14* s_0019A2DC_14 = a0->unk14;
    vcall<void>(s_0019A2DC_14, 0x1C);
}

void SoundSource::removeStoppedSounds()
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = field<s32>(sndObj, soundsOffset + 0x4);
        s32 v2 = (s32)((u8*)this + -soundsOffset + 0x28);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (!sndObj->isActive()) {
                ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                mSounds.mCount--;
            }
            sndObj = (SndObj*)(v - soundsOffset);
            v = field<s32>(v, 0x4);
        }
    }
}

s32 SoundSource::holdSound(nw::snd::SoundHandle* handle, s32 soundId, s32* outKind)
{
    s32 v = (s32)func_00199C7C(soundId, NULL, (s32)handle, (s32)outKind);
    if (v != 0) v = 1;
    return v;
}

void SoundSource::restorePause()
{
    if (!mIsPaused || mSounds.mCount == 0) return;
    s32 soundsOffset = mSoundsOffset;
    SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
    s32 v = (s32)((u8*)this + -mSoundsOffset + 0x28);
    while ((u32)(s32)sndObj != (u32)v) {
        if (!sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 0x4000000)) sndObj->pause(1);
        sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
    }
}

void SoundSource::fadeByLocator(xlink::LocatorSLink* locator)
{
    s32 soundId = locator->mSoundId;
    if (soundId != -1) {
        xlink::ResTriggerSLink* trigger = locator->mTrigger;
        s32 count = mSounds.mCount;
        s32 v = trigger ? trigger->mFadeFrames : 0;
        if (count != 0) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v2 = field<s32>(sndObj, soundsOffset + 0x4);
            s32 v3 = (s32)((u8*)this + -soundsOffset + 0x28);
            while ((u32)(s32)sndObj != (u32)v3) {
                bool v4 = sndObj->isPlaying(soundId);
                if (v4) {
                    sndObj->stop(v);
                    if (v == 0) {
                        ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                        mSounds.mCount--;
                    }
                }
                sndObj = (SndObj*)(v2 - soundsOffset);
                v2 = field<s32>(v2, 0x4);
            }
        }
    }
}

void SoundSource::setPosition(const sead::Vector3f& position)
{
    sead::Audio3DActorCtr* soundActor = mSoundActor;
    soundActor->setPosition((sead::Vector3f*)&position);
}

s32 SoundSource::startSound(nw::snd::SoundHandle* handle, s32 soundId, s32* outKind)
{
    s32 b40[3];
    s32 v;
    const char* p = sSoundMgr->getSoundName(soundId);
    sead::FixedSafeString<64> string(p);
    Actor* actor = sActorMgr->mTable.findById(mActorId);
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    field<u8>(b40, 0x0) = 0;
    if (actor2) {
        v = actor2->resolveSEName(string, (bool*)b40);
        if (v == 0) return v;
    }
    v = (s32)func_0019A020(string, (s32)handle, outKind);
    if (v != 0) {
        if (field<u8>(b40, 0x0) != 0) ((SndObj*)v)->setBaseSound(p);
        v = 1;
    }
    return v;
}

void SoundSource::setPosition(sead::Vector3f* position)
{
    sead::Audio3DActorCtr* soundActor = mSoundActor;
    soundActor->setPosition(position);
}

void SoundSource::stopByLocator(xlink::LocatorSLink* locator)
{
    fadeByLocator(locator);
}

bool SndObj::prepareWithHandle(nw::snd::SoundStartable* startable, const sead::SafeString& name, nw::snd::SoundHandle* handle)
{
    mUsesOtherHandle = true;
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return false;
    return prepare(startable, soundId, handle);
}

void SndObj::applyLowPassFilterFrequency(f32 frequency)
{
    nw::snd::internal::BasicSound* sound = mHandle->mSound;
    if (!sound) return;
    sound->setLowPassFilterFrequency(frequency);
}

void SndObj::setMainSend(f32 send)
{
    mMainSend = send;
    if (mHandle->isAttachedSound()) {
        nw::snd::internal::BasicSound* sound = mHandle->mSound;
        if (sound) sound->setMainSend(send);
    }
}

bool SndObj::hold(nw::snd::SoundStartable* startable, s32 soundId)
{
    return hold(startable, soundId, &mOwnHandle);
}

// Has to be called in every frame, or the sound stops.
bool SndObj::hold(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle)
{
    SoundGroup* soundGroup2;
    s32 v3;
    if (mSoundId != soundId) {
        mIsSoundIdChanged = true;
    } else {
        mIsSoundIdChanged = false;
    }
    s32 baseSoundId = mBaseSoundId;
    nw::snd::SoundHandle* soundHandle = handle;
    mSoundId = soundId;
    if (baseSoundId == -1) mBaseSoundId = soundId;
    if (!soundHandle) soundHandle = &mOwnHandle;
    mStartResult = startable->holdSound(soundHandle, soundId, NULL);
    mHandle = soundHandle;
    if (!mIsStarted) {
        SoundGroup* soundGroup = sSoundMgr->findSoundGroup(soundId);
        if (!soundGroup) {
            s32 soundFlags = sSoundMgr->getSoundFlags(soundId);
            if ((soundFlags & 64) == 0) {
                if ((soundFlags & 32) == 0) goto L31;
                soundGroup2 = sSoundMgr->createSoundGroup(soundId, this);
                if (!soundGroup2) goto L31;
                v3 = 4;
            } else {
                soundGroup2 = sSoundMgr->createSoundGroup(soundId, this);
                if (!soundGroup2) goto L31;
                v3 = 16;
            }
            soundGroup2->addFlag(v3);
        } else {
            soundGroup->add(this);
        }
    L31:;
        mPlayFrames = 0;
        mIsStarted = true;
        mIsHeld = true;
    }
    return mStartResult == 0 ? 1 : 0;
}

void SndObj::pause(s32 fadeFrames)
{
    mHandle->pause(fadeFrames);
    mIsPaused = true;
}

void SndObj::reset()
{
    mSoundId = -1;
    mStopDelay = 0xFFFFFF;
    mBaseSoundId = -1;
    mHandle = &mOwnHandle;
    mSource = NULL;
    s32 i = 0;
    mStartInfo.mEnableFlags = 0;
    mIsStarted = false;
    mIsWaiting = false;
    mIsStartSuspended = false;
    mIsPrepared = false;
    mIsPaused = false;
    mIsGroupHandled = false;
    unk10F = 0;
    mUsesOtherHandle = false;
    mIsSoundIdChanged = false;
    mStartDelay = 0;
    mBaseStartDelay = 0;
    mStopFadeFrames = 0;
    mGroupDelay = 0;
    mVolume = 1.0f;
    mAppliedVolume = 1.0f;
    do {
        (mParamFaders.at(i))->set(0, 0.0f);
        i++;
    } while (i < 5);
    SoundHandle* owner = mOwner;
    if (owner) {
        owner->detach();
        mOwner = NULL;
    }
    mStartable = NULL;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLowPassFilterFrequency = 0.0f;
    mMainSend = 0.0f;
    mFxSendA = 0.0f;
    mFxSendB = 0.0f;
    mTempoRatio = 1.0f;
}

bool SndObj::prepare(nw::snd::SoundStartable* startable, const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) return false;
    return prepare(startable, soundId, &mOwnHandle);
}

void SndObj::setPan(s32 frames, f32 pan)
{
    s32 v = frames;
    mPan = pan;
    bool v2 = mHandle->isAttachedSound();
    if (!v2) return;
    if (v < 0) v = 0;
    (mParamFaders.at(0))->set(v, pan);
}

bool SndObj::prepare(nw::snd::SoundStartable* startable, s32 soundId)
{
    return prepare(startable, soundId, &mOwnHandle);
}

// The sound starts with the next update; what the archive says about it decides whether it goes into a group.
bool SndObj::prepare(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle)
{
    s32 v23;
    nw::snd::SoundHandle* soundHandle = handle;
    if (soundId != -1) {
        s32 baseSoundId = mBaseSoundId;
        mSoundId = soundId;
        if (baseSoundId == -1) mBaseSoundId = soundId;
        if (!soundHandle) soundHandle = &mOwnHandle;
        mHandle = soundHandle;
        s32 soundStartInfo = sSoundMgr->getSoundStartInfo(soundId);
        if ((u8)soundStartInfo != 0) {
            mStartDelay = (u8)soundStartInfo;
            mBaseStartDelay = (u8)soundStartInfo;
        }
        if (!sSoundMgr->isNewSound(soundId)) {
            SoundGroup* soundGroup = sSoundMgr->findSoundGroup(soundId);
            SoundGroup* soundGroup2 = soundGroup;
            if (!soundGroup2) {
                s32 soundFlags = sSoundMgr->getSoundFlags(soundId);
                if ((soundFlags & 32) != 0) {
                    SoundGroup* soundGroup3 = sSoundMgr->createSoundGroup(soundId, this);
                    soundGroup2 = soundGroup3;
                    if (soundGroup2) soundGroup3->addFlag(4);
                }
                if ((soundFlags & 128) != 0) {
                    if (!soundGroup2) {
                        soundGroup2 = sSoundMgr->createSoundGroup(soundId, this);
                        if (!soundGroup2) goto L3F;
                    }
                    soundGroup2->addFlag(8);
                }
            L3F:;
                s32 v8 = (u32)(soundStartInfo & 0x3F00) >> 8;
                if (v8 != 0) {
                    if (!soundGroup2) {
                        soundGroup2 = sSoundMgr->createSoundGroup(soundId, this);
                        if (!soundGroup2) goto L4F;
                    }
                    soundGroup2->addFlag(1);
                    soundGroup2->mOverlapFrames = v8;
                }
            L4F:;
                s32 v12 = (u32)(soundStartInfo & 0x7E0000) >> 0x11;
                if (v12 != 0) {
                    if (!soundGroup2) {
                        soundGroup2 = sSoundMgr->createSoundGroup(soundId, this);
                        if (!soundGroup2) goto L67;
                    }
                    soundGroup2->addFlag(2);
                    soundGroup2->unk2E = v12;
                    goto L63;
                }
                if (soundGroup2) goto L63;
            L67:;
                sSoundMgr->addNewSound(this);
                goto L6A;
            }
            soundGroup->add(this);
        L63:;
            if ((soundGroup2->mFlags & 0xB) != 0) goto L6D;
        }
    L6A:;
        sSoundMgr->addToStartQueue(this);
    L6D:;
        mPlayFrames = 0;
        mVolume = 1.0f;
        mAppliedVolume = 1.0f;
        mIsWaiting = true;
        mIsHeld = false;
        if (mUsesOtherHandle && soundHandle != &mOwnHandle) {
            mStartResult = startable->prepareSound(soundHandle, soundId, NULL);
            mIsPrepared = true;
        }
        mStartable = startable;
        mPitch = 1.0f;
        mPan = 0.0f;
        mSurroundPan = 0.0f;
        mLowPassFilterFrequency = 0.0f;
        mMainSend = 0.0f;
        mFxSendA = 0.0f;
        mFxSendB = 0.0f;
        mTempoRatio = 1.0f;
        if (!mIsPrepared || mStartResult == 0) {
            v23 = 1;
            return v23;
        }
    }
    v23 = 0;
    return v23;
}

void SndObj::resume(s32 fadeFrames)
{
    mHandle->resume(fadeFrames);
    mIsPaused = false;
}

void SndObj::setPitch(f32 pitch)
{
    mPitch = pitch;
    if (!mHandle->isAttachedSound()) return;
    mHandle->setPitch(pitch);
}

bool SndObj::holdWithHandle(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle)
{
    mUsesOtherHandle = true;
    return hold(startable, soundId, handle);
}

void SoundMgr::addToStartQueue(SndObj* sound)
{
    mStartQueue->add(sound);
}

// The merged sound has the same name with _PLAY behind it.
void SoundGroup::addFlag(s32 flag)
{
    if (flag == 16) mFlags = 0;
    mFlags |= flag;
    if (mMergedSoundId == -1 && (flag & 16) != 0) {
        sead::FixedSafeString<64> string;
        string.format("%s_PLAY", sSoundMgr->getSoundName(mSoundId));
        s32 soundId = sSoundMgr->getSoundId(string);
        mMergedSoundId = soundId;
        if (soundId == -1) mFlags = 0;
    }
}

SoundGroup* SoundMgr::findSoundGroup(s32 soundId)
{
    return mGroupMgr->find(soundId);
}

SoundGroup* SoundGroupMgr::find(s32 soundId)
{
    s32 v;
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        v = (s32)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v2 = (s32)((u8*)this + -mUsed.mOffset + 0x24);
        while (v != v2) {
            if (field<s32>(v, 0x28) == soundId) return (SoundGroup*)v;
            v = field<s32>(v, offset + 0x4) - offset;
        }
    }
    v = 0;
    return (SoundGroup*)v;
}

SoundGroup* SoundMgr::createSoundGroup(s32 soundId, SndObj* sound)
{
    return mGroupMgr->create(soundId, sound);
}

s32 nw::snd::SoundStartable::prepareSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo)
{
    return (u8)vcall<s32>(this, 0x8, (s32)handle, soundId, 0, (s32)startInfo);
}

s32 nw::snd::SoundStartable::holdSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo)
{
    nw::snd::internal::BasicSound* sound3;
    s32 v5;
    s32 v2;
    nw::snd::internal::BasicSound* sound = handle->mSound;
    if (!sound || (s32)sound->mSoundId != (s32)soundId) {
        v2 = (u8)vcall<s32>(this, 0x8, (s32)handle, soundId, 1, (s32)startInfo);
        if (v2 != 0) return v2;
        nw::snd::internal::BasicSound* sound2 = handle->mSound;
        if (sound2) sound2->start();
        handle->mSound->setAutoStopCounter(1);
        if (!startInfo || (s32)(startInfo->mEnableFlags & 128) == 0) goto L34;
        sound3 = handle->mSound;
        v5 = field<s32>(startInfo, 0x40);
        if (!sound3) goto L34;
    } else {
        sound->setAutoStopCounter(1);
        if (!startInfo || (s32)(startInfo->mEnableFlags & 128) == 0) goto L34;
        sound3 = handle->mSound;
        v5 = field<s32>(startInfo, 0x40);
        if (!sound3) goto L34;
    }
    sound3->stop(v5);
L34:;
    v2 = 0;
    return v2;
}

void SoundGroupMgr::addNewSound(SndObj* sound)
{
    mNewSounds->pushFront(sound);
}

s32 SoundSource::vf10()
{
    return 0;
}

s32 SoundSource::vf0C()
{
    return 0;
}

void SoundMgr::addNewSound(SndObj* sound)
{
    mGroupMgr->addNewSound(sound);
}

s32 func_005699DC(nw::snd::MemorySoundArchive* a0, s32 a1, s32 a2, S_005699DC* a3)
{
    s32 v3;
    s32 v4;
    s32 v2 = a0->mFileReader->readSoundUserParam(a1, a2, (u32*)a3);
    nw::snd::SoundArchiveParametersHook* parametersHook = a0->mParametersHook;
    if (!parametersHook) {
        v3 = v2;
    } else {
        if (!parametersHook->mIsEnabled) {
            v4 = 0;
        } else {
            v4 = vcall<s32>(parametersHook, 0x40, a1, a2, (s32)a3);
        }
        v3 = v4 | v2;
    }
    return v3;
}

bool SoundGroupMgr::isNewSound(s32 soundId)
{
    return mNewSounds->isPlaying(soundId);
}

const char* SoundMgr::getSoundName(s32 soundId)
{
    return mPlayer->mDataMgr->getArchive()->getItemLabel(soundId);
}

s32 SoundMgr::getSoundFlags(s32 soundId)
{
    return mPlayer->mDataMgr->getArchive()->getSoundUserParam(soundId);
}

s32 SoundMgr::getSoundStartInfo(s32 soundId)
{
    S_005699DC b10;
    b10.unk0 = 0;
    func_005699DC((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive(), soundId, 1, &b10);
    return b10.unk0;
}

bool SoundMgr::hasSoundFlag(const sead::SafeString& name, s32 flag)
{
    const char* p = name.cstr();
    s32 v = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
    s32 v2 = mPlayer->mDataMgr->getArchive()->getSoundUserParam(v) & flag;
    if (v2 != 0) v2 = 1;
    return v2;
}

bool SoundMgr::hasSoundFlag(s32 soundId, s32 flag)
{
    s32 v = mPlayer->mDataMgr->getArchive()->getSoundUserParam(soundId) & flag;
    if (v != 0) v = 1;
    return v;
}

bool SoundMgr::isNewSound(s32 soundId)
{
    return mGroupMgr->isNewSound(soundId);
}
