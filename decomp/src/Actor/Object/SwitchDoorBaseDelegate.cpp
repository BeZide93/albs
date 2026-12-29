#include "Actor/Object/SwitchDoorBaseDelegate.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool SwitchDoorBaseDelegate::invoke(ContactInfo* contact)
{
    void* owner = mOwner;
    if (owner) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return false;
        }
        return pcall<bool>(owner, &mFunction, (s32)contact);
    }
    return false;
}
