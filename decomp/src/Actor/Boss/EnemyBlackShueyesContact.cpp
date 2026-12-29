#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Types.hpp"

void EnemyBlackShueyes::onDie()
{
    mStateMachine.change(cState_Die);
}

bool EnemyBlackShueyes::onBodyContact(ContactInfo* contact)
{
    s32 enemyFlags = mEnemyFlags;
    s8 state = mStateMachine.mState;
    if (enemyFlags << 0x18 < 0) {
        if (state != 16 && state != 0x11 && state != 0x12) return onCollide(contact);
    } else if (state == 0xD) {
        return onCollide(contact);
    }
    return false;
}
