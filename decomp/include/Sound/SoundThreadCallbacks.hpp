#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Types.hpp"

namespace nn { namespace os { class Tick; } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThread; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadLoadRecord; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadPlayerCallback; } } } }

// 0x208 bytes, as far as is known
class nw::snd::internal::driver::SoundThread
{
public:
    void unregisterUpdateCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback); // 00111EE4
    void initialize(); // 00414FE8
    void setProfileBuffer(s32 buffer, s32 num); // 00415460
    bool create(s32 stack, s32 stackSize, s32 priority, s32 auxStack, s32 auxStackSize, s32 auxPriority, s32 core, bool isProfiling); // 004154B4
    void clearProfileBuffer(); // 004155F0
    void destroy(); // 004156BC
    void finalize(); // 004156E8
    nw::snd::internal::driver::SoundThread* construct(); // 00415750
    void calcFrame(); // 004150C4
    void recordProfile(nn::os::Tick* ticks); // 0041522C
    static void frameCallback(nw::snd::internal::driver::SoundThread* thread); // 00415048
    static void userCallback(nw::snd::internal::driver::SoundThread* thread); // 00415624
    static nw::snd::internal::driver::SoundThread* getInstance(); // 00414FF0
    void registerPlayerCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback); // 00415658
    void unregisterPlayerCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback); // 0041568C
    void registerUpdateCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback); // 00415644

    s64 mTotalTicks; // 0
    s32 mProfiledFrameCount; // 8
    s32 mTotalDspCycles; // C
    f32 mMaxLoad; // 10
    f32 mTotalLoad; // 14
    s32 mLoadHistogram[101]; // 18
    s32 mLoadSampleCount; // 1AC
    s32 mInvalidLoadCount; // 1B0
    bool mIsLoadMeasured; // 1B4
    u8 unk1B5[0x3];
    s32 mProfileBuffer; // 1B8
    s32 mProfileCapacity; // 1BC
    s32 mProfileCount; // 1C0
    nn::os::CriticalSection mLock; // 1C4
    nw::ut::internal::LinkListImpl mPlayerCallbackList; // 1D0
    nw::ut::internal::LinkListImpl mUpdateCallbacks; // 1DC
    s32 mUserCallback; // 1E8
    s32 mUserCallbackArg; // 1EC
    s32 mCore; // 1F0
    bool mIsCreated; // 1F4
    u8 unk1F5[0x1];
    bool mIsProfiling; // 1F6
    bool mIsFinishing; // 1F7
    nw::snd::internal::driver::SoundThreadLoadRecord* mLoadRecords; // 1F8
    u8 unk1FC[0x4];
    s32 mLoadRecordCapacity; // 200
    s32 mLoadRecordCount; // 204
};
