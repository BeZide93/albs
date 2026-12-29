#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

PlayerCameraTarget::PlayerCameraTarget(PlayerObject* player, PlayerStateMgr* stateMgr)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mStateMgr = stateMgr;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPrevPosition.x = 0.0f;
    mPrevPosition.y = 0.0f;
    mPrevPosition.z = 0.0f;
    mKind = 0;
    mPrevKind = 0;
    mHoldFrames = 0;
}

PlayerCameraTarget::~PlayerCameraTarget()
{

}
