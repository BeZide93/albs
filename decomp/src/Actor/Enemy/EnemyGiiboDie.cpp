#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyGiibo.hpp"
#include "Actor/Enemy/EnemyJellyGiibo.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void EnemyGiibo::enterDie()
{
    die(-1);
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo) enemyJellyGiibo->dieWithNucleus();
    }
}
