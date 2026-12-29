#include "Sound/SoundLink.hpp"

#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_007A912C.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectCallback.hpp"
#include "Effect/ErrorMgrClear.hpp"
#include "Effect/EventArgELink.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Math/Vector.hpp"
#include "Menu/StringIterator.hpp"
#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern u8 data_006FD198[];
extern u8 data_006FD1A0[];
extern u8 data_006FD2A8[];
extern u8 data_006FD2B0[];
extern s32 sNextEffectEventId;
extern u8 data_007A912C[];

// The kind says where the sound's values come from: 1 the sound, 2 the trigger, 3 both.
void xlink::LocatorSLink::updateKind()
{
    xlink::ResAssetSLink* asset = mAsset;
    xlink::ResTriggerSLink* trigger = mTrigger;
    mSoundId = -1;
    mKind = 0;
    if (!asset) {
        if (trigger) {
            mSoundId = trigger->mSoundId;
            mKind = 2;
        }
    } else {
        mSoundId = asset->mSoundId;
        mKind = !trigger ? 1 : 3;
    }
}

// One of a name's sounds: by chance if they have weights, otherwise the one whose conditions fit best.
xlink::ResAssetSLink* xlink::UserResourceSLink::searchAsset(const char* name, s32 condition0, s32 condition1)
{
    sead::Random random;
    xlink::ResAssetSetSLink* resAssetSetSLink;
    xlink::ResAssetSLink* last;
    xlink::ResAssetSLink* resAssetSLink4;
    s32 low = 0;
    s32 high = mHeader->mSetNum;
    s32 middle = high - 1;
    if (high - 1 >= 0) {
        for (;;) {
            s32 set = (s32)(low + middle + ((u32)(low + middle) >> 0x1F)) >> 1;
            resAssetSetSLink = &mSets[set];
            s32 first = func_0010FBAC(name, resAssetSetSLink->mName);
            if (first < 0) {
                middle = set - 1;
                if (first == 0) break;
            } else {
                if (first <= 0) break;
                low = set + 1;
            }
            if (low > middle) goto L1A;
        }
        s32 bestFit = resAssetSetSLink->mFirstAsset;
        s16 index = resAssetSetSLink->mLastAsset;
        xlink::ResAssetSLink* resAssetSLink2 = NULL;
        s32 v6 = -1;
        xlink::ResAssetSLink* resAssetSLink3 = resAssetSLink2;
        s32 v7 = bestFit;
        if (index >= bestFit) {
            xlink::ResAssetSLink* assets = mAssets;
            do {
                s32 v8 = bestFit * 0x11;
                bestFit++;
                s32 v9 = (s32)((u8*)assets + v8 * 4);
                if (field<u8>(v9, 0x42) != 0) resAssetSLink3 = (xlink::ResAssetSLink*)((u8*)resAssetSLink3 + field<s32>(v9, 0xC));
            } while (bestFit <= index);
            if ((s32)resAssetSLink3 > 0) {
                random.init();
                u32 v12 = random.getU32((s32)resAssetSLink3);
                s16 lastAsset2 = resAssetSetSLink->mLastAsset;
                s32 firstAsset2 = resAssetSetSLink->mFirstAsset;
                s32 v13 = 0;
                if (firstAsset2 > lastAsset2) return resAssetSLink2;
                xlink::ResAssetSLink* assets2 = mAssets;
                for (;;) {
                    resAssetSLink4 = &assets2[firstAsset2];
                    v13 += resAssetSLink4->mCondition0;
                    if ((s32)v12 <= v13) break;
                    firstAsset2++;
                    if (firstAsset2 > lastAsset2) return resAssetSLink2;
                }
                resAssetSLink2 = resAssetSLink4;
                return resAssetSLink2;
            }
        }
        if (index >= v7) {
            xlink::ResAssetSLink* assets3 = mAssets;
            do {
                last = &assets3[v7];
                s32 condition02 = last->mCondition0;
                if (condition02 == condition0 && last->mCondition1 == condition1) return last;
                s32 v14 = 0;
                if (condition02 == 0xFFFF) {
                    s32 condition12 = last->mCondition1;
                    if (condition12 == 0xFFFF) {
                        v14 = 1;
                        goto L64;
                    }
                    if (condition12 != condition1) goto L64;
                } else {
                    if (last->mCondition1 != 0xFFFF) goto L67;
                    if (condition02 != condition0) goto L64;
                }
                v14 = 0xA;
            L64:;
                if (v6 < v14) {
                    v6 = v14;
                    resAssetSLink2 = last;
                }
            L67:;
                v7++;
            } while (index >= v7);
        }
        return resAssetSLink2;
    }
L1A:;
    last = NULL;
    return last;
}

