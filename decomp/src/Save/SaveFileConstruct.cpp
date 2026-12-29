#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"

void func_00320B3C();

SaveFile::SaveFile()
{
    __aeabi_memclr((void*)mEventFlags, 128);
    mShadowLinkProgress.mMedals[0] = 0;
    mShadowLinkProgress.mMedals[1] = 0;
    mShadowLinkProgress.mVisitedRooms[0] = 0;
    mShadowLinkProgress.mVisitedRooms[1] = 0;
    mShadowLinkProgress.mVisitedRooms[2] = 0;
    mShadowLinkProgress.mVisitedRooms[3] = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mMapFlags, (void*)&func_00320B3C, 64, 32);
}
