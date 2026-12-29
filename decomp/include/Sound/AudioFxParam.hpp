#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class AudioFxParam; }

// 0x4 bytes, as far as is known
class sead::AudioFxParam
{
public:
    AudioFxParam(); // 0010C8F8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    SEAD_RTTI_BASE(sead::AudioFxParam);

};