s32 _get_lc_numeric(s32 unused, const char* locale)
{
    if (!locale || *locale == 0 || func_0010FBAC((const char*)data_006FD2A8, locale) == 0) return (s32)data_006FD2B0;
    return 0;
}

void* memcpy(void* dst, void* src, u32 size)
{
    s32 r3;
    s32 v = (s32)size - 32;
    if ((u32)(v + 32) >= 32) {
        r3 = field<s32>(src, 0x0);
        s32 v2 = field<s32>(src, 0x4);
        s32 v3 = field<s32>(src, 0x8);
        s32 v4 = field<s32>(src, 0xC);
        s32 v6 = field<s32>(src, 0x10);
        s32 v7 = field<s32>(src, 0x14);
        s32 v8 = field<s32>(src, 0x18);
        s32 v5 = field<s32>(src, 0x1C);
        src = (u8*)src + 0x20;
        for (;;) {
            field<s32>(dst, 0x0) = r3;
            field<s32>(dst, 0x4) = v2;
            field<s32>(dst, 0x8) = v3;
            field<s32>(dst, 0xC) = v4;
            v -= 32;
            field<s32>(dst, 0x10) = v6;
            field<s32>(dst, 0x14) = v7;
            field<s32>(dst, 0x18) = v8;
            field<s32>(dst, 0x1C) = v5;
            dst = (u8*)dst + 0x20;
            if ((u32)(v + 32) < 32) break;
            r3 = field<s32>(src, 0x0);
            v2 = field<s32>(src, 0x4);
            v3 = field<s32>(src, 0x8);
            v4 = field<s32>(src, 0xC);
            v6 = field<s32>(src, 0x10);
            v7 = field<s32>(src, 0x14);
            v8 = field<s32>(src, 0x18);
            v5 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
        }
    }
    s32 v9 = (u32)v >> 4 & 1;
    s32 v10 = v << 0x1C;
    if (v9 != 0) {
        r3 = field<s32>(src, 0x0);
        s32 v13 = field<s32>(src, 0x4);
        s32 v11 = field<s32>(src, 0x8);
        s32 v12 = field<s32>(src, 0xC);
        src = (u8*)src + 0x10;
        field<s32>(dst, 0x0) = r3;
        field<s32>(dst, 0x4) = v13;
        field<s32>(dst, 0x8) = v11;
        field<s32>(dst, 0xC) = v12;
        dst = (u8*)dst + 0x10;
    }
    if (v10 < 0) {
        r3 = field<s32>(src, 0x0);
        s32 v14 = field<s32>(src, 0x4);
        src = (u8*)src + 0x8;
        field<s32>(dst, 0x0) = r3;
        field<s32>(dst, 0x4) = v14;
        dst = (u8*)dst + 0x8;
    }
    s32 v15 = (u32)v >> 2 & 1;
    s32 v16 = v << 0x1E;
    if (v15 != 0) {
        r3 = field<s32>(src, 0x0);
        src = (u8*)src + 0x4;
        field<s32>(dst, 0x0) = r3;
        dst = (u8*)dst + 0x4;
    }
    if (v16 == 0) return dst;
    s32 v18 = v << 0x1F;
    s32 v17 = (u32)v >> 1 & 1;
    s32 v19 = v18;
    if (v17 != 0) {
        r3 = field<u16>(src, 0x0);
        src = (u8*)src + 0x2;
    }
    if (v19 < 0) v18 = field<u8>(src, 0x0);
    if (v17 != 0) {
        field<u16>(dst, 0x0) = r3;
        dst = (u8*)dst + 0x2;
    }
    if (v19 < 0) {
        field<u8>(dst, 0x0) = v18;
        dst = (u8*)dst + 0x1;
    }
    return dst;
}

