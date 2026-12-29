#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool ObjJavelin::onLineContact(ContactInfo* contact)
{
    s32 v;
    u16 attribute = contact->mAttribute;
    if ((lsl(1, attribute & 0x1F) & 0xC00) == 0 && (s32)((u32)(attribute & 0x7E0) >> 5) != 16) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_AreaChangeScene) {
                v = 0;
                return v;
            }
        }
        return recordHit(contact);
    }
    v = 0;
    mIsDead = true;
    return v;
}
