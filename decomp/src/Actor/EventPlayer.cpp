#include "Actor/EventPlayerFunctions.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectCallback.hpp"
#include "Effect/EventArgELink.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserInstanceELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Library/RomArchive.hpp"
#include "Library/Sound/BoneELink.hpp"
#include "Library/UnitHeap.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/ActionSlotSLink.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/RuntimeDivide.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void EventPlayer::playEvents(const sead::SafeString& name, s32 kind, f32 frame)
{
    xlink::UserInstanceSLink* stringTop = (xlink::UserInstanceSLink*)*name.mStringTop;
    if (stringTop) {
        if (mEffects && mFollowsEffectFrame) {
            const char* p = name.cstr();
            mEffects->changeAction(p, toInt(frame), kind);
        }
        stringTop = mSounds;
        if (stringTop) {
            stringTop = (xlink::UserInstanceSLink*)mFollowsSoundFrame;
            if (stringTop) {
                const char* p2 = name.cstr();
                mSounds->changeAction(p2, toInt(frame), kind);
            }
        }
    }
}

void xlink::UserInstanceELink::changeAction(const char* name, s32 frame, s32 slot)
{
    mActionSlots[slot].changeAction(name, frame, this);
}

void xlink::ActionSlotELink::changeAction(const char* name, s32 frame, xlink::UserInstanceELink* user)
{
    xlink::UserResourceELink* resource = user->mResource->mResource;
    changeAction(resource->searchAction(name), frame, user, resource);
}

void xlink::UserInstanceSLink::changeAction(const char* name, s32 frame, s32 slot)
{
    xlink::HandleSLink handleSLink4;
    xlink::HandleSLink handleSLink3;
    xlink::HandleSLink handleSLink2;
    xlink::HandleSLink handleSLink;
    xlink::ResTriggerSLink* lastTrigger;
    xlink::ActionSlotSLink* actionSlotSLink = &mActionSlots[slot];
    if (!this) return;
    xlink::UserResourceSLink* resource = mResource->mResource;
    xlink::ResActionSLink* resActionSLink = resource->searchAction(name);
    xlink::ResActionSLink* action = actionSlotSLink->mAction;
    if (action) {
        lastTrigger = (xlink::ResTriggerSLink*)action->mLastTrigger;
        s32 index = action->mFirstTrigger;
        if (index <= (s32)lastTrigger) {
            do {
                lastTrigger = &resource->mTriggers[index];
                if (lastTrigger->mFadeFrames >= 0) fadeTrigger(lastTrigger);
                index++;
                action = (xlink::ResActionSLink*)actionSlotSLink->mAction->mLastTrigger;
            } while ((s32)action >= index);
        }
    }
    actionSlotSLink->mFrame = frame;
    actionSlotSLink->mAction = resActionSLink;
    actionSlotSLink->mLastFrame = frame;
    if (resActionSLink) {
        s32 index2 = resActionSLink->mFirstTrigger;
        u8* triggerFlags = mTriggerFlags;
        xlink::UserResourceSLink* resource2 = mResource->mResource;
        action = (xlink::ResActionSLink*)resActionSLink->mLastTrigger;
        while (index2 <= (s32)action) {
            xlink::ResTriggerSLink* triggers = resource2->mTriggers;
            triggerFlags[index2] = 0;
            xlink::ResTriggerSLink* resTriggerSLink = &triggers[index2];
            s32 frame2 = actionSlotSLink->mFrame;
            lastTrigger = (xlink::ResTriggerSLink*)resTriggerSLink->mStartFrame;
            if ((s32)lastTrigger <= frame2) {
                lastTrigger = (xlink::ResTriggerSLink*)resTriggerSLink->mEndFrame;
                if ((s32)lastTrigger < 0 || frame2 < (s32)lastTrigger) {
                    u16 flags = resTriggerSLink->mFlags;
                    if ((flags & 16) == 0) {
                        const char* p = resTriggerSLink->mAssetSet->mName;
                        if ((flags & 8) == 0) {
                            xlink::UserInstanceSLink::emit(&handleSLink, this, p, resTriggerSLink);
                        } else {
                            xlink::UserInstanceSLink::hold(&handleSLink2, this, p, resTriggerSLink);
                        }
                    } else if ((flags & 8) == 0) {
                        xlink::UserInstanceSLink::emit(&handleSLink3, this, resTriggerSLink);
                    } else {
                        xlink::UserInstanceSLink::hold(&handleSLink4, this, resTriggerSLink);
                    }
                    triggerFlags[index2] = 1;
                }
            }
            index2++;
            action = (xlink::ResActionSLink*)actionSlotSLink->mAction->mLastTrigger;
        }
    }
}

void* nn::fnd::UnitHeap::allocate()
{
    mLock.enter();
    s32 freeUnits = mFreeUnits;
    if (freeUnits != 0) {
        mFreeUnits = field<s32>(freeUnits, 0x0);
        mUsedNum++;
        s32 unitSize = mUnitSize;
        if ((mOptions & 1) != 0) func_0010F8B8((ActorProfile*)freeUnits, unitSize + freeUnits, 0);
    }
    mLock.leave();
    return (void*)freeUnits;
}

