#pragma once

#include "Sound/MmlArgType.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrack; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }

// Reads the byte commands of a sequence file for one track: notes, waits, jumps, calls, loops, variables and settings.
// 0x4 bytes, as far as is known
class nw::snd::internal::driver::MmlParser
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void commandProc(nw::snd::internal::driver::MmlSequenceTrack* track, u32 command, s32 arg1, s32 arg2); // 0056D830 v08
    virtual void noteOnCommandProc(nw::snd::internal::driver::MmlSequenceTrack* track, u8 key, s32 velocity, s32 length, bool isTie); // 0056E594 v0C
    static s32 parseAllocTrack(void* sequenceData, s32 offset, u32* outTrackFlags); // 0041D5DC
    s32 parse(nw::snd::internal::driver::MmlSequenceTrack* track, bool playsNotes); // 0056E5D0
    s32 readArg(u8** address, nw::snd::internal::driver::SequenceSoundPlayer* player, nw::snd::internal::driver::MmlSequenceTrack* track, MmlArgType type); // 0056EB4C

};
