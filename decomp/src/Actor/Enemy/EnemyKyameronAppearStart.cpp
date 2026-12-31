#include "Actor/Enemy/EnemyKyameron.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyKyameron::enterAppear()
{
    playAnim(1, -1, 0);
    playSE(sead::SafeString("SE_Kyameron_APPEAR"), NULL);
}
