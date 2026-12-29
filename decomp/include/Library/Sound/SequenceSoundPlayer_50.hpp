#pragma once


namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer_50; } } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundPlayer_50
{
public:
    virtual void sf00_50() {} // v00
    virtual void sf04_50() {} // v04
    virtual void onUpdateFrame() = 0; // v08
    virtual void sf0C_50() {} // v0C
    virtual void onShutdown() {} // v10

};
