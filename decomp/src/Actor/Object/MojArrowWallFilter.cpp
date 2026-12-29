#include "Actor/Object/MojArrowWallFilter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/MojArrowWall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/HitKind.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Leaves out arrows that fly away from the wall, which it has just shot itself.
bool MojArrowWall::filterHit(ContactInfo* contact)
{
    s32 b10;
    s32 v;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Arrow) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            Actor* actor2 = sead::DynamicCast<Actor>(actor);
            if (actor2) {
                b10 = mAngle - actor2->mAngle;
                if (0x71C71C7 > (u32)absAngle(&b10)) {
                    v = 0;
                    return v;
                }
            }
        }
    }
    v = 1;
    return v;
}