void SndObj::stop(s32 fadeFrames)
{
    if (mIsWaiting) mIsWaiting = false;
    mStopFadeFrames = 0;
    mStopDelay = 0xFFFFFF;
    mHandle->stop(fadeFrames);
}

void nw::snd::SoundHandle::stop(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->stop(fadeFrames);
}

void xlink::UserInstanceELink::emit(xlink::HandleELink* out, xlink::UserInstanceELink* user, xlink::LocatorELink* locator, s32 condition0, s32 condition1, s32 condition2)
{
    s32 r6;
    xlink::EventELink* newEvent;
    xlink::HandleELink* out_ = out;
    xlink::ResAssetSetELink* set = locator->mSet;
    xlink::EventELink* event = NULL;
    if (!set) {
        out_->mEvent = event;
        out->mId = r6;
    } else {
        xlink::ResAssetELink* resAssetELink = user->mResource->mResource->searchAsset(set, condition0, condition1, condition2);
        locator->mAsset = resAssetELink;
        if (!resAssetELink) {
            out = (xlink::HandleELink*)locator->mSet->mHasLoop;
            if (!out) goto L3A;
        }
        newEvent = user->mSystem->allocEvent();
        if (!newEvent) {
            user->mSystem->addError(1, NULL, "set System::constructor's arg");
        } else {
            newEvent->init(user, locator, user->mSystem, sNextEffectEventId);
            user->mEvents.mStartEnd.insertFront((sead::ListNode*)((u8*)newEvent + user->mEvents.mOffset));
            event = newEvent;
            user->mEvents.mCount++;
            r6 = sNextEffectEventId;
            out = (xlink::HandleELink*)(r6 + 1);
            sNextEffectEventId = (s32)out;
            if (r6 + 1 == 0) {
                out = (xlink::HandleELink*)1;
                sNextEffectEventId = (s32)out;
            }
        }
    L3A:;
        out_->mEvent = event;
        out_->mId = r6;
    }
}

void xlink::EventSLink::init(xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator, xlink::SystemSLink* system, s32 id)
{
    mUser = user;
    memcpy(&mLocator, locator, 0x11);
    mId = id;
    mLowPassFilter = 0.0f;
    mIsHeld = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mDelay = 0;
    unk40 = 0;
    mVolume = mLocator.calcVolume(NULL);
    mPitch = mLocator.calcPitch(NULL);
    mLowPassFilter = mLocator.calcLowPassFilter(NULL);
    mDelay = mLocator.calcDelay(NULL);
    if (mLocator.isHold()) mIsHeld = 1;
    mState = cSoundEventState_Delayed;
}

xlink::EventSLink* xlink::SystemSLink::allocEvent()
{
    xlink::EventSLink* event;
    s32 i = 0;
    s32 eventNum = mEventNum;
    if (eventNum > 0) {
        xlink::EventSLink* events = mEvents;
        for (;;) {
            s32 nextEvent = mNextEvent;
            event = &events[nextEvent];
            mNextEvent = nextEvent + 1;
            if (nextEvent + 1 >= eventNum) mNextEvent = 0;
            if (!event->mUser) break;
            i++;
            if (eventNum <= i) return NULL;
        }
        return event;
    }
    return NULL;
}

xlink::ResAssetSetELink* xlink::UserResourceELink::searchSet(const char* name)
{
    xlink::ResAssetSetELink* set;
    s32 low = 0;
    s32 setNum = mHeader->mSetNum;
    s32 high = setNum - 1;
    if (setNum - 1 >= 0) {
        for (;;) {
            s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
            set = &mSets[middle];
            s32 order = func_0010FBAC(name, set->mName);
            if (order > 0) {
                low = middle + 1;
            } else {
                if (order >= 0) break;
                high = middle - 1;
                if (order == 0) break;
            }
            if (low > high) return NULL;
        }
        return set;
    }
    return NULL;
}

