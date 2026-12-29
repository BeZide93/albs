#include "Resource/RomFileDeviceBase.hpp"

#include "Cutscene/DemoMgrRead5.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::RomFileDeviceBase::RomFileDeviceBase(const sead::SafeString& driveName)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mSelf = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_006F5BF8;
    mIsPermitted = true;
    mDriveName.copy(driveName);
    mLastResult = 0;
    unk54 = 0;
}

sead::RomFileDeviceBase::~RomFileDeviceBase()
{

}
