#include "Actor/Object/AreaNoCalcWallNrmDelegate.hpp"

#include "Actor/Object/AreaNoCalcWallNrm.hpp"
#include "Collision/KclShape.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void AreaNoCalcWallNrmDelegate::invoke(KclShape* shape)
{
    AreaNoCalcWallNrm* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)shape);
    }
}
