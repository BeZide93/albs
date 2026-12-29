#pragma once


namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer_44; } } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::StreamSoundPlayer_44
{
public:
    virtual void sf00_44() {} // v00
    virtual void sf04_44() {} // v04
    virtual void onUpdateFrame() = 0; // v08
    virtual void onBeginFrame() = 0; // v0C
    virtual void onShutdown() {} // v10

};
