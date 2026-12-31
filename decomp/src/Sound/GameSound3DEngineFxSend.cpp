#include "Sound/GameSound3DEngine.hpp"
#include "Types.hpp"

void GameSound3DEngine::setFxSend(s32 frames, f32 send)
{
    mFxSend.set(frames, send);
}
