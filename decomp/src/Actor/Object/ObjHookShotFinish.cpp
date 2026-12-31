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
    mIsDead = true;
    if (!tellsOwner) return;
    if (mShadowLinkId == 0) {
        s32 hitMaterial = isStuck ? mHitMaterial : 0;
        s32 hitCode = isStuck ? mHitCode : 0;
        sPlayerMgr->onHookShotEnd(&mPosition, hitMaterial, hitCode);
        return;
    }
    EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(sActorMgr->mTable.findById(mShadowLinkId));
    if (enemyShadowLink) {
        enemyShadowLink->onHookShotEnd();
    } else {
        mIsDead = true;
    }
}
