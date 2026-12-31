#include "Raw.hpp"
#include "Sound/WaveSoundLoadInfo.hpp"
#include "Sound/WaveSoundNoteRecord.hpp"
#include "Types.hpp"

nw::snd::internal::WaveSoundNoteRecord* nw::snd::internal::WaveSoundDataRecord::getNote(s32 index)
{
    s32 note;
    s32 noteTable = (s32)((u8*)this + mNoteTableOffset);
    if ((u32)field<s32>(noteTable, 0x0) > (u32)index) {
        s32 reference = noteTable + (index << 3);
        if (field<u16>(reference, 0x4) == 0x4902) {
            note = noteTable + field<s32>(reference, 0x8);
            return (nw::snd::internal::WaveSoundNoteRecord*)note;
        }
    }
    note = 0;
    return (nw::snd::internal::WaveSoundNoteRecord*)note;
}