s32 func_0010FBAC(const char* a0, const char* a1)
{
    s32 v;
    s32 v2;
    s32 v3;
    s32 v8;
    char a02;
    char a12;
    s32 v21;
    s32 v22;
    if (((s32)a0 & 3) != 0 || ((s32)a1 & 3) != 0) {
        do {
            a02 = *a0;
            const char* p2 = &a0[1];
            a12 = *a1;
            a1 = &a1[1];
            s32 v19 = a02;
            s32 v20 = 1;
            if ((u32)v19 >= (u32)v20) {
                v19 = a02;
                v20 = a12;
            }
            if (v19 != v20) break;
            a02 = *p2;
            a0 = &p2[1];
            a12 = *a1;
            a1 = &a1[1];
            v21 = a02;
            v22 = 1;
            if ((u32)v21 >= (u32)v22) {
                v21 = a02;
                v22 = a12;
            }
        } while (v21 == v22);
        return a02 - a12;
    }
    do {
        v = field<s32>(a0, 0x0);
        const char* p = &a0[4];
        v2 = field<s32>(a1, 0x0);
        a1 = &a1[4];
        v3 = v + (s32)(s32)0xFEFEFEFF & ~v & (s32)0x80808080;
        if (v3 != 0 || v != v2) break;
        v = field<s32>(p, 0x0);
        a0 = &p[4];
        v2 = field<s32>(a1, 0x0);
        a1 = &a1[4];
        v3 = v + (s32)(s32)0xFEFEFEFF & ~v & (s32)0x80808080;
    } while (v3 == 0 && v == v2);
    s32 v6 = (v2 << 0x18) - (v << 0x18);
    s32 v4 = v2 << 0x18;
    s32 v5 = v << 0x18;
    if (v4 == v5) {
        s32 v7 = v3 & 0xFF0;
        if (v7 != 0) {
            v8 = (u32)v6 >> 1 | (0 != 0) << 0x1F;
        } else {
            s32 v11 = (v2 << 16) - (v << 16);
            s32 v9 = v2 << 16;
            s32 v10 = v << 16;
            if (v9 == v10) {
                s32 v12 = v3 & 0xFF00;
                if (v12 != 0) {
                    v8 = (u32)v11 >> 1 | (0 != 0) << 0x1F;
                } else {
                    s32 v15 = (v2 << 8) - (v << 8);
                    s32 v13 = v2 << 8;
                    s32 v14 = v << 8;
                    if (v13 == v14) {
                        s32 v16 = v3 & 0xFF0000;
                        if (v16 == 0) {
                            v8 = v2 - v;
                            s32 v17 = v2;
                            s32 v18 = v;
                            if (v17 != v18) v8 = (u32)v8 >> 1 | ((u32)v17 >= (u32)v18) << 0x1F;
                        } else {
                            v8 = (u32)v15 >> 1 | (0 != 0) << 0x1F;
                        }
                    } else {
                        v8 = (u32)v15 >> 1 | ((u32)v13 >= (u32)v14) << 0x1F;
                    }
                }
            } else {
                v8 = (u32)v11 >> 1 | ((u32)v9 >= (u32)v10) << 0x1F;
            }
        }
    } else {
        v8 = (u32)v6 >> 1 | ((u32)v4 >= (u32)v5) << 0x1F;
    }
    return v8;
}

s32 func_0010FC68(sead::Vector3f* a0)
{
    s32 b10;
    b10 = (s32)nn::fs::getUserSession();
    return nn::fs::getPriority(&b10, (s32*)a0);
}

void nn::fnd::UnitHeap::initialize(s32 unitSize, s32 start, s32 size, s32 alignment, s32 options)
{
    mOptions = options;
    s32 v = (u32)(unitSize + alignment - 1) / (u32)alignment * alignment;
    mUnitSize = v;
    s32 v2 = (u32)(start + alignment - 1) / (u32)alignment * alignment;
    mStart = v2;
    s32 v3 = (u32)(start + size - v2) / (u32)v * v;
    s32 v4 = 0;
    mSize = v3;
    s32 v5 = v3 + v2 - v;
    mUsedNum = v4;
    mAlignment = alignment;
    if ((u32)v2 <= (u32)v5) {
        do {
            field<s32>(v5, 0x0) = v4;
            v4 = v5;
            v5 -= mUnitSize;
        } while ((u32)mStart <= (u32)v5);
    }
    mFreeUnits = v4;
}

void sead::Random::init()
{
    sead::TickTime tickTime;
    s32 v2 = field<s32>(&tickTime, 0x0);
    s32 v3 = (s32)((v2 ^ (u32)v2 >> 0x1E) * 0x6C078965) + 1;
    mX = v3;
    s32 v4 = (s32)((v3 ^ (u32)v3 >> 0x1E) * 0x6C078965) + 2;
    mY = v4;
    s32 v5 = (s32)((v4 ^ (u32)v4 >> 0x1E) * 0x6C078965) + 3;
    mZ = v5;
    mW = (s32)((v5 ^ (u32)v5 >> 0x1E) * 0x6C078965) + 4;
}

