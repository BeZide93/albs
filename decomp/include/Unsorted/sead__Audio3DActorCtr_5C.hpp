#pragma once


namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace sead { class Audio3DActorCtr_5C; }

// 0x4 bytes, as far as is known
class sead::Audio3DActorCtr_5C
{
public:
    virtual void sf00_5C() = 0; // v00
    virtual void sf04_5C() = 0; // v04
    virtual void updateAmbientArg(void* arg, nw::snd::internal::BasicSound* sound) = 0; // v08

};
