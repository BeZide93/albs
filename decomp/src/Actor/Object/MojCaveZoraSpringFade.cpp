#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MojCaveZoraSpring.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"

void MojCaveZoraSpring::startFirstFade()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** found = actorMgr->findNextActor(cActorId_MojCaveZoraSpring, actorMgr->mTable.mActors);
    if (sActorMgr->mTable.mEnd != found) {
        ActorBase* actor = *found;
        if (actor) {
            MojCaveZoraSpring* spring = sead::DynamicCast<MojCaveZoraSpring>(actor);
            if (spring) {
                spring->mFadeTimer = 0;
                spring->mFadeDuration = 0x12C;
            }
        }
    }
}
