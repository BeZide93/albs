#include "Effect/UserResourceELink.hpp"

#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectSystem.hpp"
#include "Effect/Emitter.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserInstanceELink.hpp"
#include "Heap/Heap.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Sound/BoneELink.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void func_004A1AE0();

void setUpEventPlayerArg(EventPlayerArg* arg, const char* name, EventPlayerHost* host)
{
    arg->mMatrix = NULL;
    arg->mPosition = NULL;
    arg->mScale = NULL;
    arg->mActionSlotNum = 1;
    arg->mName = name;
    arg->mHost = host;
}

xlink::UserInstanceELink::UserInstanceELink(xlink::CreateArgELink* arg, xlink::SystemELink* system, xlink::UserResourceNodeELink* resource, sead::Heap* heap)
{
    void* p = NULL;
    mListNode.mPrev = (sead::ListNode*)p;
    mListNode.mNext = (sead::ListNode*)p;
    mPlayer = (EventPlayer*)p;
    mGroupId = (s32)p;
    mEvents.mCount = (s32)p;
    mEvents.mOffset = -1;
    mEvents.mStartEnd.mNext = &mEvents.mStartEnd;
    mBones = (xlink::BoneELink*)p;
    mEvents.mStartEnd.mPrev = &mEvents.mStartEnd;
    mTriggerStates = (xlink::TriggerStateELink*)p;
    mSystem = system;
    mResource = resource;
    mHost = (EventPlayerHost*)arg->mHost;
    mRootMatrix = arg->mMatrix;
    mGivenRootMatrix = arg->mMatrix;
    mRootTranslation = arg->mPosition;
    mIsClipped = (s32)p;
    sead::Vector3f* scale = arg->mScale;
    mRootScale = scale;
    if (!scale) mRootScale = &sead::Vector3f::ones;
    s32 actionSlotNum = arg->mActionSlotNum;
    mActionSlotNum = actionSlotNum;
    if (actionSlotNum > 0) {
        p = operator new[](actionSlotNum * 0xC, heap, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_004A1AE0, 0xC, actionSlotNum);
    }
    mActionSlots = (xlink::ActionSlotELink*)p;
    mEvents.mOffset = 0;
    mConditions[0] = -1;
    mConditions[1] = -1;
    mConditions[2] = -1;
}

void xlink::UserResourceELink::setHeader(xlink::ResUserHeaderELink* header)
{
    mHeader = header;
    unk4 = (s32)header;
}

