#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjHookShot::executeStickPutAway()
{
    finish(true, true);
}

// The third argument counts only when it is set here; callers leave it as it is.
void ObjHookShot::finish(bool tellsOwner, bool isStuck)
{
    u8 r3;
    s32 wasStuck = isStuck;
    mIsDead = true;
    if (tellsOwner) {
        s32 shadowLinkId = mShadowLinkId;
        if (shadowLinkId == 0) {
            s32 v2 = isStuck;
            if (v2 != 0) {
                r3 = mHitCode;
                isStuck = mHitMaterial;
            }
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (v2 == 0) {
                r3 = 0;
                isStuck = r3;
            }
            sPlayerMgr2->onHookShotEnd(&mPosition, isStuck, r3);
            return;
        }
        Actor* owner = sActorMgr->mTable.findById(shadowLinkId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(owner);
        if (enemyShadowLink) {
            if (wasStuck != 0) {
            }
            if (wasStuck == 0) {
            }
            enemyShadowLink->onHookShotEnd();
            return;
        }
        mIsDead = true;
    }
}
