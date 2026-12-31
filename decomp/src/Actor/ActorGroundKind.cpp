#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

s32 Actor::getModelGroundKind()
{
    ActorModel* model;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (actor2) {
            model = mEventPlayer.mModel;
            if (!model) return (s32)model;
            return model->getGroundKind();
        }
    }
    model = NULL;
    return (s32)model;
}
