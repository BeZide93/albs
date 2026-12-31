#include "Sound/UserInstanceSLink.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/ActionSlotSLink.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void func_004A6510();
extern u8 data_00716538[];

void xlink::UserInstanceSLink::calc()
{
    for (s32 i = 0; mActionSlotNum > i; i++) {
        mActionSlots[i].calc(this);
    }
    calcEvents();
}

void xlink::UserInstanceSLink::calcEvents()
{
    s32 offset = mEvents.mOffset;
    xlink::EventSLink* eventSLink = (xlink::EventSLink*)((u8*)mEvents.mStartEnd.mNext + -offset);
    while ((u32)(s32)eventSLink != (u32)(s32)((u8*)this + -mEvents.mOffset + 0x3C)) {
        xlink::EventSLink* eventSLink2 = eventSLink;
        s32 v = field<s32>(eventSLink, offset + 0x4) - offset;
        if (eventSLink->calc() == cSoundEventState_Ended) {
            ((sead::ListNode*)((u8*)eventSLink2 + mEvents.mOffset))->erase();
            mEvents.mCount--;
            eventSLink2->free(false);
        }
        eventSLink = (xlink::EventSLink*)v;
    }
}

xlink::CreateArgSLink::CreateArgSLink(const char* name, void* host)
{
    mMatrix = NULL;
    mPosition = NULL;
    mActionSlotNum = 1;
    mIsPlayedByHost = false;
    mName = name;
    mHost = host;
}

xlink::UserInstanceSLink::UserInstanceSLink(xlink::CreateArgSLink* arg, xlink::SystemSLink* system, xlink::UserResourceNodeSLink* resource, sead::Heap* heap)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mEvents.mStartEnd.mNext = &mEvents.mStartEnd;
    mEvents.mCount = 0;
    mEvents.mStartEnd.mPrev = &mEvents.mStartEnd;
    mSystem = system;
    mResource = resource;
    mEvents.mOffset = -1;
    mHost = (SoundSourceFactory*)arg->mHost;
    sead::Matrix34f* matrix = arg->mMatrix;
    if (!matrix) matrix = &sIdentityMatrix;
    mRootMatrix = matrix;
    mRootPosition = arg->mPosition;
    mActionSlotNum = arg->mActionSlotNum;
    mBones = NULL;
    mBoneNum = 0;
    mTriggerFlags = NULL;
    mIsPlayedByHost = arg->mIsPlayedByHost;
    s32 actionSlotNum = mActionSlotNum;
    void* p = operator new[](actionSlotNum * 0xC, heap, 4);
    if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_004A6510, 0xC, actionSlotNum);
    mActionSlots = (xlink::ActionSlotSLink*)p;
    mCondition0 = 0xFFFF;
    mCondition1 = 0xFFFF;
    mEvents.mOffset = 0;
}

