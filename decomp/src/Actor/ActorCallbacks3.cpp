#include "Actor/ActorCallbacks3.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/S_00725B50.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern EnemyBase* data_00726A10;
extern S_00725B50* data_00726A14;

void setWeaponActiveInEvents(Actor* actor)
{
    if (!actor) return;
    s32 actorId = actor->getActorId();
    if (actorId == cActorId_ObjShockWave || actorId == cActorId_ObjSwordBeam || actorId == cActorId_ObjArrow || actorId == cActorId_ObjFirePillar || actorId == cActorId_ObjFireBall) actor->mFlags |= 2;
}

void clearActiveInEvents(Actor* actor, s32 actorId)
{
    if (!actor) return;
    if (actor->getActorId() == actorId) actor->mFlags &= ~2;
}

void endLavaUp(ActorBase* actor)
{
    MojLavaUp* mojLavaUp = sead::DynamicCast<MojLavaUp>(actor);
    if (!mojLavaUp) return;
    mojLavaUp->end();
}

// Everything that the medium made: soldiers, summoning circles, fire and thunder; without an owner from all of them.
void removeMediumMagic(ActorBase* actor, Actor* owner)
{
    ActorBase* actorBase = actor;
    EnemySoldierType* enemySoldierType = sead::DynamicCast<EnemySoldierType>(actorBase);
    EnemyBase* enemyBase = enemySoldierType ? enemySoldierType : NULL;
    if (!enemyBase) {
        ObjMediumSummons* objMediumSummons = sead::DynamicCast<ObjMediumSummons>(actorBase);
        ObjMediumSummons* objMediumSummons2 = objMediumSummons ? objMediumSummons : objMediumSummons;
        if (!objMediumSummons2) {
            ObjMediumFire* objMediumFire = sead::DynamicCast<ObjMediumFire>(actorBase);
            enemyBase = objMediumFire ? (EnemyBase*)objMediumFire : NULL;
            if (!enemyBase) {
                enemyBase = data_00726A10;
                if (((s32)enemyBase & 1) == 0) {
                    enemyBase = (EnemyBase*)__cxa_guard_acquire((s32*)&data_00726A10);
                    if (enemyBase) {
                        data_00726A14 = (S_00725B50*)data_006F5D5C;
                        enemyBase = (EnemyBase*)&data_00726A10;
                    }
                }
                if (actorBase) {
                    enemyBase = (EnemyBase*)actorBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726A14);
                    if (enemyBase) goto L88;
                }
                actorBase = NULL;
            L88:;
                if (actorBase) {
                    if (owner) {
                        enemyBase = (EnemyBase*)actorBase->mParentId;
                        if ((u32)owner->mId != (u32)(s32)enemyBase) return;
                    }
                    actorBase->mIsDead = true;
                }
            } else if (!owner || owner->mId == enemyBase->mParentId) {
                enemyBase->mIsDead = true;
            }
        } else {
            if (owner) {
                enemyBase = (EnemyBase*)owner->mId;
                if ((u32)(s32)enemyBase != (u32)objMediumSummons2->mParentId) return;
            }
            objMediumSummons2->fadeEffect();
            objMediumSummons2->mIsDead = true;
        }
    } else if (!owner || owner->mId == enemyBase->mParentId) {
        enemyBase->kill(1, 8);
    }
}
