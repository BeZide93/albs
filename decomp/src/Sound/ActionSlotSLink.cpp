#include "Sound/ActionSlotSLink.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Heap/Heap.hpp"
#include "Library/Sound/BoneSLink.hpp"
#include "Raw.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "Types.hpp"

void xlink::ActionSlotSLink::calc(xlink::UserInstanceSLink* user)
{
    xlink::HandleSLink handleSLink6;
    xlink::HandleSLink handleSLink5;
    xlink::HandleSLink handleSLink4;
    xlink::HandleSLink handleSLink3;
    xlink::HandleSLink handleSLink2;
    xlink::HandleSLink handleSLink;
    s32 isHold;
    const char* name;
    u16 flags;
    xlink::ResActionSLink* action = mAction;
    if (action) {
        s32 frame = mFrame;
        u8* triggerFlags = user->mTriggerFlags;
        xlink::UserResourceSLink* resource = user->mResource->mResource;
        if (mLastFrame > frame) mLastFrame = frame - 1;
        s32 triggerIndex = action->mFirstTrigger;
        if (action->mLastTrigger >= triggerIndex) {
            do {
                xlink::ResTriggerSLink* trigger = &resource->mTriggers[triggerIndex];
                s32 currentFrame = mFrame;
                s32 startFrame = trigger->mStartFrame;
                if (startFrame <= currentFrame) {
                    s32 endFrame = trigger->mEndFrame;
                    if (endFrame < 0 || currentFrame < endFrame) {
                        u16 flags2 = trigger->mFlags;
                        if ((flags2 & 8) != 0) {
                            isHold = flags2 & 8;
                            if ((flags2 & 16) != 0) goto L2B;
                        } else {
                            if (mLastFrame >= startFrame) goto L5C;
                            if ((flags2 & 1) != 0) {
                                if (triggerFlags[triggerIndex] != 0) goto L5C;
                                isHold = flags2 & 8;
                                if ((flags2 & 16) != 0) goto L2B;
                            } else {
                                isHold = flags2 & 8;
                                if ((flags2 & 16) != 0) goto L2B;
                            }
                        }
                        name = trigger->mAssetSet->mName;
                        if (isHold == 0) {
                            xlink::UserInstanceSLink::emit(&handleSLink3, user, name, trigger);
                            goto L41;
                        }
                        xlink::UserInstanceSLink::hold(&handleSLink4, user, name, trigger);
                        goto L41;
                    L2B:;
                        if (isHold == 0) {
                            xlink::UserInstanceSLink::emit(&handleSLink5, user, trigger);
                        } else {
                            xlink::UserInstanceSLink::hold(&handleSLink6, user, trigger);
                        }
                    L41:;
                        triggerFlags[triggerIndex] = 1;
                        goto L5C;
                    }
                }
                flags = trigger->mFlags;
                if ((flags & 8) != 0 && triggerFlags[triggerIndex] != 0) {
                    if ((flags & 16) == 0) {
                        xlink::UserInstanceSLink::hold(&handleSLink, user, trigger->mAssetSet->mName, trigger);
                    } else {
                        xlink::UserInstanceSLink::hold(&handleSLink2, user, trigger);
                    }
                }
            L5C:;
                s32 endFrame2 = trigger->mEndFrame;
                if (mLastFrame < endFrame2 && mFrame >= endFrame2) user->fadeTrigger(trigger);
                triggerIndex++;
            } while (mAction->mLastTrigger >= triggerIndex);
        }
    }
    mLastFrame = mFrame;
}

xlink::ActionSlotSLink::ActionSlotSLink()
{
    mFrame = -1;
    mAction = NULL;
    mLastFrame = -1;
}

void xlink::UserInstanceSLink::setUp(sead::Heap* heap)
{
    xlink::ResUserHeaderSLink* resUserHeaderSLink = mSystem->mResourceBuffer->searchSoundUser(mResource->mUserName);
    mResource->mResource->setHeader(resUserHeaderSLink);
    setUpBones(heap);
}

void xlink::UserInstanceSLink::setUpBones(sead::Heap* heap)
{
    s32 maxBoneNum = mResource->mResource->countBones();
    if (maxBoneNum > 0) {
        s32 boneNum = 0;
        mBones = (xlink::BoneSLink*)operator new[](maxBoneNum << 3, heap, 4);
        mBoneNum = maxBoneNum;
        s32 assetIndex = boneNum;
        if (mResource->mResource->mHeader->mAssetNum > 0) {
            do {
                const char* boneName_ = mResource->mResource->getBoneName(assetIndex);
                if (boneName_) {
                    mBones[boneNum].mAssetIndex = assetIndex;
                    SoundSourceFactory* host = mHost;
                    s32 bone = boneNum;
                    boneNum++;
                    mBones[bone].mMatrix = host->getMatrix(boneName_);
                }
                assetIndex++;
            } while (mResource->mResource->mHeader->mAssetNum > assetIndex);
        }
    }
    mTriggerFlags = (u8*)operator new[](mResource->mResource->mHeader->mTriggerNum, heap, 4);
    for (s32 j = 0; mResource->mResource->mHeader->mTriggerNum > j; j++) {
        mTriggerFlags[j] = 0;
    }
}

void xlink::UserInstanceSLink::searchAndEmit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name)
{
    s32 locatorSLink[6];
    ((xlink::LocatorSLink*)locatorSLink)->unk0 = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mSoundId = -1;
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->mKind = 0;
    ((xlink::LocatorSLink*)locatorSLink)->mAsset = user->mResource->mResource->searchAsset(name, user->mCondition0, user->mCondition1);
    ((xlink::LocatorSLink*)locatorSLink)->mTrigger = NULL;
    ((xlink::LocatorSLink*)locatorSLink)->updateKind();
    xlink::UserInstanceSLink::emit(out, user, ((xlink::LocatorSLink*)locatorSLink));
}

void xlink::UserInstanceSLink::setActionFrame(s32 frame, s32 slot)
{
    mActionSlots[slot].mFrame = frame;
}
