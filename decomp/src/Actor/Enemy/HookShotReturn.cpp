#include "Actor/Enemy/HookShotReturn.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/HitKind.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool startHookShotReturn(ContactInfo* contact)
{
    s32 isReturned;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_HookShot) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
            if (objHookShot && objHookShot->startReturn()) {
                isReturned = 1;
                return isReturned;
            }
        }
    }
    isReturned = 0;
    return isReturned;
}