// Lets the effects of the old action end and starts those that belong to the frame.
void xlink::ActionSlotELink::changeAction(xlink::ResActionELink* action, s32 frame, xlink::UserInstanceELink* user, xlink::UserResourceELink* resource)
{
    s32 handle2[2];
    s32 handle[2];
    xlink::ResActionELink* action3;
    s32 firstTrigger5;
    s16 lastTrigger2;
    xlink::TriggerStateELink* triggerStateELink2;
    xlink::EventELink* event2;
    xlink::TriggerStateELink* triggerStates = user->mTriggerStates;
    if (action) {
        s16 firstTrigger = action->mFirstTrigger;
        s32 v = action->mLastTrigger - firstTrigger;
        if (v + 1 > 0) {
            s32 v2 = (s32)((u8*)triggerStates + firstTrigger * 16 - 0x4);
            if ((v & 1) == 0) {
                field<u8>(v2, 0x10) = 0;
                v2 += 16;
            }
            s32 v3 = action->mLastTrigger - firstTrigger + 1;
            s32 v4 = v3 >> 1;
            if (v4 != 0) {
                do {
                    field<u8>(v2, 0x10) = 0;
                    v4--;
                    field<u8>(v2, 0x20) = 0;
                    v2 += 32;
                } while (v4 != 0);
            }
        }
        if (!mAction) {
            s32 firstTrigger2 = action->mFirstTrigger;
            if (action->mLastTrigger < firstTrigger2) goto LB5;
            do {
                xlink::ResTriggerELink* resTriggerELink = &resource->mTriggers[firstTrigger2];
                if (resTriggerELink->mStartFrame <= frame && frame < resTriggerELink->mEndFrame) {
                    xlink::TriggerStateELink* triggerStateELink = &triggerStates[firstTrigger2];
                    xlink::EventELink* event = triggerStateELink->mHandle.mEvent;
                    if (event && event->mId == triggerStateELink->mHandle.mId) event->fade();
                    xlink::UserInstanceELink::emit(((xlink::HandleELink*)handle), user, resTriggerELink->mSetName, resTriggerELink, this);
                    triggerStateELink->mHandle = (*(xlink::HandleELink*)handle);
                    triggerStateELink->mIsStarted = true;
                }
                firstTrigger2++;
            } while (action->mLastTrigger >= firstTrigger2);
        } else {
            s32 firstTrigger3 = action->mFirstTrigger;
            if (action->mLastTrigger < firstTrigger3) goto L89;
            do {
                xlink::ResTriggerELink* triggers = resource->mTriggers;
                xlink::ResTriggerELink* resTriggerELink2 = &triggers[firstTrigger3];
                if (resTriggerELink2->mStartFrame <= frame && frame < resTriggerELink2->mEndFrame) {
                    s32 id = resTriggerELink2->mId;
                    if (id != 0) {
                        xlink::ResActionELink* action2 = mAction;
                        s32 firstTrigger4 = action2->mFirstTrigger;
                        s16 lastTrigger = action2->mLastTrigger;
                        if (firstTrigger4 <= lastTrigger) {
                            while (id != triggers[firstTrigger4].mId) {
                                firstTrigger4++;
                                if (firstTrigger4 > lastTrigger) goto L48;
                            }
                            if (firstTrigger4 >= 0) {
                                xlink::TriggerStateELink* triggerStateELink3 = &triggerStates[firstTrigger4];
                                triggerStates[firstTrigger3].mHandle = triggerStateELink3->mHandle;
                                triggerStateELink3->mHandle.mEvent = NULL;
                                triggerStateELink3->mHandle.mId = 0;
                                goto L5A;
                            }
                        }
                    }
                L48:;
                    triggerStateELink2 = &triggerStates[firstTrigger3];
                    event2 = triggerStateELink2->mHandle.mEvent;
                    if (event2 && event2->mId == triggerStateELink2->mHandle.mId) event2->fade();
                    xlink::UserInstanceELink::emit(((xlink::HandleELink*)handle2), user, resTriggerELink2->mSetName, resTriggerELink2, this);
                    triggerStateELink2->mHandle = (*(xlink::HandleELink*)handle2);
                L5A:;
                    triggerStates[firstTrigger3].mIsStarted = true;
                }
                firstTrigger3++;
            } while (action->mLastTrigger >= firstTrigger3);
        }
    }
    if (!mAction) goto LB5;
L89:;
    action3 = mAction;
    firstTrigger5 = action3->mFirstTrigger;
    lastTrigger2 = action3->mLastTrigger;
    if (!action) {
        if (lastTrigger2 >= firstTrigger5) {
            do {
                xlink::TriggerStateELink* triggerStateELink4 = &triggerStates[firstTrigger5];
                xlink::EventELink* event3 = triggerStateELink4->mHandle.mEvent;
                if (event3 && event3->mId == triggerStateELink4->mHandle.mId) event3->fade();
                firstTrigger5++;
            } while (mAction->mLastTrigger >= firstTrigger5);
        }
    } else if (lastTrigger2 >= firstTrigger5) {
        do {
            if (action->mFirstTrigger > firstTrigger5 || action->mLastTrigger < firstTrigger5) {
                xlink::TriggerStateELink* triggerStateELink5 = &triggerStates[firstTrigger5];
                xlink::EventELink* event4 = triggerStateELink5->mHandle.mEvent;
                if (event4 && event4->mId == triggerStateELink5->mHandle.mId) event4->fade();
            }
            firstTrigger5++;
        } while (mAction->mLastTrigger >= firstTrigger5);
    }
LB5:;
    mLastFrame = frame;
    mAction = action;
    mFrame = frame;
}

void xlink::UserInstanceSLink::hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::ResTriggerSLink* trigger)
{
    s32 locatorSLink[5];
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = trigger;
    ((xlink::LocatorSLink*)locatorSLink)->updateKind();
    xlink::UserInstanceSLink::hold(out, user, ((xlink::LocatorSLink*)locatorSLink));
}

void xlink::UserInstanceSLink::emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::ResTriggerSLink* trigger)
{
    s32 locatorSLink[5];
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = trigger;
    ((xlink::LocatorSLink*)locatorSLink)->updateKind();
    xlink::UserInstanceSLink::emit(out, user, ((xlink::LocatorSLink*)locatorSLink));
}

