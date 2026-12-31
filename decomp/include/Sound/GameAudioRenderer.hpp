#pragma once

#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

class GameAudioRenderer;

// 0x8c bytes
class GameAudioRenderer : public sead::AudioRenderer
{
public:
    GameAudioRenderer(); // 00107CFC
    ~GameAudioRenderer(); // 003213D4
    virtual void initialize(); // 00321368 v10

};

namespace nn { namespace snd { void setSurroundDepth(f32 depth); } } // 003DDB5C
namespace nn { namespace snd { void setSpeakerPosition(u8 position); } } // 003DE2D0
