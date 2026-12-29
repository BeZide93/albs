#include "Actor/Enemy/EnemyStalfosBone2.hpp"

#include "Actor/Enemy/EnemyStalfosBone.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool EnemyStalfosBone::onAttackContact(ContactInfo* contact)
{
    s32 v5;
    mBounceDirection = contact->mNormal;
    s32 result = onGuardContact(contact);
    s32 v3 = mPrevStatus & 0x2000000;
    s32 v4 = 0;
    if (v3 == 0) {
        v3 = mStatus & 0x2000000;
        v4 = 0;
        if (v3 != 0) {
            v5 = 1;
            goto L15;
        }
    }
    v5 = 0;
L15:;
    s32 v6 = v5 | mIsHit;
    if (v6 != 0) v6 = 1;
    mIsHit = v6;
    return (lsl(1, contact->mAttribute & 0x1F) & 0xD80) == 0 ? result : 1;
}

void EnemyStalfosBone::enterDie()
{
    playSE(sead::SafeString("SE_StalfosBone_BREAK"), NULL);
}

void EnemyStalfosBone::enterFree()
{
    mEnemyFlags = mEnemyFlags & ~0x84 | 0x800;
    mBounceHeight = mPosition.y;
    mVelocity.setMul(mVelocity, 0.2f);
    sead::Random* random = getRandom();
    u32 randomSpeed = random->getU32(sEnemyStalfosBoneFreeAngleSpeedMax << 1);
    mPitchSpeed = randomSpeed - sEnemyStalfosBoneFreeAngleSpeedMax;
    playSE(sead::SafeString("SE_StalfosBone_HIT"), NULL);
}

void EnemyStalfosBone::enterMove()
{
    sead::Vector3f vector;
    vector.setMul(mForward, 0.12f);
    mVelocity = vector;
    mAngleSpeed = sEnemyStalfosBoneMoveAngleSpeed;
}