void xlink::UserInstanceSLink::fadeTrigger(xlink::ResTriggerSLink* trigger)
{
    s32 locatorSLink[5];
    if (!mIsPlayedByHost) {
        sead::ListNode* next = mEvents.mStartEnd.mNext;
        s32 offset = mEvents.mOffset;
        for (;;) {
            xlink::EventSLink* eventSLink = (xlink::EventSLink*)((u8*)next + -offset);
            if ((u32)(s32)eventSLink == (u32)(s32)((u8*)this + -mEvents.mOffset + 0x3C)) break;
            eventSLink->fadeTrigger(trigger);
            next = (sead::ListNode*)field<s32>(eventSLink, offset + 0x4);
        }
        return;
    }
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = trigger;
    if ((trigger->mFlags & 16) == 0) {
        s32 soundId = trigger->mSoundId;
        ((xlink::LocatorSLink*)locatorSLink)->mAsset = &mResource->mResource->mAssets[soundId];
    }
    SoundSourceFactory* host = mHost;
    SoundSource* soundSource = host->create();
    soundSource->stopByLocator(((xlink::LocatorSLink*)locatorSLink));
}

void xlink::UserInstanceSLink::hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name, xlink::ResTriggerSLink* trigger)
{
    s32 locatorSLink[6];
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = user->mResource->mResource->searchAsset(name, user->mCondition0, user->mCondition1);
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = trigger;
    ((xlink::LocatorSLink*)locatorSLink)->updateKind();
    xlink::UserInstanceSLink::hold(out, user, ((xlink::LocatorSLink*)locatorSLink));
}

void xlink::UserInstanceSLink::emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name, xlink::ResTriggerSLink* trigger)
{
    s32 locatorSLink[6];
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = user->mResource->mResource->searchAsset(name, user->mCondition0, user->mCondition1);
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = trigger;
    ((xlink::LocatorSLink*)locatorSLink)->updateKind();
    xlink::UserInstanceSLink::emit(out, user, ((xlink::LocatorSLink*)locatorSLink));
}

xlink::ResActionELink* xlink::UserResourceELink::searchAction(const char* name)
{
    xlink::ResActionELink* action;
    s32 low = 0;
    s32 actionNum = mHeader->mActionNum;
    s32 high = actionNum - 1;
    if (actionNum - 1 >= 0) {
        for (;;) {
            s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
            action = &mActions[middle];
            s32 order = func_0010FBAC(name, action->mName);
            if (order > 0) {
                low = middle + 1;
            } else {
                if (order >= 0) break;
                high = middle - 1;
                if (order == 0) break;
            }
            if (low > high) return NULL;
        }
        return action;
    }
    return NULL;
}

xlink::ResActionSLink* xlink::UserResourceSLink::searchAction(const char* name)
{
    xlink::ResActionSLink* action;
    s64 q1;
    const char* p = name;
    s32 low = 0;
    s32 actionNum = mHeader->mActionNum;
    s32 high = actionNum - 1;
    if (actionNum - 1 >= 0) {
        for (;;) {
            s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
            action = &mActions[middle];
            q1 = ((s64 (*)(void*, void*))&func_0010FBAC)((void*)p, (void*)action->mName);
            s32 order = (s32)q1;
            name = (const char*)(s32)(q1 >> 32);
            if (order > 0) {
                low = middle + 1;
            } else {
                if (order >= 0) break;
                high = middle - 1;
                if (order == 0) break;
            }
            if (low > high) return NULL;
        }
        return action;
    }
    return NULL;
}

void xlink::UserInstanceELink::emit(xlink::HandleELink* out, xlink::UserInstanceELink* user, const char* name, xlink::ResTriggerELink* trigger, xlink::ActionSlotELink* actionSlot)
{
    xlink::LocatorELink locatorELink;
    xlink::ResAssetSetELink* resAssetSetELink = user->mResource->mResource->searchSet(name);
    if (resAssetSetELink) locatorELink.mSet = resAssetSetELink;
    if (!resAssetSetELink) locatorELink.mSet = NULL;
    locatorELink.mAsset = NULL;
    locatorELink.mTrigger = trigger;
    locatorELink.mActionSlot = actionSlot;
    xlink::UserInstanceELink::emit(out, user, &locatorELink, user->mConditions[0], user->mConditions[1], user->mConditions[2]);
}

// Ends the sound if this trigger started it.
void xlink::EventSLink::fadeTrigger(xlink::ResTriggerSLink* trigger)
{
    if (mLocator.mTrigger != trigger) return;
    mSoundHandle.stop(trigger->mFadeFrames);
    mState = cSoundEventState_Ended;
}

EventPlayer::EventPlayer()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mNode.mPrev = NULL;
    mNode.mNext = NULL;
    unk18 = this;
    unk1C = NULL;
    mEffects = NULL;
    mSounds = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine = NULL;
    unk34 = 0;
    mStateNum = 0;
    unk38 = 0;
    unk3A = 1;
    mFollowsEffectFrame = true;
    mFollowsSoundFrame = true;
    unk3D = 1;
}

