#include "Sound/SndObjState.hpp"
#include "Types.hpp"

void SndObj::scaleStartVolume(f32 scale)
{
    if (!mIsStarted) mVolume *= scale;
}