s32 _get_lc_ctype(s32 unused, const char* locale)
{
    if (!locale || *locale == 0 || func_0010FBAC((const char*)data_006FD198, locale) == 0) return (s32)data_006FD1A0;
    return 0;
}

void nw::snd::internal::BasicSound::stop(s32 fadeFrames)
{
    if (fadeFrames == 0 || mPauseState == 2 || (!mStartFlag && !mStartedFlag)) {
        finalize();
        return;
    }
    f32 x = flt(toInt(mFadeVolume.getValue() * (f32)fadeFrames));
    mFadeVolume.mOrigin = mFadeVolume.getValue();
    mFadeVolume.mTarget = 0.0f;
    (f32&)mFadeVolume.mFrames = x;
    mFadeVolume.mCounter = 0;
    mPriority = 0;
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    if (soundPlayer) soundPlayer->sortPriorityList(this);
    onUpdatePlayerPriority();
    mAutoStopFlag = false;
    mPauseState = 0;
    mUnpauseFlag = false;
    mFadeOutFlag = true;
    mMuteState = 0;
}

void xlink::EventELink::init(xlink::UserInstanceELink* user, xlink::LocatorELink* locator, xlink::SystemELink* system, s32 id)
{
    xlink::EventArgELink eventArgELink;
    s32 v2;
    mUser = user;
    xlink::ResAssetSetELink* set = locator->mSet;
    xlink::ResAssetELink* asset = locator->mAsset;
    xlink::ResTriggerELink* trigger = locator->mTrigger;
    xlink::ActionSlotELink* red = locator->mActionSlot;
    mId = id;
    mSet = set;
    mAsset = asset;
    mTrigger = trigger;
    mActionSlot = red;
    f32 blue = sWhite.r;
    f32 green = flt((s32)data_0079DFD0);
    f32 hasEmitterSet = data_0079DFD4;
    mColor[3] = data_0079DFD8;
    mFlags = 0;
    mColor[0] = blue;
    mColor[1] = green;
    mColor[2] = hasEmitterSet;
    xlink::ResAssetELink* asset2 = locator->mAsset;
    if (!asset2) {
        mFlags = 64;
    } else {
        u8 flags = user->mIsClipped;
        s32 v = asset2->mEmitterSetId - 0xFF00 != 0xFF ? 1 : 0;
        if (flags != 0) {
            u8 clipType = asset2->mClipType;
            if (clipType == 0) goto L2E;
            if (clipType == 1) {
                v2 = 4;
                goto L2D;
            }
        }
        if (v == 0) goto L2E;
        createEmitterSet(asset2);
        v2 = mFlags | 128;
    L2D:;
        mFlags = v2;
    L2E:;
        EffectCallback* callback = system->mCallback;
        if (callback) {
            xlink::UserResourceELink* resource = user->mResource->mResource;
            eventArgELink.mParams = (void*)(resource->mParams + (asset2->mIndex * resource->mHeader->mParamNum << 2));
            eventArgELink.mParamNum = resource->mHeader->mParamNum;
            eventArgELink.mAsset = asset2;
            eventArgELink.mUser = user;
            eventArgELink.mEffect = &mEffect;
            eventArgELink.mEvent = this;
            callback->onEvent(&eventArgELink);
        }
    }
}

xlink::EventELink* xlink::SystemELink::allocEvent()
{
    xlink::EventELink* event;
    s32 eventNum = mEventNum;
    s32 i = 0;
    if (eventNum > 0) {
        xlink::EventELink* events = mEvents;
        for (;;) {
            s32 nextEvent = mNextEvent;
            event = &events[nextEvent];
            mNextEvent = nextEvent + 1;
            if (nextEvent + 1 >= eventNum) mNextEvent = 0;
            if (!event->mUser) break;
            i++;
            if (eventNum <= i) return NULL;
        }
        return event;
    }
    return NULL;
}