EventPlayer::~EventPlayer()
{
    xlink::UserInstanceELink* effects = mEffects;
    if (effects) {
        if (!sEffectMgr->mIsEnabled) {
            effects->killAll();
        } else if (unk3A != 0) {
            playEvents("onFinish", 2, 0.0f);
            func_004A1F20(mEffects);
            xlink::UserInstanceSLink* sounds = mSounds;
            if (sounds) sounds->calc();
        }
        func_004A1FCC((S_004A1FCC*)mEffects);
        xlink::UserInstanceSLink* sounds2 = mSounds;
        if (sounds2) func_004A7480(sounds2);
        void* p = unk1C;
        if (p) {
            unk1C = NULL;
            mNode.erase();
            field<s32>(p, 0x8)--;
        }
    }
}

void func_003E6F60(nw::eft::EmitterSet* a0, s32 a1)
{
    if (a0->mEmitterNum > 0) {
        s32 i = 0;
        if (a1 > 0) {
            for (;;) {
                for (s32 j = 0; a0->mCreatedEmitterNum > j; j++) {
                    nw::eft::EmitterInstance* emitters = a0->mEmitters[j];
                    if (emitters->mCreateId == a0->mCreateId) {
                        nw::eft::EmitterCalc* calc = emitters->mCalc;
                        if (calc) {
                            calc->calcEmitter(emitters);
                            nw::eft::EmitterCalc* calc2 = emitters->mCalc;
                            if (calc2) {
                                calc2->calcParticlesUndrawn(emitters);
                                nw::eft::EmitterData* data = emitters->mData;
                                if (data->mType == 1 && (s32)(data->mChildFlags & 1) != 0) {
                                    nw::eft::EmitterCalc* calc3 = emitters->mCalc;
                                    calc3->calcChildParticlesUndrawn(emitters);
                                }
                            }
                        }
                    }
                }
                if (a0->mEmitterNum <= 0) break;
                i++;
                if (a1 <= i) return;
            }
            a0->mSystem->removeEmitterSetFromDrawList(a0);
        }
    }
}

void func_004A1860(S_004A1860* a0, xlink::UserInstanceELink* a1)
{
    s32 effect[3];
    S_004A1860_0* s_004A1860_0 = a0->unk0;
    if (s_004A1860_0) {
        s32 v = a0->unk4;
        xlink::TriggerStateELink* triggerStates = a1->mTriggerStates;
        xlink::UserResourceELink* resource = a1->mResource->mResource;
        if (v < a0->unk8) a0->unk8 = v - 1;
        s32 v2 = s_004A1860_0->unk8;
        if (s_004A1860_0->unkA >= v2) {
            do {
                xlink::ResTriggerELink* resTriggerELink = &resource->mTriggers[v2];
                s32 v3 = a0->unk4;
                s32 startFrame = resTriggerELink->mStartFrame;
                if (v3 >= startFrame && startFrame > a0->unk8 && resTriggerELink->mEndFrame > v3) {
                    if (field<u8>(resTriggerELink, 0x1A) == 0 || !triggerStates[v2].mIsStarted) {
                        xlink::TriggerStateELink* triggerStateELink = &triggerStates[v2];
                        xlink::EventELink* event = triggerStateELink->mHandle.mEvent;
                        if (event && event->mId == triggerStateELink->mHandle.mId) event->fade();
                        xlink::UserInstanceELink::emit(((xlink::HandleELink*)effect), a1, resTriggerELink->mSetName, resTriggerELink, (xlink::ActionSlotELink*)a0);
                        triggerStateELink->mHandle = (*(xlink::HandleELink*)effect);
                    }
                    triggerStates[v2].mIsStarted = true;
                }
                s32 endFrame = resTriggerELink->mEndFrame;
                if (endFrame <= a0->unk4 && a0->unk8 < endFrame) {
                    xlink::TriggerStateELink* triggerStateELink2 = &triggerStates[v2];
                    xlink::EventELink* event2 = triggerStateELink2->mHandle.mEvent;
                    if (event2 && event2->mId == triggerStateELink2->mHandle.mId) {
                        nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
                        if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                        event2->mFlags &= ~4;
                        event2->mFlags |= 8;
                    }
                }
                v2++;
            } while (v2 <= a0->unk0->unkA);
        }
    }
    a0->unk8 = a0->unk4;
}

void func_004A1AD4(s32* a0)
{
    *a0 = 0;
}

void func_004A1F20(xlink::UserInstanceELink* a0)
{
    for (s32 i = 0; a0->mActionSlotNum > i; i++) {
        func_004A1860((S_004A1860*)&a0->mActionSlots[i], a0);
    }
    s32 offset = a0->mEvents.mOffset;
    xlink::EventELink* eventELink = (xlink::EventELink*)((u8*)a0->mEvents.mStartEnd.mNext + -offset);
    while ((u32)(s32)eventELink != (u32)(s32)((u8*)a0 + -a0->mEvents.mOffset + 0x44)) {
        xlink::EventELink* eventELink2 = eventELink;
        s32 v3 = field<s32>(eventELink, offset + 0x4) - offset;
        if (func_004A2934(eventELink) != 0) {
            ((sead::ListNode*)((u8*)eventELink2 + a0->mEvents.mOffset))->erase();
            a0->mEvents.mCount--;
            eventELink2->mUser = NULL;
        }
        eventELink = (xlink::EventELink*)v3;
    }
}

