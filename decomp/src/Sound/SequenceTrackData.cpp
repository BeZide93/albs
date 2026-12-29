#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceTrack::setSequenceData(void* baseAddress, s32 offset)
{
    mBaseAddress = (u8*)baseAddress;
    mCurrentAddress = (u8*)((u8*)baseAddress + offset);
}
