#include "Library/LongDivision.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::internal::SequenceLabelTable::getOffset(const char* label, u32* outOffset)
{
    s32 entry;
    s32 labelLength = getStringLength(label);
    s32 count = mCount;
    s32 index = 0;
    if (count > 0) {
        for (;;) {
            entry = (s32)((u32)count > (u32)index ? (u8*)this + field<s32>(this, index * 8 + 0x8) : NULL);
            s32 difference = compareStrings(label, (const char*)(entry + 0xC), labelLength);
            if (difference == 0) break;
            count = mCount;
            index++;
            if (count <= index) return false;
        }
        *outOffset = field<s32>(entry, 0x4);
        return true;
    }
    return false;
}
