#pragma once

#include "Library/Sound/CurveLfoParam.hpp"
#include "Library/Sound/WaveSoundPlayer_44.hpp"
#include "Library/Sound/WaveSoundPlayer_50.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/WaveSoundLoadInfo.hpp"
#include "Sound/WaveSoundPlayerUpdate.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoader; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoaderManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundPlayer; } } } }

// 0xc4 bytes, as far as is known
class nw::snd::internal::driver::WaveSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::WaveSoundPlayer_44, public nw::snd::internal::driver::WaveSoundPlayer_50
{
public:
    WaveSoundPlayer(); // 00419464
    ~WaveSoundPlayer(); // 004194F4
    virtual void initialize(); // 00418B18 v08
    virtual void finalize(); // 00419344 v0C
    virtual void start(); // 00418FF8 v10
    virtual void stop(); // 00418F7C v14
    virtual void pause(bool isPaused); // 00418FBC v18
    virtual void invalidateData(void* start, void* end); // v1C
    virtual void onUpdateFrame(); // v20
    virtual void onBeginFrame() {} // never called: not in the game, v24
    void updateChannel(); // 00418D38
    void requestLoad(nw::snd::internal::driver::WaveSoundStartInfo* startInfo, nw::snd::internal::driver::WaveSoundLoadInfo* loadInfo); // 00418B94
    bool startChannel(); // 00418BDC
    static void channelCallback(nw::snd::internal::driver::Channel* dropChannel, s32 status, nw::snd::internal::driver::WaveSoundPlayer* player); // 00418F60
    void update(); // 0041900C
    void prepare(nw::snd::internal::driver::WaveSoundStartInfo* startInfo, nw::snd::internal::driver::WaveSoundFileSet* fileSet); // 00419288

    nw::ut::internal::LinkListNode mPlayerCallbackLink; // 54
    bool mIsChannelStarted; // 5C
    bool mIsReleasePriorityFix; // 5D
    u8 mPriority; // 5E
    s8 mWaveType; // 5F
    f32 mPanRange; // 60
    void* mWaveSoundFile; // 64
    void* mWaveFile; // 68
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 6C
    nw::snd::internal::CurveLfoParam mLfoParam; // 78
    nw::snd::internal::WaveSoundPlayParam mParam; // 88
    nw::snd::internal::driver::Channel* mChannel; // 9C
    u8 mPrepareState; // A0
    bool mIsInitialized; // A1
    bool mIsCallbackRegistered; // A2
    u8 unkA3[0x1];
    nw::snd::internal::driver::WaveSoundLoaderManager* mLoaderManager; // A4
    nw::snd::internal::driver::WaveSoundLoader* mLoader; // A8
    nw::snd::internal::driver::WaveSoundLoadInfo mLoadInfo; // AC
};
