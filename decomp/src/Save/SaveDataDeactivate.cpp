#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void SaveData::deactivateFiles()
{
    s32 i = 0;
    do {
        s32 v = i * 0x581;
        i++;
        field<u8>(this, v * 4 + 0x1600) = 1;
    } while ((u32)i < 3);
}
