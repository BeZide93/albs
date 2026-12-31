#pragma once


struct S_007164CC_0;
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDecoder; } } } }

// Unpacks streams that aren't CSTM files. The game never sets one.
// 0x4 bytes, as far as is known
class nw::snd::internal::driver::StreamDecoder
{
public:
    S_007164CC_0* unk0; // 0
};
