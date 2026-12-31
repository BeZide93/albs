#pragma once

#include "Sound/BasicSound.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { namespace internal { class WaveSound; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoaderArg; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundStartInfo; } } } }

// 0x1e4 bytes, as far as is known
class nw::snd::internal::WaveSound : public nw::snd::internal::BasicSound
{
public:
    WaveSound(nw::snd::internal::WaveSoundInstanceManager* instanceManager); // 0041DFB4
    ~WaveSound(); // 0041DFEC
    virtual void* getRuntimeTypeInfo(); // 0056F3D8 v00
    virtual void initialize(); // 0041DD4C v0C
    virtual void finalize(); // 0041DF54 v10
    virtual bool isPrepared(); // 0056F3A4 v14
    virtual bool isAttachedTempSpecialHandle(); // 0041DEDC v18
    virtual void detachTempSpecialHandle(); // 0041DED0 v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 0041DED4 v20
    virtual void onUpdatePlayerPriority(); // 0041DE44 v24
    virtual void onUpdateParam(); // 0041DD70 v2C
    void prepare(void* waveSoundFile, void* waveFile, nw::snd::internal::driver::WaveSoundStartInfo* startInfo, u8 waveType); // 0041DEEC
    void registerDataLoadTask(nw::snd::internal::driver::WaveSoundLoaderArg* loaderArg, nw::snd::internal::driver::WaveSoundStartInfo* startInfo); // 0041DD74
    void setChannelPriority(u8 priority, bool isReleasePriorityFix); // 0041DDF4

    nw::snd::SoundHandle* mTempSpecialHandle; // 114
    nw::snd::internal::WaveSoundInstanceManager* mInstanceManager; // 118
    bool mIsInitialized; // 11C
    bool mIsPrepared; // 11D
    u8 unk11E[0x2];
    nw::snd::internal::driver::WaveSoundPlayer mPlayer; // 120
};
