#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class FxDelayConfig; } }
namespace nn { namespace snd { class FxManager; } }
namespace nn { namespace snd { class FxReverbConfig; } }

// Which effects are in use, and what they cost of the DSP's time.
// 0xc bytes, as far as is known
class nn::snd::FxManager
{
public:
    void initialize(); // 003DD78C
    bool setDelay(s32 bus, nn::snd::FxDelayConfig* config); // 003DD9A8
    bool setReverb(s32 bus, nn::snd::FxReverbConfig* config); // 003DDA44
    static nn::snd::FxManager* getInstance(); // 003DC2E4
    s32 getRequiredDspCycles(); // 003DC2F0
    bool acquire(s32 kind, s32 bus); // 003DC364
    bool release(s32 kind, s32 bus); // 003DC384
    void finalize(); // 003DDB58

    bool mIsDelayUsed[2]; // 0
    bool mIsReverbUsed[2]; // 2
    bool mIsDelayEnabled[2]; // 4
    bool mIsReverbEnabled[2]; // 6
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA; // A
    u8 unkB; // B
};

namespace nn { namespace snd { s32 getDspCycles(); } } // 003DC398
