#include "Sound/BgmMgrTalk.hpp"
#include "Sound/Fader.hpp"
#include "Types.hpp"

void BgmMgr::endIndoorVolume(s32 frames)
{
    ((u32)mVolumeNodes.mPtrNum > 2 ? (Fader*)mVolumeNodes.unsafeAt(2) : NULL)->set(frames, 1.0f);
}
