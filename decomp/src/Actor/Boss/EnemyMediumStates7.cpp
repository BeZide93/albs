#include "Actor/Boss/EnemyMedium.hpp"
#include "Types.hpp"

void EnemyMedium::exitWallWaitForWallOut(s32 next)
{
    enableContact();
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
    mCanLeaveEntryWall = false;
}
