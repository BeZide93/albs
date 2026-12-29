#include "Library/UnitHeapParts.hpp"

#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "System/RuntimeDivide.hpp"
#include "Types.hpp"

// The destructor.
void nn::fnd::UnitHeap::vf00()
{
    field<s32>(this, 0x0) = (s32)data_006EFC68;
    if (mFreeUnits != 0) mFreeUnits = 0;
    destroyHeapBase(this);
}
