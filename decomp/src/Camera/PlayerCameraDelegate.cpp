#include "Camera/PlayerCameraDelegate.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Camera/PlayerCamera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerCameraDelegate::invoke(ContactInfo* contact)
{
    PlayerCamera* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return false;
        }
        return pcall<bool>(object, &mFunction, (s32)contact);
    }
    return false;
}