void func_004A1FCC(S_004A1FCC* a0)
{
    s32 v = a0->unk50;
    xlink::EventELink* eventELink = (xlink::EventELink*)((u8*)a0->unk44.mStartEnd.mNext + -v);
    while ((u32)(s32)eventELink != (u32)(s32)((u8*)a0 + -a0->unk50 + 0x44)) {
        eventELink->fade();
        eventELink = (xlink::EventELink*)(field<s32>(eventELink, v + 0x4) - v);
    }
    for (s32 i = 0; a0->unk3C > i; i++) {
        func_004A1AD4((s32*)(a0->unk38 + i * 0xC));
    }
    s32 v4 = a0->unk50;
    s32 v5 = (s32)((u8*)a0->unk44.mStartEnd.mNext + -v4);
    while (v5 != (s32)((u8*)a0 + -a0->unk50 + 0x44)) {
        field<s32>(v5, 0x18) = 0;
        v5 = field<s32>(v5, v4 + 0x4) - v4;
    }
    a0->unk44.clear();
    func_004A3AC4(a0->unk8, a0);
}

void func_004A2828(xlink::EventELink* a0)
{
    xlink::EventArgELink eventArgELink;
    s32 flags = a0->mFlags;
    if ((flags & 16) != 0 || (flags & 32) != 0) {
        nw::eft::EmitterSet* emitterSet = a0->mEffect.mEmitterSet;
        xlink::ResAssetELink* asset = a0->mAsset;
        if (emitterSet) {
            if ((flags & 16) != 0) {
                f32 x = asset->mColor[1] * a0->mColor[1];
                f32 x2 = asset->mColor[2] * a0->mColor[2];
                emitterSet->mColor.x = asset->mColor[0] * a0->mColor[0];
                emitterSet->mColor.y = x;
                emitterSet->mColor.z = x2;
            }
            if ((a0->mFlags & 32) != 0) emitterSet->mAlpha = asset->mColor[3] * a0->mColor[3];
            if ((a0->mFlags & 16) != 0) {
                xlink::UserInstanceELink* user = a0->mUser;
                EffectCallback* callback = user->mSystem->mCallback;
                if (callback) {
                    xlink::UserResourceELink* resource = user->mResource->mResource;
                    eventArgELink.mParams = (void*)(resource->mParams + (asset->mIndex * resource->mHeader->mParamNum << 2));
                    s32 paramNum = resource->mHeader->mParamNum;
                    eventArgELink.mAsset = asset;
                    eventArgELink.mParamNum = paramNum;
                    xlink::UserInstanceELink* user2 = a0->mUser;
                    eventArgELink.mEvent = a0;
                    eventArgELink.mUser = user2;
                    eventArgELink.mEffect = &a0->mEffect;
                    callback->applySceneLight(&eventArgELink);
                }
            }
            a0->mFlags &= ~0x30;
        }
    }
}

