#include "Actor/Enemy/EnemyBase.hpp"
#include "Types.hpp"

bool EnemyBase::passesWhenSmall(s32 code, s32 material)
{
    s32 canPass;
    s32 isBlocked;
    if (code == 6) {
        s32 v = 0xF;
        if (material != v) v = 0x18;
        canPass = 1;
        if (material == v) {
            isBlocked = 1;
            return mIsCollisionSmall && canPass != 0 && isBlocked == 0 ? 1 : 0;
        }
    } else {
        canPass = material == 0x12 ? 1 : 0;
    }
    isBlocked = 0;
    return mIsCollisionSmall && canPass != 0 && isBlocked == 0 ? 1 : 0;
}