void xlink::SystemELink::addError(u8 type, xlink::UserResourceNodeELink* user, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (mErrorMgr) {
        sead::FixedSafeString<256> text;
        text.formatV(format, args);
        mErrorMgr->add(type, user, text.cstr());
    }
    va_end(args);
}

// The effect of a set whose conditions fit best.
xlink::ResAssetELink* xlink::UserResourceELink::searchAsset(xlink::ResAssetSetELink* set, s32 condition0, s32 condition1, s32 condition2)
{
    xlink::ResAssetELink* asset;
    xlink::ResAssetELink* best = NULL;
    xlink::ResAssetELink* bestFit = best;
    s32 index = set->mFirstAsset;
    s16 last = set->mLastAsset;
    if (last >= index) {
        xlink::ResAssetELink* assets = mAssets;
        do {
            asset = &assets[index];
            s32 assetCondition0 = asset->mCondition0;
            if (assetCondition0 == condition0 && asset->mCondition1 == condition1 && asset->mCondition2 == condition2) return asset;
            s32 fit = 0;
            if (assetCondition0 == -1) {
                s32 condition12 = asset->mCondition1;
                if (condition12 == -1) {
                    s32 condition22 = asset->mCondition2;
                    if (condition22 == -1) {
                        fit = 1;
                        goto L3F;
                    }
                    if (condition22 != condition2) goto L3F;
                } else {
                    s32 condition23 = asset->mCondition2;
                    if (condition23 != -1) {
                        if (condition12 != condition1 || condition23 != condition2) goto L3F;
                        goto L1F;
                    }
                    if (condition12 != condition1) goto L3F;
                }
            } else {
                s32 condition13 = asset->mCondition1;
                if (condition13 != -1) {
                    if (asset->mCondition2 != -1) goto L42;
                    if (assetCondition0 != condition0 || condition13 != condition1) goto L3F;
                    goto L1F;
                }
                s32 condition24 = asset->mCondition2;
                if (condition24 != -1) {
                    if (assetCondition0 != condition0 || condition24 != condition2) goto L3F;
                    goto L1F;
                }
                if (assetCondition0 != condition0) goto L3F;
            }
            fit = 2;
            goto L3F;
        L1F:;
            fit = 3;
        L3F:;
            if ((s32)bestFit < fit) {
                bestFit = (xlink::ResAssetELink*)fit;
                best = asset;
            }
        L42:;
            index++;
        } while (last >= index);
    }
    asset = best;
    return asset;
}

f32 xlink::LocatorSLink::calcLowPassFilter(sead::Random* random)
{
    f32 minLowPassFilter5;
    sead::Random* random2 = random;
    u8 kind = mKind;
    if (!random2) random2 = &sLocatorRandom;
    f32 lowPassFilter = 0.0f;
    if (kind == 1) {
        xlink::ResAssetSLink* asset = mAsset;
        f32 maxLowPassFilter = asset->mMaxLowPassFilter;
        if (maxLowPassFilter != 0.0f) {
            f32 minLowPassFilter2 = asset->mMinLowPassFilter;
            return random2->getF32() * (maxLowPassFilter - minLowPassFilter2) + minLowPassFilter2;
        }
        lowPassFilter = asset->mMinLowPassFilter;
    } else if (kind == 2) {
        xlink::ResTriggerSLink* trigger = mTrigger;
        f32 maxLowPassFilter2 = trigger->mMaxLowPassFilter;
        if (maxLowPassFilter2 != 0.0f) {
            f32 minLowPassFilter3 = trigger->mMinLowPassFilter;
            return random2->getF32() * (maxLowPassFilter2 - minLowPassFilter3) + minLowPassFilter3;
        }
        lowPassFilter = trigger->mMinLowPassFilter;
    } else if (kind == 3) {
        xlink::ResAssetSLink* asset2 = mAsset;
        f32 maxLowPassFilter3 = asset2->mMaxLowPassFilter;
        f32 minLowPassFilter4 = asset2->mMinLowPassFilter;
        if (maxLowPassFilter3 != 0.0f) minLowPassFilter4 = random2->getF32() * (maxLowPassFilter3 - minLowPassFilter4) + minLowPassFilter4;
        xlink::ResTriggerSLink* trigger2 = mTrigger;
        f32 maxLowPassFilter4 = trigger2->mMaxLowPassFilter;
        if (maxLowPassFilter4 == 0.0f) {
            minLowPassFilter5 = trigger2->mMinLowPassFilter;
        } else {
            f32 minLowPassFilter6 = trigger2->mMinLowPassFilter;
            minLowPassFilter5 = random2->getF32() * (maxLowPassFilter4 - minLowPassFilter6) + minLowPassFilter6;
        }
        lowPassFilter = minLowPassFilter5 + minLowPassFilter4;
    }
    return lowPassFilter;
}

