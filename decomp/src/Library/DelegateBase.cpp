#include "Library/DelegateBase.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006A4504[];

sead::DelegateBase::DelegateBase()
{
    mObject = NULL;
    copy<2>((u8*)this + 0x8, (void*)data_006A4504);
}

void sead::DelegateBase::invoke()
{
    void* object = mObject;
    if (object) {
        if (field<s32>(this, 0x8) == 0) {
            s32 v = field<s32>(this, 0xC);
            if ((v & 1) == 0 || v == 0) return;
        }
        pcall<void>(object, (u8*)this + 0x8);
    }
}