// Turns the offsets in the user's data into pointers and looks up the sounds by their names.
void xlink::UserResourceSLink::setUp()
{
    s32 condition0;
    s32 condition1;
    s32 setIndex = 0;
    xlink::ResUserHeaderSLink* header = mHeader;
    field<s32>(this, 0x4) = (s32)((u8*)header + 0x20);
    mSets = (xlink::ResAssetSetSLink*)((u8*)header + 0x3C);
    s32 setNum = header->mSetNum;
    s32 actions = (s32)((u8*)header + setNum * 12 + 0x3C);
    mActions = (xlink::ResActionSLink*)actions;
    s32 actionNum = header->mActionNum;
    s32 assets = actions + actionNum * 0xC;
    mAssets = (xlink::ResAssetSLink*)assets;
    s32 assetNum = header->mAssetNum;
    s32 triggers = assets + assetNum * 0x44;
    mTriggers = (xlink::ResTriggerSLink*)triggers;
    s32 names = triggers + (header->mTriggerNum * 0xF << 2);
    mNames = (const char*)names;
    if (field<s32>(names, 0x0) == 0) mNames = header->mNames;
    EffectNameTable** conditionNames = &mNode->mConditionNames[0];
    EffectNameTable* conditionNames0 = *conditionNames;
    EffectNameTable* conditionNames1 = conditionNames[1];
    if (header->mSetNum > 0) {
        do {
            xlink::ResAssetSetSLink* assetSet = &mSets[setIndex];
            assetSet->mName = &mNames[assetSet->mNameOffset];
            s32 assetIndex = assetSet->mFirstAsset;
            while (assetSet->mLastAsset >= assetIndex) {
                xlink::ResAssetSLink* asset = &mAssets[assetIndex];
                asset->mSet = assetSet;
                if (asset->mIsRandom == 0) {
                    if (!conditionNames0) {
                        condition0 = 0xFFFF;
                    } else {
                        condition0 = conditionNames0->findForSound(&mNames[asset->mConditionName0]);
                    }
                    asset->mCondition0 = condition0;
                    if (!conditionNames1) {
                        condition1 = 0xFFFF;
                    } else {
                        condition1 = conditionNames1->findForSound(&mNames[asset->mConditionName1]);
                    }
                    asset->mCondition1 = condition1;
                }
                if (asset->mSoundId == 0) asset->mSoundId = mSystem->findSoundId(&mNames[asset->mSoundName]);
                assetIndex++;
            }
            setIndex++;
        } while (mHeader->mSetNum > setIndex);
    }
    for (s32 actionIndex = 0; mHeader->mActionNum > actionIndex; actionIndex++) {
        xlink::ResActionSLink* action = &mActions[actionIndex];
        action->mName = &mNames[action->mNameOffset];
        s32 triggerIndex = action->mFirstTrigger;
        while (action->mLastTrigger >= triggerIndex) {
            xlink::ResTriggerSLink* trigger = &mTriggers[triggerIndex];
            if ((trigger->mFlags & 16) != 0 && trigger->mSoundId == 0) trigger->mSoundId = mSystem->findSoundId((const char*)((u8*)trigger->mAssetSet + (s32)mNames));
            trigger->mAction = action;
            s32 soundId = trigger->mSoundId;
            triggerIndex++;
            trigger->mAssetSet = &mSets[soundId];
        }
    }
}

const char* xlink::UserResourceSLink::getBoneName(s32 asset)
{
    const char* p = &mHeader->mNames[mAssets[asset].mBoneName];
    if (*p == 0) p = NULL;
    return p;
}

s32 xlink::UserResourceSLink::countBones()
{
    s32 boneNum = 0;
    s32 setIndex = boneNum;
    xlink::ResUserHeaderSLink* header = mHeader;
    s32 setNum = header->mSetNum;
    if (setNum > 0) {
        xlink::ResAssetSetSLink* sets = mSets;
        do {
            xlink::ResAssetSetSLink* assetSet = &sets[setIndex];
            s16 lastAsset = assetSet->mLastAsset;
            s32 assetIndex = assetSet->mFirstAsset;
            if (lastAsset >= assetIndex) {
                xlink::ResAssetSLink* assets = mAssets;
                const char* names = header->mNames;
                do {
                    s32 v2 = assetIndex * 0x11;
                    assetIndex++;
                    const char* boneName = &names[field<s32>(assets, v2 * 4 + 0x3C)];
                    if (*boneName != 0 && boneName) boneNum++;
                } while (lastAsset >= assetIndex);
            }
            setIndex++;
        } while (setNum > setIndex);
    }
    return boneNum;
}

void xlink::UserResourceSLink::setHeader(xlink::ResUserHeaderSLink* header)
{
    if (header) {
        mHeader = header;
    } else {
        header = (xlink::ResUserHeaderSLink*)data_00716538;
        mHeader = (xlink::ResUserHeaderSLink*)data_00716538;
    }
    if ((u32)(s32)header == (u32)(s32)data_00716538) return;
    setUp();
}

xlink::UserResourceSLink::UserResourceSLink(xlink::UserResourceNodeSLink* node, xlink::SystemSLink* system)
{
    mNode = node;
    mSystem = system;
    mHeader = (xlink::ResUserHeaderSLink*)data_00716538;
}
