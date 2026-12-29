#include "Sound/SequenceSoundInstanceManager.hpp"

#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SequenceSound.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::internal::SequenceSound::detachTempSpecialHandle()
{
    mTempSpecialHandle->detachSound();
}

void nw::snd::internal::SequenceSound::initialize()
{
    nw::snd::internal::BasicSound::initialize();
    mTempSpecialHandle = NULL;
    mIsInitialized = true;
    mIsPrepareCalled = false;
}

void nw::snd::internal::SequenceSound::onUpdateParam()
{

}

void nw::snd::internal::SequenceSound::setTempoRatio(f32 ratio)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_SequenceTempoRatio;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    (f32&)command->unk14 = ratio;
    instance->pushCommand(command);
}

// Command 0x14 of the sound thread: sets a variable that all sequences share.
void nw::snd::SequenceSoundHandle::writeGlobalVariable(s32 index, s32 value)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(8);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_SequenceGlobalVariable;
    command->unk18 = flt(index);
    command->unk1C = flt(value);
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::onUpdatePlayerPriority()
{
    nw::snd::internal::SequenceSoundInstanceManager* manager = mManager;
    s32 priority = usat<7>(mPriority + mAmbientParam.mPriority);
    manager->mPriorityList.erase(&mPriorityLink);
    nw::ut::internal::LinkListNode* next = manager->mPriorityList.mNode.mNext;
    while (next != &manager->mPriorityList.mNode) {
        s32 otherPriority = field<s32>(next, -0xA4) + field<u8>(next, -0x5B);
        if (otherPriority > 0x7F) {
            otherPriority = 0x7F;
        } else if (otherPriority < 0) {
            otherPriority = 0;
        }
        if (otherPriority > priority) break;
        next = next->mNext;
    }
    manager->mPriorityList.insert(next, &mPriorityLink);
}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::SequenceSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::SequenceSound::isAttachedTempSpecialHandle()
{
    s32 tempSpecialHandle = (s32)mTempSpecialHandle;
    if (tempSpecialHandle != 0) tempSpecialHandle = 1;
    return tempSpecialHandle;
}

void nw::snd::internal::SequenceSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    mIsPrepareCalled = false;
    nw::snd::internal::BasicSound::finalize();
    nw::snd::internal::SequenceSoundInstanceManager* manager = mManager;
    manager->mPriorityList.erase(&mPriorityLink);
    finalize();
    manager->mFreeList.insert(&manager->mFreeList.mNode, &mPriorityLink);
}

nw::snd::internal::SequenceSound::SequenceSound(nw::snd::internal::SequenceSoundInstanceManager* manager)
{
    mManager = manager;
    mIsInitialized = false;
    mIsPrepareCalled = false;
}

nw::snd::internal::SequenceSound::~SequenceSound()
{
}

bool nw::snd::internal::SequenceSound::isPrepared()
{
    if (!mIsPrepareCalled && (!mPlayerAvailableFlag || mPlayer.mPrepareState < 3)) return false;
    return true;
}