// Turns the offsets in the user's data into pointers and looks up the emitter sets by their names.
void xlink::UserResourceELink::setUp()
{
    s32 condition2;
    nw::eft::Resource* resources;
    s32 emitterSetId;
    s32 condition0;
    s32 condition1;
    xlink::SystemELink* system = mSystem;
    nw::eft::System* effectSystem = system->mEffectSystem;
    system->clearError(mNode);
    xlink::ResUserHeaderELink* header = mHeader;
    s32 version = header->mVersion;
    if (version == 9) {
        mAssets = (xlink::ResAssetELink*)((u8*)header + 0x1C);
        s32 assetNum = header->mAssetNum;
        s32 params = (s32)((u8*)header + assetNum * 104 + 0x1C);
        mParams = params;
        s32 sets = params + (header->mAssetNum * header->mParamNum << 2);
        mSets = (xlink::ResAssetSetELink*)sets;
        s32 setNum = header->mSetNum;
        s32 triggers = sets + setNum * 0x14;
        mTriggers = (xlink::ResTriggerELink*)triggers;
        mActions = (xlink::ResActionELink*)(triggers + (header->mTriggerNum * 0xF << 2));
        mNames = (const char*)((u8*)header + header->mNameOffset);
        xlink::UserResourceNodeELink* node = mNode;
        EffectNameTable* groupNames = mSystem->mGroupNames;
        EffectNameTable* conditionNames0 = node->mConditionNames[0];
        EffectNameTable* conditionNames1 = node->mConditionNames[1];
        EffectNameTable* conditionNames2 = node->mConditionNames[2];
        s32 nextSetIndex = 0;
        s32 setIndex = nextSetIndex;
        if (header->mSetNum > 0) {
            do {
                xlink::ResAssetSetELink* assetSet = &mSets[nextSetIndex];
                assetSet->mName = &mNames[assetSet->mNameOffset];
                assetSet->mHasLoop = 0;
                field<s32>(assetSet, 0x8) = 0;
                s32 assetIndex = assetSet->mFirstAsset;
                while (assetSet->mLastAsset >= assetIndex) {
                    xlink::ResAssetELink* asset = &mAssets[assetIndex];
                    asset->mSet = assetSet;
                    if (!conditionNames0) {
                        condition0 = -1;
                    } else {
                        condition0 = conditionNames0->find(&mNames[asset->mConditionName0]);
                    }
                    asset->mCondition0 = condition0;
                    if (!conditionNames1) {
                        condition1 = -1;
                    } else {
                        condition1 = conditionNames1->find(&mNames[asset->mConditionName1]);
                    }
                    asset->mCondition1 = condition1;
                    if (!conditionNames2) {
                        condition2 = -1;
                    } else {
                        condition2 = conditionNames2->find(&mNames[asset->mConditionName2]);
                    }
                    asset->mCondition2 = condition2;
                    asset->mGroupId = 0xFF;
                    if (groupNames) {
                        s32 groupId = groupNames->find(&mNames[asset->mGroupName]);
                        if (groupId != -1) asset->mGroupId = groupId;
                    }
                    const char* names = mNames;
                    s32 emitterSetName = asset->mEmitterSetName;
                    asset->mEmitterSetId = -1;
                    s32 resourceId = 0;
                    s32 resourceNum = effectSystem->mResourceNum + 8;
                    if (resourceNum > 0) {
                        for (;;) {
                            resources = effectSystem->mResources[resourceId];
                            if (resources) {
                                emitterSetId = effectSystem->findEmitterSet(&names[emitterSetName], resourceId);
                                if (emitterSetId >= 0) break;
                            }
                            resourceId++;
                            if (resourceId >= resourceNum) goto LB1;
                        }
                        asset->mEmitterSetId = emitterSetId;
                        asset->mResourceId = resourceId;
                        s32 emitterSetOffset = (u16)emitterSetId * 0xF;
                        asset->mIsLoop = 0;
                        nw::eft::ResEmitterSet* emitterSets = resources->mEmitterSets;
                        s32 emitterNum = field<s32>(emitterSets, emitterSetOffset * 4 + 0x8);
                        s32 j = 0;
                        if (emitterNum > 0) {
                            s32 emitters = field<s32>(emitterSets, emitterSetOffset * 4 + 0x4);
                            for (;;) {
                                s32 emitter = field<s32>(emitters, j * 8 + 0x4);
                                if (field<s32>(emitter, 0x31C) == 0x7FFFFFFF || field<s32>(emitter, 0x2CC) == 0x7FFFFFFF) break;
                                j++;
                                if (emitterNum <= j) goto LB1;
                            }
                            asset->mIsLoop = 1;
                            assetSet->mHasLoop = 1;
                        }
                    }
                LB1:;
                    if (field<u8>(asset, 0x3A) != 0) {
                        asset->mIsLoop = 1;
                        assetSet->mHasLoop = 1;
                    }
                    if (asset->mEmitterSetId - 0xFF00 == 0xFF) mSystem->addError(2, mNode, "eset:%s", &names[emitterSetName]);
                    assetIndex++;
                }
                nextSetIndex = setIndex + 1;
                setIndex = nextSetIndex;
            } while (mHeader->mSetNum > nextSetIndex);
        }
        for (s32 k = 0; mHeader->mActionNum > k; k++) {
            xlink::ResActionELink* actions = mActions;
            s32 actionOffset = k * 3;
            s32 action = (s32)((u8*)actions + actionOffset * 4);
            field<s32>(action, 0x4) = (s32)&mNames[field<s32>(actions, actionOffset * 4)];
            s32 triggerIndex = field<s16>(action, 0x8);
            while (field<s16>(action, 0xA) >= triggerIndex) {
                xlink::ResTriggerELink* trigger = &mTriggers[triggerIndex];
                triggerIndex++;
                trigger->mSetName = &mNames[trigger->unk8];
            }
        }
    } else {
        mSystem->addError(7, NULL, "current:%d data:%d", 9, version);
        mHeader = (xlink::ResUserHeaderELink*)data_007161D8;
    }
}

xlink::UserResourceELink::UserResourceELink(xlink::UserResourceNodeELink* node, xlink::SystemELink* system)
{
    mHeader = (xlink::ResUserHeaderELink*)data_007161D8;
    unk4 = (s32)data_007161D8;
    mNode = node;
    mSystem = system;
}