f32 xlink::LocatorSLink::calcPitch(sead::Random* random)
{
    f32 minPitch5;
    sead::Random* random2 = random;
    u8 kind = mKind;
    if (!random2) random2 = &sLocatorRandom;
    f32 pitch = 1.0f;
    if (kind == 1) {
        xlink::ResAssetSLink* asset = mAsset;
        f32 maxPitch = asset->mMaxPitch;
        if (maxPitch != 0.0f) {
            f32 minPitch2 = asset->mMinPitch;
            return random2->getF32() * (maxPitch - minPitch2) + minPitch2;
        }
        pitch = asset->mMinPitch;
    } else if (kind == 2) {
        xlink::ResTriggerSLink* trigger = mTrigger;
        f32 maxPitch2 = trigger->mMaxPitch;
        if (maxPitch2 != 0.0f) {
            f32 minPitch3 = trigger->mMinPitch;
            return random2->getF32() * (maxPitch2 - minPitch3) + minPitch3;
        }
        pitch = trigger->mMinPitch;
    } else if (kind == 3) {
        xlink::ResAssetSLink* asset2 = mAsset;
        f32 maxPitch3 = asset2->mMaxPitch;
        f32 minPitch4 = asset2->mMinPitch;
        if (maxPitch3 != 0.0f) minPitch4 = random2->getF32() * (maxPitch3 - minPitch4) + minPitch4;
        xlink::ResTriggerSLink* trigger2 = mTrigger;
        f32 maxPitch4 = trigger2->mMaxPitch;
        if (maxPitch4 == 0.0f) {
            minPitch5 = trigger2->mMinPitch;
        } else {
            f32 minPitch6 = trigger2->mMinPitch;
            minPitch5 = random2->getF32() * (maxPitch4 - minPitch6) + minPitch6;
        }
        pitch = minPitch5 * minPitch4;
    }
    return pitch;
}

f32 xlink::LocatorSLink::calcVolume(sead::Random* random)
{
    f32 minVolume5;
    sead::Random* random2 = random;
    u8 kind = mKind;
    if (!random2) random2 = &sLocatorRandom;
    f32 volume = 1.0f;
    if (kind == 1) {
        xlink::ResAssetSLink* asset = mAsset;
        f32 maxVolume = asset->mMaxVolume;
        if (maxVolume != 0.0f) {
            f32 minVolume2 = asset->mMinVolume;
            return random2->getF32() * (maxVolume - minVolume2) + minVolume2;
        }
        volume = asset->mMinVolume;
    } else if (kind == 2) {
        xlink::ResTriggerSLink* trigger = mTrigger;
        f32 maxVolume2 = trigger->mMaxVolume;
        if (maxVolume2 != 0.0f) {
            f32 minVolume3 = trigger->mMinVolume;
            return random2->getF32() * (maxVolume2 - minVolume3) + minVolume3;
        }
        volume = trigger->mMinVolume;
    } else if (kind == 3) {
        xlink::ResAssetSLink* asset2 = mAsset;
        f32 maxVolume3 = asset2->mMaxVolume;
        f32 minVolume4 = asset2->mMinVolume;
        if (maxVolume3 != 0.0f) minVolume4 = random2->getF32() * (maxVolume3 - minVolume4) + minVolume4;
        xlink::ResTriggerSLink* trigger2 = mTrigger;
        f32 maxVolume4 = trigger2->mMaxVolume;
        if (maxVolume4 == 0.0f) {
            minVolume5 = trigger2->mMinVolume;
        } else {
            f32 minVolume6 = trigger2->mMinVolume;
            minVolume5 = random2->getF32() * (maxVolume4 - minVolume6) + minVolume6;
        }
        volume = minVolume5 * minVolume4;
    }
    return volume;
}

