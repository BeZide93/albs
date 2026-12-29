#include "Sound/WaveSoundInstanceManager.hpp"

#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/WaveSound.hpp"
#include "Types.hpp"

void nw::snd::internal::WaveSound::initialize()
{
    nw::snd::internal::BasicSound::initialize();
    mTempSpecialHandle = NULL;
    mIsInitialized = true;
    mIsPrepared = false;
}

void nw::snd::internal::WaveSound::onUpdateParam()
{

}

void nw::snd::internal::WaveSound::onUpdatePlayerPriority()
{
    nw::snd::internal::WaveSoundInstanceManager* instanceManager = mInstanceManager;
    s32 priority = usat<7>(mPriority + mAmbientParam.mPriority);
    instanceManager->mPriorityList.erase(&mPriorityLink);
    nw::ut::internal::LinkListNode* next = instanceManager->mPriorityList.mNode.mNext;
    while (next != &instanceManager->mPriorityList.mNode) {
        s32 otherPriority = field<s32>(next, -0xA4) + field<u8>(next, -0x5B);
        if (otherPriority > 0x7F) {
            otherPriority = 0x7F;
        } else if (otherPriority < 0) {
            otherPriority = 0;
        }
        if (otherPriority > priority) break;
        next = next->mNext;
    }
    instanceManager->mPriorityList.insert(next, &mPriorityLink);
}

void nw::snd::internal::WaveSound::detachTempSpecialHandle()
{

}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::WaveSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::WaveSound::isAttachedTempSpecialHandle()
{
    s32 tempSpecialHandle = (s32)mTempSpecialHandle;
    if (tempSpecialHandle != 0) tempSpecialHandle = 1;
    return tempSpecialHandle;
}

void nw::snd::internal::WaveSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    mIsPrepared = false;
    nw::snd::internal::BasicSound::finalize();
    nw::snd::internal::WaveSoundInstanceManager* instanceManager = mInstanceManager;
    instanceManager->mPriorityList.erase(&mPriorityLink);
    finalize();
    instanceManager->mFreeList.insert(&instanceManager->mFreeList.mNode, &mPriorityLink);
}

nw::snd::internal::WaveSound::WaveSound(nw::snd::internal::WaveSoundInstanceManager* instanceManager)
{
    mInstanceManager = instanceManager;
    mIsInitialized = false;
    mIsPrepared = false;
}

nw::snd::internal::WaveSound::~WaveSound()
{
}

bool nw::snd::internal::WaveSound::isPrepared()
{
    if (!mIsPrepared && (!mPlayerAvailableFlag || mPlayer.mPrepareState < 3)) return false;
    return true;
}
