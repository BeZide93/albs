#include "Effect/UserInstanceELink.hpp"

#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/Sound/BoneELink.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void func_004A1D4C();

void xlink::UserInstanceELink::killAll()
{
    s32 offset = mEvents.mOffset;
    xlink::EventELink* eventELink = (xlink::EventELink*)((u8*)mEvents.mStartEnd.mNext + -offset);
    while ((u32)(s32)eventELink != (u32)(s32)((u8*)this + -mEvents.mOffset + 0x44)) {
        eventELink->mFlags = eventELink->mFlags & ~0x44 | 8;
        eventELink->killEmitterSet();
        eventELink->mUser = NULL;
        eventELink = (xlink::EventELink*)(field<s32>(eventELink, offset + 0x4) - offset);
    }
    ((sead::ListImpl*)&mEvents)->clear();
    for (s32 i = 0; mActionSlotNum > i; i++) {
        func_004A1AD4((s32*)&mActionSlots[i]);
    }
}

void xlink::UserInstanceELink::searchAndEmit(xlink::HandleELink* out, xlink::UserInstanceELink* user, const char* name)
{
    xlink::LocatorELink locatorELink;
    xlink::ResAssetSetELink* resAssetSetELink = user->mResource->mResource->searchSet(name);
    if (resAssetSetELink) {
        locatorELink.mSet = resAssetSetELink;
    } else {
        locatorELink.mSet = NULL;
    }
    locatorELink.mAsset = NULL;
    locatorELink.mTrigger = NULL;
    locatorELink.mActionSlot = NULL;
    xlink::UserInstanceELink::emit(out, user, &locatorELink, user->mConditions[0], user->mConditions[1], user->mConditions[2]);
}

void xlink::UserInstanceELink::setUp(sead::Heap* heap)
{
    for (s32 i = 0; mActionSlotNum > i; i++) {
        mActionSlots[i].reset(this);
    }
    mResource->setUp(mSystem->mResourceBuffer);
    mBones = (xlink::BoneELink*)operator new[](mResource->mResource->mHeader->mAssetNum << 3, heap, 4);
    s32 triggerNum = mResource->mResource->mHeader->mTriggerNum;
    void* p = operator new[](triggerNum << 4, heap, 4);
    if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_004A1D4C, 16, triggerNum);
    mTriggerStates = (xlink::TriggerStateELink*)p;
    setUpBones();
}

void xlink::UserInstanceELink::setActionFrame(s32 frame, s32 slot)
{
    mActionSlots[slot].mFrame = frame;
}

void xlink::UserInstanceELink::fadeAll()
{
    sead::ListNode* next = mEvents.mStartEnd.mNext;
    s32 offset = mEvents.mOffset;
    for (;;) {
        xlink::EventELink* eventELink = (xlink::EventELink*)((u8*)next + -offset);
        if ((u32)(s32)eventELink == (u32)(s32)((u8*)this + -mEvents.mOffset + 0x44)) break;
        eventELink->fade();
        next = (sead::ListNode*)field<s32>(eventELink, offset + 0x4);
    }
    for (s32 i = 0; mActionSlotNum > i; i++) {
        func_004A1AD4((s32*)&mActionSlots[i]);
    }
}

xlink::TriggerStateELink::TriggerStateELink()
{
    mHandle.mEvent = NULL;
}

// Finds the joints that the effects and triggers name; without a name they are at the root.
void xlink::UserInstanceELink::setUpBones()
{
    xlink::BoneELink* bone;
    xlink::ResUserHeaderELink* header;
    s32 needsPosition = 0;
    s32 assetIndex = 0;
    xlink::UserResourceELink* resource = mResource->mResource;
    if (!mRootMatrix) mRootMatrix = &sIdentityMatrix;
    if (resource->mHeader->mAssetNum > 0) {
        do {
            xlink::ResAssetELink* asset = &resource->mAssets[assetIndex];
            bone = &mBones[assetIndex];
            const char* boneName = &resource->mNames[asset->mBoneName];
            if (*boneName == 0) {
                bone->mPosition = mRootTranslation;
                bone->mMatrix = mRootMatrix;
                if (asset->mIsFollow != 0) needsPosition = 1;
            } else {
                EventPlayerHost* host = mHost;
                f32* jointMatrix = host->getJointMatrix(boneName);
                bone->mMatrix = (sead::Matrix34f*)jointMatrix;
                bone->mPosition = NULL;
                if (!jointMatrix) {
                    mSystem->addError(3, mResource, "bone:%s", boneName);
                    bone->mPosition = mRootTranslation;
                    bone->mMatrix = mRootMatrix;
                }
            }
            assetIndex++;
            header = resource->mHeader;
            if (asset->unk32 == 1) needsPosition = 1;
        } while (header->mAssetNum > assetIndex);
        if (needsPosition != 0 && !mGivenRootMatrix && !mRootTranslation) mSystem->addError(5, mResource, "");
    }
    for (s32 i = 0; resource->mHeader->mTriggerNum > i; i++) {
        xlink::TriggerStateELink* triggerState = &mTriggerStates[i];
        const char* triggerBoneName = &resource->mNames[resource->mTriggers[i].mBoneName];
        if (*triggerBoneName == 0) {
            triggerState->mBoneMatrix = NULL;
        } else {
            EventPlayerHost* host2 = mHost;
            f32* triggerMatrix = host2->getJointMatrix(triggerBoneName);
            triggerState->mBoneMatrix = (sead::Matrix34f*)triggerMatrix;
            if (!triggerMatrix) mSystem->addError(3, mResource, "bone:%s", triggerBoneName);
        }
    }
}
