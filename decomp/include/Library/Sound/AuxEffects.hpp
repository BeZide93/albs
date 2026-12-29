#pragma once


namespace nn { namespace snd { class AuxEffects; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }

// 0x8 bytes, as far as is known
class nn::snd::AuxEffects
{
public:
    nn::snd::SoftwareDelay* mDelay; // 0
    nn::snd::SoftwareReverb* mReverb; // 4
};
