#include "Actor/Player/PlayerMagic.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

PlayerMagic::PlayerMagic()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mRecoverDelay = 0;
    mRefillTimer = 0;
    mRefillSpeed = 0.0f;
    mRefillAmount = 0.0f;
    mIsExtended = false;
    mIsInUse = false;
    mAmount = 600.0f;
    mUseRate = 1.0f;
    mWarningTimer = 0;
    mRecoverDelay = 0;
    mRefillTimer = 0;
    mRefillSpeed = 0.0f;
    unk30.mVelocity = 0.0f;
    unk30.mValue = 0.0f;
}

PlayerMagic::~PlayerMagic()
{

}
