#include "Actor/Boss/BossEventCalc.hpp"
#include "Minigame/ShadowLinkResultCamera.hpp"
#include "Minigame/ShadowLinkResultEvent.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

ShadowLinkResultCamera::ShadowLinkResultCamera(ShadowLinkResultEvent* event)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mRequest(sCameraParams[73].mEndFrames)
{
    f32 x;
    mEvent = event;
    mState = 0;
    mFrame = 0;
    mShadowLinkPosition.x = 3.0f;
    mShadowLinkPosition.y = 0.0f;
    mShadowLinkPosition.z = 0.0f;
    mReturnTimer = 0;
    mHasReturned = false;
}

ShadowLinkResultCamera::~ShadowLinkResultCamera()
{

}
