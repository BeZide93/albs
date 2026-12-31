#include "Sound/EventSLinkStart.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Heap/Heap.hpp"
#include "Library/Sound/BoneSLink.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

SoundEventState xlink::EventSLink::start()
{
    s32 startResult;
    s32 callbackArg[4];
    SoundSource* soundSource;
    s32 isStarted;
    s32 nextState;
    startResult = 0x15;
    if (!mSoundSource) {
        SoundSourceFactory* host = mUser->mHost;
        soundSource = host->create();
        mSoundSource = soundSource;
    } else {
        mSoundHandle.stop(0);
        soundSource = mSoundSource;
    }
    if (soundSource) {
        s32 soundId = mLocator.mSoundId;
        if (soundId != -1) {
            if (mIsHeld <= 0) {
                isStarted = soundSource->startSound(&mSoundHandle, soundId, &startResult);
            } else {
                isStarted = soundSource->holdSound(&mSoundHandle, soundId, &startResult);
            }
            if (isStarted != 0) {
                if (startResult != 0 && mIsHeld <= 0) {
                    nextState = 2;
                } else {
                    updatePosition();
                    if (mSoundHandle.isAttachedSound()) {
                        nw::snd::internal::BasicSound* sound = mSoundHandle.mSound;
                        f32 volume = mVolume;
                        if (sound) sound->moveVolume(0, volume);
                        nw::snd::internal::BasicSound* sound2 = mSoundHandle.mSound;
                        f32 pitch = mPitch;
                        if (sound2) sound2->mExtPitch = pitch;
                        nw::snd::internal::BasicSound* sound3 = mSoundHandle.mSound;
                        f32 lowPassFilter = mLowPassFilter;
                        if (sound3) sound3->mLowPassFilterFrequency = lowPassFilter;
                    }
                    field<s32>(callbackArg, 0x0) = 0;
                    field<s32>(callbackArg, 0x4) = 0;
                    field<s32>(callbackArg, 0x8) = 0;
                    field<s32>(callbackArg, 0xC) = 0;
                    xlink::UserInstanceSLink* user = mUser;
                    S_00110EE8_24* callback = user->mSystem->mCallback;
                    if (callback) {
                        field<s32>(callbackArg, 0x0) = (s32)&mLocator;
                        field<s32>(callbackArg, 0x4) = (s32)user;
                        field<s32>(callbackArg, 0x8) = (s32)&mSoundHandle;
                        field<s32>(callbackArg, 0xC) = (s32)this;
                        vcall<void>(callback, 0x4, (s32)callbackArg);
                    }
                    nextState = 3;
                }
                return (SoundEventState)nextState;
            }
        }
    }
    return cSoundEventState_Ended;
}

void xlink::EventSLink::updatePosition()
{
    sead::Vector3f position;
    f32 x;
    SoundSource* soundSource = mSoundSource;
    if (soundSource) {
        xlink::ResAssetSLink* asset = mLocator.mAsset;
        if (asset) {
            xlink::UserInstanceSLink* user = mUser;
            xlink::BoneSLink* bones = user->mBones;
            if (bones) {
                s32 boneNum = user->mBoneNum;
                s32 i = 0;
                for (;;) {
                    if (boneNum <= i) goto L24;
                    if (bones[i].mAssetIndex == asset->mIndex) break;
                    i++;
                }
                sead::Matrix34f* matrix = bones[i].mMatrix;
                position.x = matrix->m[0][3];
                position.y = matrix->m[1][3];
                position.z = matrix->m[2][3];
                SoundSource* soundSource2 = mSoundSource;
                soundSource2->setPosition(&position);
                return;
            }
        }
    L24:;
        xlink::UserInstanceSLink* user2 = mUser;
        sead::Vector3f* rootPosition = user2->mRootPosition;
        if (rootPosition) {
            soundSource->setPosition(rootPosition);
            return;
        }
        sead::Matrix34f* rootMatrix = user2->mRootMatrix;
        position.x = rootMatrix->m[0][3];
        position.y = rootMatrix->m[1][3];
        position.z = rootMatrix->m[2][3];
        SoundSource* soundSource3 = mSoundSource;
        soundSource3->setPosition(&position);
    }
}

xlink::EventSLink::EventSLink()
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mLocator.unk0 = 0;
    mLocator.mAsset = NULL;
    mLocator.mTrigger = NULL;
    mLocator.mSoundId = -1;
    mLocator.mKind = 0;
    mUser = NULL;
    mSoundSource = NULL;
    mState = cSoundEventState_Free;
    mId = 0;
    unk40 = 0;
    mSoundHandle.mSound = NULL;
}

xlink::UserInstanceSLink* xlink::SystemSLink::createUser(xlink::CreateArgSLink* arg, sead::Heap* heap)
{
    xlink::UserInstanceSLink* user;
    sead::Heap* userHeap = heap;
    if (!userHeap) userHeap = sead::Heap::getCurrent();
    s32 userResourcesOffset = mUserResourcesOffset;
    const char* name = arg->mName;
    void* resourceNode = (u8*)mUserResources.mStartEnd.mNext + -userResourcesOffset;
    while ((u32)(s32)resourceNode != (u32)(s32)((u8*)this + -mUserResourcesOffset + 0x4)) {
        if ((u32)field<s32>(resourceNode, 0x28) != (u32)(s32)userHeap || func_0010FBAC((const char*)field<s32>(resourceNode, 0x8), name) != 0) {
            resourceNode = (void*)(field<s32>(resourceNode, userResourcesOffset + 0x4) - userResourcesOffset);
            continue;
        }
        if (!resourceNode) break;
    L37:;
        user = new (userHeap, 4) xlink::UserInstanceSLink(arg, this, (xlink::UserResourceNodeSLink*)resourceNode, userHeap);
        ((sead::ListNode*)((u8*)resourceNode + 0x10))->insertFront((sead::ListNode*)((u8*)user + field<s32>(resourceNode, 0x1C)));
        field<s32>(resourceNode, 0x18)++;
        return user;
    }
    resourceNode = new (userHeap, 4) xlink::UserResourceNodeSLink(arg->mName, userHeap, this);
    mUserResources.mStartEnd.insertFront((sead::ListNode*)((u8*)resourceNode + mUserResourcesOffset));
    mUserResources.mCount++;
    goto L37;
}
