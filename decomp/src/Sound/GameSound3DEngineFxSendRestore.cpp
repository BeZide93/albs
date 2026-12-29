#include "Sound/GameSound3DEngine.hpp"
#include "Types.hpp"

void GameSound3DEngine::restoreFxSend(s32 frames)
{
    mFxSend.set(frames, mDefaultFxSend);
}