s32 func_004A2934(xlink::EventELink* a0)
{
    sead::Matrix34f matrix;
    nw::eft::EmitterSet* emitterSet;
    s32 v4;
    s32 condition1;
    s32 flags2;
    xlink::ResAssetELink* resAssetELink;
    s32 flags = a0->mFlags;
    a0->mFlags = flags & ~128;
    xlink::ResAssetELink* asset = a0->mAsset;
    s32 v = (flags & 128) != 0 ? 1 : 0;
    if (!asset || a0->mUser->mIsClipped == 0 || asset->mClipType != 0) {
        s32 v2 = 0;
        if (a0->mSet->mHasLoop != 0 && (flags & 8) == 0) {
            xlink::UserInstanceELink* user = a0->mUser;
            v2 = 1;
            s32 conditions = user->mConditions[0];
            s32 conditions2 = user->mConditions[1];
            f32 conditions3 = flt(user->mConditions[2]);
            if (asset) {
                s32 condition0 = asset->mCondition0;
                s32 v3 = 0;
                if (condition0 != -1) {
                    condition1 = asset->mCondition1;
                    if (condition0 == conditions) goto L3A;
                } else {
                    condition1 = asset->mCondition1;
                    if (condition0 == -1) goto L3A;
                }
                v3 = 1;
            L3A:;
                if ((condition1 != -1 && condition1 != conditions2) || v3 != 0) {
                    nw::eft::EmitterSet* emitterSet2 = a0->mEffect.mEmitterSet;
                    if (emitterSet2 && a0->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                    a0->mFlags |= 64;
                }
            }
            if ((a0->mFlags & 64) != 0) {
                xlink::UserResourceNodeELink* resource = a0->mUser->mResource;
                matrix.m[0][0] = conditions3;
                v4 = (s32)resource->mResource->searchAsset(a0->mSet, conditions, conditions2, bits(matrix.m[0][0]));
                asset = (xlink::ResAssetELink*)v4;
                if (!asset) return v4;
                a0->mAsset = asset;
                a0->createEmitterSet(asset);
                flags2 = a0->mFlags & ~0x44;
                a0->mFlags = flags2;
                goto L65;
            }
        }
        flags2 = a0->mFlags;
        resAssetELink = asset;
        if (!resAssetELink) {
            v4 = flags2 & 8;
            if (v4 == 0) return v4;
            goto L79;
        }
    L65:;
        if ((flags2 & 8) == 0) {
            if (asset->mClipType == 1 && a0->mUser->mIsClipped != 0) {
                nw::eft::EmitterSet* emitterSet3 = a0->mEffect.mEmitterSet;
                if (emitterSet3 && a0->mEffect.mCreateId == emitterSet3->mCreateId && emitterSet3->mEmitterNum > 0) emitterSet3->kill();
                a0->mFlags |= 4;
                return 0;
            }
        } else {
            if (a0->mUser->mIsClipped != 0 && asset->mClipType != 3) {
                emitterSet = a0->mEffect.mEmitterSet;
                if (emitterSet && a0->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L29;
                goto L79;
            }
            a0->mFlags = flags2 & ~4;
        }
        if ((a0->mFlags & 4) != 0) {
            if (asset->mEmitterSetId - 0xFF00 != 0xFF) a0->createEmitterSet(asset);
            a0->mFlags &= ~4;
        }
        nw::eft::EmitterSet* emitterSet4 = a0->mEffect.mEmitterSet;
        if (emitterSet4 && a0->mEffect.mCreateId == emitterSet4->mCreateId) {
            if (a0->mUser->mIsClipped == 0) {
                emitterSet4->mIsCalcStopped = false;
                emitterSet4->mIsHidden = false;
            } else if (asset->mClipType == 2) {
                emitterSet4->mIsCalcStopped = true;
                emitterSet4->mIsHidden = true;
            }
            if (a0->mEffect.mEmitterSet->mEmitterNum > 0) {
                if ((a0->mFlags & 1) != 0) {
                    func_004A323C(&matrix, asset, (S_004A323C*)a0->mTrigger, a0->mUser);
                    a0->mEffect.mEmitterSet->setMatrix(&matrix);
                    if (asset->unk31 == 1) a0->mFlags &= ~1;
                }
                func_004A2828(a0);
                if (v != 0) {
                    s16 duration = asset->mDuration;
                    if (duration > 0) {
                        nw::eft::EmitterSet* emitterSet5 = a0->mEffect.mEmitterSet;
                        if (emitterSet5 && a0->mEffect.mCreateId == emitterSet5->mCreateId && emitterSet5->mEmitterNum > 0) func_003E6F60(emitterSet5, duration);
                    }
                }
                xlink::UserInstanceELink* user2 = a0->mUser;
                EffectCallback* callback = user2->mSystem->mCallback;
                if (callback) {
                    xlink::UserResourceELink* resource2 = user2->mResource->mResource;
                    matrix.m[0][0] = flt(resource2->mParams + (asset->mIndex * resource2->mHeader->mParamNum << 2));
                    matrix.m[0][1] = flt(resource2->mHeader->mParamNum);
                    matrix.m[0][2] = flt((s32)asset);
                    matrix.m[0][3] = flt((s32)a0->mUser);
                    matrix.m[1][0] = flt((s32)&a0->mEffect);
                    matrix.m[1][1] = flt((s32)a0);
                    callback->applyLight((xlink::EventArgELink*)&matrix);
                }
                return 0;
            }
        }
        return v2 ^ 1;
    }
    a0->mFlags = flags & ~0xC4 | 8;
    emitterSet = a0->mEffect.mEmitterSet;
    if (!emitterSet || a0->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) goto L79;
L29:;
    emitterSet->kill();
L79:;
    v4 = 1;
    return v4;
}

sead::Matrix34f* func_004A323C(sead::Matrix34f* a0, xlink::ResAssetELink* a1, S_004A323C* a2, xlink::UserInstanceELink* a3)
{
    sead::Vector3f vector8;
    sead::Matrix34f matrix3;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Matrix34f matrix2;
    sead::Vector3f vector5;
    s32 bb0[12];
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Matrix34f matrix;
    f32 vector3f2;
    f32 vector3f3;
    f32 x;
    f32 x5;
    f32 vector3f;
    f32 vector3f4;
    s32 v;
    sead::Matrix34f* matrix4;
    if (!a2) {
        v = bits(a1->mScale);
        vector7 = a1->mOffset;
        vector6 = a1->mRotation;
    } else {
        v = (a2->unk18 & 2) == 0 ? bits(a1->mScale) : a2->unk20;
        vector7.x = flt((a2->unk18 & 4) != 0 ? a2->unk24 : bits(a1->mOffset.x));
        vector7.y = flt((a2->unk18 & 8) != 0 ? a2->unk28 : bits(a1->mOffset.y));
        vector7.z = flt((a2->unk18 & 16) != 0 ? a2->unk2C : bits(a1->mOffset.z));
        vector6.x = flt((a2->unk18 & 32) != 0 ? a2->unk30 : bits(a1->mRotation.x));
        vector6.y = flt((a2->unk18 & 64) != 0 ? a2->unk34 : bits(a1->mRotation.y));
        vector6.z = flt((a2->unk18 & 128) != 0 ? a2->unk38 : bits(a1->mRotation.z));
    }
    xlink::BoneELink* boneELink = &a3->mBones[a1->mIndex];
    sead::Vector3f* position = boneELink->mPosition;
    if (!position) {
        matrix4 = boneELink->mMatrix;
    } else {
        field<f32>(bb0, 0x0) = 1.0f;
        field<f32>(bb0, 0x4) = 0.0f;
        field<f32>(bb0, 0x8) = 0.0f;
        matrix4 = (sead::Matrix34f*)bb0;
        field<f32>(bb0, 0x10) = 0.0f;
        field<f32>(bb0, 0x14) = 1.0f;
        field<f32>(bb0, 0x18) = 0.0f;
        field<f32>(bb0, 0x20) = 0.0f;
        field<f32>(bb0, 0x24) = 0.0f;
        field<f32>(bb0, 0x28) = 1.0f;
        field<s32>(bb0, 0xC) = bits(position->x);
        field<s32>(bb0, 0x1C) = bits(position->y);
        field<s32>(bb0, 0x2C) = bits(position->z);
    }
    if (a2 && (a2->unk18 & 1) != 0) matrix4 = a3->mTriggerStates[a2->unk0].mBoneMatrix;
    u8 v2 = a1->unk32;
    if (!matrix4) matrix4 = a3->mRootMatrix;
    if (v2 == 0) {
        if (a3->mRootMatrix != matrix4 && !boneELink->mPosition) {
            copyMatrix(&matrix3, matrix4);
            x5 = sead::Vector3f::ones.x;
            vector3f = flt((s32)data_007A9258);
            vector3f2 = flt((s32)data_007A925C);
        } else {
            copyMatrix(&matrix3, matrix4);
            sead::Vector3f* rootScale = a3->mRootScale;
            x5 = rootScale->x;
            vector3f = rootScale->y;
            vector3f2 = rootScale->z;
        }
        vector3f3 = vector3f2;
    } else {
        copyMatrix(&matrix3, a3->mRootMatrix);
        sead::Vector3f* rootScale2 = a3->mRootScale;
        x5 = rootScale2->x;
        vector3f = rootScale2->y;
        vector3f3 = rootScale2->z;
        matrix3.m[0][3] = matrix4->m[0][3];
        matrix3.m[1][3] = matrix4->m[1][3];
        matrix3.m[2][3] = matrix4->m[2][3];
    }
    u8 isFollow = a1->mIsFollow;
    if (isFollow == 2 || isFollow == 3) {
        vector3.x = matrix3.m[0][0];
        vector3.y = matrix3.m[1][0];
        vector3.z = matrix3.m[2][0];
        vector2.x = matrix3.m[0][1];
        vector2.y = matrix3.m[1][1];
        vector2.z = matrix3.m[2][1];
        vector.x = matrix3.m[0][2];
        vector.y = matrix3.m[1][2];
        vector.z = matrix3.m[2][2];
        x5 = vector3.normalize() * x5;
        vector3f = vector2.normalize() * vector3f;
        vector3f3 = vector.normalize() * vector3f3;
        matrix3.m[0][0] = vector3.x;
        matrix3.m[1][0] = vector3.y;
        matrix3.m[2][0] = vector3.z;
        matrix3.m[0][1] = vector2.x;
        matrix3.m[1][1] = vector2.y;
        matrix3.m[2][1] = vector2.z;
        matrix3.m[0][2] = vector.x;
        matrix3.m[1][2] = vector.y;
        matrix3.m[2][2] = vector.z;
    }
    switch (a1->mIsFollow) {
    case 0:
        copyMatrix(&matrix2, &matrix3);
        vector5.x = x5;
        vector5.y = vector3f;
        vector3f4 = vector3f3;
        break;
    case 1:
        copyMatrix(&matrix2, &matrix3);
        vector5.x = x5;
        vector5.y = vector3f;
        vector5.z = vector3f3;
        vector7.x *= x5;
        vector7.y *= vector3f;
        vector7.z *= vector3f3;
        goto L11E;
    case 2:
        copyMatrix(&matrix2, &matrix3);
        vector5.x = sead::Vector3f::ones.x;
        vector5.y = flt((s32)data_007A9258);
        vector3f4 = flt((s32)data_007A925C);
        break;
    case 3:
        copyMatrix(&matrix2, &sIdentityMatrix);
        matrix2.m[0][3] = matrix3.m[0][3];
        matrix2.m[1][3] = matrix3.m[1][3];
        matrix2.m[2][3] = matrix3.m[2][3];
        vector5.x = x5;
        vector5.y = vector3f;
        vector5.z = vector3f3;
        vector7.x *= x5;
        vector7.y *= vector3f;
        vector7.z *= vector3f3;
        goto L11E;
    case 4:
        copyMatrix(&matrix2, &sIdentityMatrix);
        matrix2.m[0][3] = matrix3.m[0][3];
        matrix2.m[1][3] = matrix3.m[1][3];
        matrix2.m[2][3] = matrix3.m[2][3];
        vector5.x = sead::Vector3f::ones.x;
        vector5.y = flt((s32)data_007A9258);
        vector5.z = flt((s32)data_007A925C);
        goto L11E;
    default:
        goto L11E;
    }
    vector5.z = vector3f4;
L11E:;
    vector8.setMul(vector5, flt(v));
    vector4 = vector8;
    makeSrtMatrix(&matrix, &vector4, &vector6, &vector7);
    multiplyMatrix(a0, &matrix2, &matrix);
    return a0;
}

void func_004A3AC4(S_004A3AC4* a0, S_004A1FCC* a1)
{
    S_004A1FCC_C* s_004A1FCC_C = a1->unkC;
    ((sead::ListNode*)((u8*)a1 + s_004A1FCC_C->unk1C))->erase();
    s32 v2 = s_004A1FCC_C->unk18 - 1;
    s_004A1FCC_C->unk18 = v2;
    if (v2 != 0) return;
    ((sead::ListNode*)((u8*)s_004A1FCC_C + a0->unk10))->erase();
    a0->unkC--;
    deleteObject(s_004A1FCC_C);
}

void func_004A7480(xlink::UserInstanceSLink* a0)
{
    sead::ListNode* next = a0->mEvents.mStartEnd.mNext;
    s32 offset = a0->mEvents.mOffset;
    for (;;) {
        xlink::EventSLink* eventSLink = (xlink::EventSLink*)((u8*)next + -offset);
        if ((u32)(s32)eventSLink == (u32)(s32)((u8*)a0 + -a0->mEvents.mOffset + 0x3C)) break;
        eventSLink->free(true);
        next = (sead::ListNode*)field<s32>(eventSLink, offset + 0x4);
    }
    ((sead::ListImpl*)&a0->mEvents)->clear();
    a0->mSystem->destroyUser(a0);
}