// A held sound stops as soon as nobody asks for it any more.
bool xlink::LocatorSLink::isHold()
{
    u8 kind = mKind;
    if (kind != 1) return kind == 2 || kind == 3 ? (s32)((u32)(mTrigger->mFlags & 8) >> 3) : 0;
    s32 isHold = mAsset->mIsHold;
    if (isHold != 0) isHold = 1;
    return isHold;
}

s32 xlink::LocatorSLink::calcDelay(sead::Random* random)
{
    s32 minDelay4;
    s32 minDelay6;
    sead::Random* random2 = random;
    u8 kind = mKind;
    if (!random2) random2 = &sLocatorRandom;
    s32 delay = 0;
    if (kind == 1) {
        xlink::ResAssetSLink* asset = mAsset;
        s16 maxDelay = asset->mMaxDelay;
        if (maxDelay != 0) {
            s16 minDelay2 = asset->mMinDelay;
            return random2->getU32(maxDelay - minDelay2) + minDelay2;
        }
        delay = asset->mMinDelay;
    } else if (kind == 2) {
        xlink::ResTriggerSLink* trigger = mTrigger;
        s16 maxDelay2 = trigger->mMaxDelay;
        if (maxDelay2 != 0) {
            s16 minDelay3 = trigger->mMinDelay;
            return random2->getU32(maxDelay2 - minDelay3) + minDelay3;
        }
        delay = trigger->mMinDelay;
    } else if (kind == 3) {
        xlink::ResAssetSLink* asset2 = mAsset;
        s16 maxDelay3 = asset2->mMaxDelay;
        if (maxDelay3 == 0) {
            minDelay4 = asset2->mMinDelay;
        } else {
            s16 minDelay5 = asset2->mMinDelay;
            minDelay4 = random2->getU32(maxDelay3 - minDelay5) + minDelay5;
        }
        xlink::ResTriggerSLink* trigger2 = mTrigger;
        s16 maxDelay4 = trigger2->mMaxDelay;
        if (maxDelay4 == 0) {
            minDelay6 = trigger2->mMinDelay;
        } else {
            s16 minDelay7 = trigger2->mMinDelay;
            minDelay6 = random2->getU32(maxDelay4 - minDelay7) + minDelay7;
        }
        delay = minDelay6 + minDelay4;
        if (delay < 0) delay = 0;
    }
    return delay;
}

void nn::math::MTX34Copy(sead::Matrix34f* out, sead::Matrix34f* in)
{
    if (in == out) return;
    f32 m = in->m[0][1];
    f32 m2 = in->m[0][2];
    f32 m3 = in->m[0][3];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m6 = in->m[2][2];
    f32 m7 = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[0][3] = m3;
    out->m[1][0] = m4;
    out->m[1][1] = m5;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m6;
    out->m[2][3] = m7;
}

// The C library's data for the locale.
S_007A912C* __rt_locale()
{
    return (S_007A912C*)data_007A912C;
}

s32 sead::BufferedSafeString::formatV(const char* format, va_list args)
{
    const char* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    s32 v = vsnprintf((char*)stringTop, bufferSize, format, args);
    if (v < 0 || v >= bufferSize) {
        v = bufferSize - 1;
        ((char*)stringTop)[bufferSize - 1] = 0;
    }
    return v;
}

u32 sead::Random::getU32()
{
    u32 x = mX;
    u32 y = mY;
    u32 w = mW;
    u32 z = mZ;
    s32 v = x ^ x << 0xB;
    s32 v2 = v ^ (u32)v >> 8 ^ (w ^ w >> 0x13);
    mW = v2;
    mZ = w;
    mY = z;
    mX = y;
    return v2;
}

