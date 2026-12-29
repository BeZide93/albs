#include "Net/BoxName.hpp"
#include "Net/CrossBoxResult.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Called after the save data was formatted.
void CrossMgr::removeBox()
{
    mBox.initialize((nn::fnd::IAllocator*)&mAllocator);
    CrossBoxResult openResult = mBox.open(0xEC3, 0x1B95A30C, false);
    mBoxResult = openResult;
    if (openResult == cCrossBoxResult_Ok) {
        mBox.remove();
        mOwnPacket.mState = cCrossOwnState_None;
        mOwnPacket.mPacket.mBits = 0;
        field<s32>(this, 0x8E8) = 0;
        field<s32>(this, 0x8EC) = 0;
        field<s32>(this, 0x8F0) = 0;
        field<s32>(this, 0x8F4) = 0;
        field<s32>(this, 0x8F8) = 0;
        field<s32>(this, 0x8FC) = 0;
        field<s32>(this, 0x900) = 0;
        field<s32>(this, 0x904) = 0;
        field<s32>(this, 0x908) = 0;
        field<s32>(this, 0x90C) = 0;
        field<s32>(this, 0x910) = 0;
        field<s32>(this, 0x914) = 0;
        mOwnPacket.mPacket.mVersionFlags = 0;
        mOwnPacket.mPacket.mCrc = 0;
    }
    mBox.close();
    mBox.finalize();
}
