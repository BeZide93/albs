#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoiceManager; } } } }

// The voices in use, sorted by priority, and the free ones.
// 0x24 bytes, as far as is known
class nw::snd::internal::driver::MultiVoiceManager
{
public:
    void initialize(nw::snd::internal::driver::MultiVoice* voices, s32 size); // 004198AC
    static nw::snd::internal::driver::MultiVoiceManager* getInstance(); // 00419924
    void insertByPriority(nw::snd::internal::driver::MultiVoice* voice); // 0041998C
    void updateAll(); // 004199E8
    s32 getRequiredMemorySize(s32 voiceNum); // 00419A74
    void changePriority(nw::snd::internal::driver::MultiVoice* voice); // 00419A80
    void requestSync(s32 flags); // 00419AF4
    s32 dropLowestPriorityVoice(s32 priority); // 00419B40
    void finalize(); // 00419BB0
    nw::snd::internal::driver::MultiVoice* alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg); // 004197B8
    void free(nw::snd::internal::driver::MultiVoice* voice); // 00419C50
    s32 getVoiceNum(); // 0056D550

    bool mIsInitialized; // 0
    u8 unk1[0x3];
    nw::ut::internal::LinkListImpl mPriorityList; // 4
    nw::ut::internal::LinkListImpl mFreeList; // 10
    s32 mVoiceNum; // 1C
    s32 mVoiceLimit; // 20
};