void xlink::EventELink::createEmitterSet(xlink::ResAssetELink* asset)
{
    sead::Matrix34f matrix;
    xlink::EventArgELink args;
    f32 x;
    xlink::UserInstanceELink* user = mUser;
    xlink::SystemELink* system = user->mSystem;
    nw::eft::System* effectSystem = system->mEffectSystem;
    EffectCallback* callback = system->mCallback;
    if (callback) {
        xlink::UserResourceELink* resource = user->mResource->mResource;
        args.mParams = (void*)(resource->mParams + (asset->mIndex * resource->mHeader->mParamNum << 2));
        args.mParamNum = resource->mHeader->mParamNum;
        args.mAsset = asset;
        args.mUser = mUser;
        args.mEffect = NULL;
        args.mEvent = this;
        bool v = callback->preCreate(&args);
        if (v) return;
    }
    u8 groupId = asset->mGroupId;
    if (groupId == 0xFF) groupId = mUser->mGroupId;
    u16 emitterSetId = asset->mEmitterSetId;
    u16 resourceId = asset->mResourceId;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&matrix, &sIdentityMtx34);
    matrix.m[0][3] = sead::Vector3f::zero.x;
    matrix.m[1][3] = sead::Vector3f::zero.y;
    matrix.m[2][3] = sead::Vector3f::zero.z;
    effectSystem->createEmitterSetID(&mEffect, &matrix, emitterSetId, resourceId, groupId, -1);
    s32 flags = mFlags;
    mFlags = (asset->mIsFollow == 0 ? flags & ~1 : flags | 1) | 0x30;
    if (callback) {
        args.mEffect = &mEffect;
        callback->postCreate(&args);
    }
}

// Adds an error unless it is there already; there is room for six.
void xlink::ErrorMgr::add(u8 type, xlink::UserResourceNodeELink* user, const char* message)
{
    s32 index;
    s32 error2;
    s32 ignoredErrors = user->mIgnoredErrors;
    if ((ignoredErrors & lsl(1, type)) == 0) {
        for (s32 i = 0; i < 6; i++) {
            s32 error = (s32)((u8*)this + i * 160);
            u8 errorType = field<u8>(error, 0x0);
            if (errorType != 0) {
                if (!user) {
                    if (errorType == type) {
                        ignoredErrors = func_0010FBAC(((sead::SafeString*)(error + 0x50))->cstr(), message);
                        if (ignoredErrors == 0) return;
                    }
                } else if (errorType == type && func_0010FBAC(((sead::SafeString*)(error + 4))->cstr(), user->mUserName) == 0) {
                    ignoredErrors = func_0010FBAC(((sead::SafeString*)(error + 0x50))->cstr(), message);
                    if (ignoredErrors == 0) return;
                }
            }
        }
        const char* j = NULL;
        for (;;) {
            index = (s32)j * 5;
            error2 = (s32)((u8*)this + index * 32);
            if (field<u8>(error2, 0x0) == 0) break;
            j = &j[1];
            if ((s32)j >= 6) return;
        }
        if (user) j = user->mUserName;
        field<u8>(error2, 0x0) = type;
        if (!user) j = "";
        ((sead::BufferedSafeString*)((u8*)this + index * 32 + 0x4))->copy(j);
        ((sead::BufferedSafeString*)((u8*)this + index * 32 + 0x50))->copy(message);
        field<s32>(error2, 0x9C) = 0;
        ignoredErrors = mCallback;
        if (ignoredErrors != 0) vcall<void>(ignoredErrors, 0x0, error2);
    }
}

f32 nw::snd::internal::MoveValue::getValue()
{
    f32 target = mTarget;
    s32 frames = mFrames;
    s32 counter = mCounter;
    if (counter < frames) {
        f32 origin = mOrigin;
        target = (target - origin) * (f32)counter / (f32)frames + origin;
    }
    return target;
}

void nw::snd::internal::driver::SoundThread::unregisterUpdateCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback)
{
    mUpdateCallbacks.erase(&callback->mPlayerCallbackLink);
}
