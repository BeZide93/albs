#include "Sound/SoundThreadFrame.hpp"

#include "Library/SndSoundThreadTick.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/SoundThreadProfile.hpp"
#include "Sound/SoundUtil.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThread::frameCallback(nw::snd::internal::driver::SoundThread* thread)
{
    nn::os::Tick tick;
    nn::os::Tick currentTick;
    if (thread->mIsProfiling == 1) {
        field<s32>(&tick, 0x0) = 0;
        field<s32>(&tick, 0x4) = 0;
        currentTick = nn::snd::getSoundThreadTick();
        tick = currentTick;
        s32 profileCount = thread->mProfileCount;
        if (profileCount < thread->mProfileCapacity) {
            copy<2>((void*)(thread->mProfileBuffer + (profileCount << 3)), &tick);
            thread->mProfileCount++;
        }
        thread->recordProfile(&tick);
    }
    thread->calcFrame();
}

void nw::snd::internal::driver::SoundThread::calcFrame()
{
    mLock.enter();
    nw::ut::internal::LinkListNode* next = mPlayerCallbackList.mNode.mNext;
    while (next != &mPlayerCallbackList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        s32 v3 = field<s32>(next, -0x4);
        next = next->mNext;
        ((void (*)(s32))field<s32>(v3, 0x8))((s32)((u8*)linkListNode + -0x4));
    }
    nw::ut::internal::LinkListNode* next2 = mUpdateCallbacks.mNode.mNext;
    while (next2 != &mUpdateCallbacks.mNode) {
        nw::ut::internal::LinkListNode* linkListNode2 = next2;
        s32 v6 = field<s32>(next2, -0x4);
        next2 = next2->mNext;
        ((void (*)(s32))field<s32>(v6, 0xC))((s32)((u8*)linkListNode2 + -0x4));
    }
    sHardwareManager.update();
    nw::snd::internal::DriverCommandManager::getInstance()->processCommand();
    nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->processCommand();
    nw::ut::internal::LinkListNode* next3 = mUpdateCallbacks.mNode.mNext;
    while (next3 != &mUpdateCallbacks.mNode) {
        nw::ut::internal::LinkListNode* linkListNode3 = next3;
        s32 v15 = field<s32>(next3, -0x4);
        next3 = next3->mNext;
        ((void (*)(s32))field<s32>(v15, 0x8))((s32)((u8*)linkListNode3 + -0x4));
    }
    nw::snd::internal::driver::ChannelManager::getInstance()->updateAll();
    nw::snd::internal::Util::calcRandom();
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->updateAll();
    nw::ut::internal::LinkListNode* next4 = mPlayerCallbackList.mNode.mNext;
    while (next4 != &mPlayerCallbackList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode4 = next4;
        s32 v24 = field<s32>(next4, -0x4);
        next4 = next4->mNext;
        ((void (*)(s32))field<s32>(v24, 0xC))((s32)((u8*)linkListNode4 + -0x4));
    }
    mLock.leave();
}
