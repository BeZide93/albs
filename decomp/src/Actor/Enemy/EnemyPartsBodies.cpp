#include "Actor/Enemy/EnemyParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyParts::enableBodies(u8 isEnabled)
{
    s32 i = 0;
    if (mBodyNum != 0) {
        do {
            s32 v = (s32)((u8*)this + i * 4);
            i++;
            field<u8>(field<s32>(v, 0x8C), 0x61) = isEnabled;
        } while (mBodyNum > (u32)i);
    }
}
