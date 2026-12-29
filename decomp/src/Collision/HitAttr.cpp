#include "Collision/HitAttr.hpp"

#include "Raw.hpp"
#include "Types.hpp"

HitAttr::HitAttr()
{
    mIsValid = 0;
    mAttack = 0;
    mLife = 4;
    mLayer = 0;
    mDamage = -1;
    mDamageAttr = -1;
    mWeapon = -1;
    s32 index = 0;
    s32 numLeft = 0x12;
    mDropTable = 0;
    do {
        s16* damage = &mDamages[safeIndex(index, 0x12)];
        numLeft--;
        index++;
        *damage = 0;
    } while (numLeft != 0);
}
