#include "Actor/Object/ObjZoraFireMoveContact.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ObjZoraFire.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool ObjZoraFire::onMoveContact(ContactInfo* contact)
{
    s32 otherId = contact->mOtherId;
    mHitActorId = otherId;
    s32 v = (s32)sActorMgr->mTable.findById(otherId);
    if (v != 0) {
        mStateMachine.change(cState_Erase);
        v = 1;
    }
    return v;
}
