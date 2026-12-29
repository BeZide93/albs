#include "Gfx/AnimBindingSlot.hpp"

#include "Types.hpp"

AnimBindingSlot::AnimBindingSlot()
{
    mBinding.mIndices = NULL;
    mBinding.mNum = 0;
    mKeyCaches.mCaches = NULL;
    mKeyCaches.mNum = 0;
}
