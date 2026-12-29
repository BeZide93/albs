#include "Library/AssertEvent.hpp"

#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::AssertEvent::~AssertEvent()
{
    sead::ListNode* next = mSlots.mStartEnd.mNext;
    while ((s32)next != (s32)&mSlots) {
        s32 v = field<s32>(next, 0x8);
        next = next->mNext;
        if (field<u8>(v, 0x38) != 0) {
            s32 v2 = field<s32>(v, 0x1C);
            if (v2 != 0) {
                field<s32>(v, 0x1C) = 0;
                ((sead::ListNode*)(v + 16))->erase();
                field<s32>(v2, 0x8)--;
            }
            field<u8>(v, 0x38) = 0;
        }
    }
}
