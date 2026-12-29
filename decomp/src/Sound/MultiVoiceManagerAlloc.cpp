#include "Sound/MultiVoiceManagerAlloc.hpp"

#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

nw::snd::internal::driver::MultiVoice* nw::snd::internal::driver::MultiVoiceManager::alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg)
{
    if (mVoiceNum - mVoiceLimit >= (s32)mFreeList.mCount) {
        if ((s32)mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* lowestNode = mPriorityList.mNode.mNext;
            if (field<s32>(lowestNode, -0x18) <= priority) {
                s32 oldVoiceNum = field<s32>(lowestNode, -0x50);
                s32 oldCallback = field<s32>(lowestNode, -0x4C);
                s32 oldCallbackArg = field<s32>(lowestNode, -0x48);
                ((nw::snd::internal::driver::MultiVoice*)((u8*)lowestNode + -0x58))->stop();
                ((nw::snd::internal::driver::MultiVoice*)((u8*)lowestNode + -0x58))->free();
                if (oldCallback != 0) ((void (*)(s32, s32, s32))oldCallback)((s32)((u8*)lowestNode + -0x58), 2, oldCallbackArg);
                if (oldVoiceNum != 0) goto L25;
            }
        }
        return NULL;
    }
L25:;
    nw::snd::internal::driver::MultiVoice* voice = (nw::snd::internal::driver::MultiVoice*)((u8*)mFreeList.mNode.mNext + -0x58);
    nw::snd::internal::driver::MultiVoice* result = (nw::snd::internal::driver::MultiVoice*)voice->alloc(voiceNum, priority, callback, callbackArg);
    if (result) {
        voice->mPriority = (u8)priority;
        insertByPriority(voice);
        result = voice;
    }
    return result;
}
