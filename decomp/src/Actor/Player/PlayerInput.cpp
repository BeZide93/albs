#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Input/ControllerBase.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

PlayerInput::PlayerInput(PlayerObject* player)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mPlayer = player;
    sead::ControllerBase* pad = &sPadMgr->mPads[2].mBase;
    mStickLockTimer = 0;
    mPad = pad;
    mStickReturnTimer = 0;
    mStickReturnFrames = 0;
    mStickPower = 0.0f;
    mWallMove = 0.0f;
    mStickAngle = 0;
    mAddedStick.x = 0.0f;
    mAddedStick.y = 0.0f;
}

PlayerInput::~PlayerInput()
{

}
