#include "Actor/AreaGroundColorContact.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AreaGroundColor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void AreaGroundColor::onContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (actor2) actor2->setModelMaterial(mArgs[0], mArgs[1]);
    }
}
