#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/Boss/EnemyTogegoma.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Hits every enemy within 40. The user is null if the player used it.
void EnemyMgr::useDalian(EnemyShadowLink* user)
{
    f32 x;
    f32 distance;
    sAttackItemUser = user;
    sActorMgr->mTable.forEach((void*)&hitEnemyWithDalian, (void*)0x28);
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_EnemyTogegoma, sActorMgr2->mTable.mActors);
    ActorBase* actor = *p;
    if (actor) {
        EnemyTogegoma* enemyTogegoma = sead::DynamicCast<EnemyTogegoma>(actor);
        p = (ActorBase**)enemyTogegoma;
        if (p) {
            if (!user) {
                sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                f32 diffX = flt((s32)p[244]) - playerPosition->x;
                f32 diffZ = flt((s32)p[246]) - playerPosition->z;
                distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
            } else {
                f32 diffX2 = flt((s32)p[244]) - user->mPosition.x;
                f32 diffZ2 = flt((s32)p[246]) - user->mPosition.z;
                distance = __builtin_sqrtf(diffX2 * diffX2 + diffZ2 * diffZ2);
            }
            if (distance <= 40.0f) ((EnemyTogegoma*)p)->takeDalian();
        }
    }
}

// Hits every enemy within 40.
void EnemyMgr::usePotion(EnemyShadowLink* user, s32 power)
{
    s32 damage;
    f32 distance;
    sAttackItemUser = user;
    if (power > 0) {
        damage = power << 2;
    } else {
        f32 swordLevel = (f32)sPlayerMgr->getItemLevel(0);
        StageMgr* sStageMgr2 = sStageMgr;
        if (swordLevel < 2.0f) swordLevel = 2.0f;
        f32 level = (f32)toInt(swordLevel);
        if (level > 5.0f) level = 5.0f;
        s32 swordDamage = (toInt(level) << 2) - 4;
        if (sStageMgr2) {
            Course course = sStageMgr2->mLocation.mCourse;
            if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) swordDamage = (s32)(swordDamage + ((u32)swordDamage >> 0x1F)) >> 1;
        }
        damage = swordDamage << 2;
    }
    sPotionDamage = damage;
    sActorMgr->mTable.forEach((void*)&hitEnemyWithPotion, (void*)0x28);
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_EnemyTogegoma, sActorMgr2->mTable.mActors);
    ActorBase* actor = *p;
    if (actor) {
        EnemyTogegoma* enemyTogegoma = sead::DynamicCast<EnemyTogegoma>(actor);
        if (enemyTogegoma) {
            if (!user) {
                sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                f32 diffX = enemyTogegoma->mPosition.x - playerPosition->x;
                f32 diffZ = enemyTogegoma->mPosition.z - playerPosition->z;
                distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
            } else {
                f32 diffX2 = enemyTogegoma->mPosition.x - user->mPosition.x;
                f32 diffZ2 = enemyTogegoma->mPosition.z - user->mPosition.z;
                distance = __builtin_sqrtf(diffX2 * diffX2 + diffZ2 * diffZ2);
            }
            if (distance <= 40.0f) enemyTogegoma->mPotionDamage = sPotionDamage;
        }
    }
    if (user) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
            f32 playerDiffX = playerPosition2->x - user->mPosition.x;
            f32 playerDiffZ = playerPosition2->z - user->mPosition.z;
            if (__builtin_sqrtf(playerDiffX * playerDiffX + playerDiffZ * playerDiffZ) <= 40.0f) sPlayerMgr2->damageWithPotion(-sPotionDamage);
        }
    }
}
