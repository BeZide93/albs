#include "Actor/Player/BellPlace.hpp"

#include "Actor/AreaBellReject.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

bool canRingBellHere(s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 canRing;
    Course course = sStageMgr->mLocation.mCourse;
    s32 isEnemyAttack = course != cCourse_EnemyAttackS && course != cCourse_EnemyAttackM && course != cCourse_EnemyAttackL ? 0 : 1;
    if ((u32)(course - 9) > 0xC && (u32)(course - 2) > 3 && (u32)(course - 0x16) > 1 && isEnemyAttack == 0 && !isPlayerInBellReject(course - 0x16, isEnemyAttack, course - 2, a4)) {
        canRing = 1;
    } else {
        canRing = 0;
    }
    return canRing;
}
