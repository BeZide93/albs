#pragma once

#include "Sound/BasicSound.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SequenceSoundHandle; } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundInstanceManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundFileSet; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoaderArg; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundStartInfo; } } } }

// 0x2d4 bytes, as far as is known
class nw::snd::internal::SequenceSound : public nw::snd::internal::BasicSound
{
public:
    SequenceSound(nw::snd::internal::SequenceSoundInstanceManager* manager); // 0041062C
    ~SequenceSound(); // 00410664
    virtual void* getRuntimeTypeInfo(); // 0056A238 v00
    virtual void initialize(); // 00410238 v0C
    virtual void finalize(); // 004105CC v10
    virtual bool isPrepared(); // 0056A204 v14
    virtual bool isAttachedTempSpecialHandle(); // 0041043C v18
    virtual void detachTempSpecialHandle(); // 0040C584 v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer(); // 00410434 v20
    virtual void onUpdatePlayerPriority(); // 004103A8 v24
    virtual void onUpdateParam(); // 0041025C v2C
    void setTempoRatio(f32 ratio); // 00410260
    void setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTracks, nw::snd::internal::SequenceNoteOnCallback* callback, u8 channelPriority, bool isReleasePriorityFix, void* userProcCallback, void* userProcCallbackArg); // 0041044C
    void prepare(nw::snd::internal::driver::SequenceSoundFileSet* files, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo); // 004104C4
    void registerDataLoadTask(nw::snd::internal::driver::SequenceSoundLoaderArg* loaderArg, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo); // 00410300

    nw::snd::SequenceSoundHandle* mTempSpecialHandle; // 114
    nw::snd::internal::SequenceSoundInstanceManager* mManager; // 118
    bool mIsInitialized; // 11C
    bool mIsPrepareCalled; // 11D
    bool mHasStartOffset; // 11E
    u8 mStartOffsetType; // 11F
    s32 mStartOffset; // 120
    nw::snd::internal::driver::SequenceSoundPlayer mPlayer; // 124
};
