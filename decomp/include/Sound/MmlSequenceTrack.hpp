#pragma once

#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrack; } } } }

// 0x138 bytes, as far as is known
class nw::snd::internal::driver::MmlSequenceTrack : public nw::snd::internal::driver::SequenceTrack
{
public:
    MmlSequenceTrack(); // 00419650
    ~MmlSequenceTrack(); // 00417D24
    virtual s32 parse(bool doesNoteOn); // 0056E5BC v08

    nw::snd::internal::driver::MmlParser* mParser; // 134
};
