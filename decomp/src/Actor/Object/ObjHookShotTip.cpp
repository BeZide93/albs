#include "Actor/Object/ObjHookShotTip.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool ObjHookShot::getTipPosition(sead::Vector3f* out, f32 minDistance)
{
    f32 sin;
    f32 cos;
    sead::Vector3f ownerPosition;
    sead::Vector3f fromOwner;
    sead::Vector3f offset;
    f32 z;
    f32 y;
    s8 state = mStateMachine.mState;
    f32 length = 0.8f;
    if (state != 1) {
        if (state != 2) return false;
        length = 0.01f;
    }
    sinCos(&sin, &cos, mAngle);
    f32 offsetZ = length * cos;
    offset.x = length * sin;
    offset.y = -0.14f;
    offset.z = offsetZ;
    out->setAdd(mTipPosition, offset);
    if (minDistance != 0.0f) {
        s32 shadowLinkId = mShadowLinkId;
        if (shadowLinkId == 0) {
            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
            ownerPosition.x = playerPosition->x;
            ownerPosition.y = playerPosition->y;
            z = playerPosition->z;
        } else {
            Actor* actor = sActorMgr->mTable.findById(shadowLinkId);
            EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
            if (!enemyShadowLink) return false;
            ownerPosition.x = enemyShadowLink->mPosition.x;
            ownerPosition.y = enemyShadowLink->mPosition.y;
            z = enemyShadowLink->mPosition.z;
        }
        ownerPosition.z = z;
        fromOwner.setSub(*out, ownerPosition);
        f32 distanceX = fromOwner.x;
        f32 distanceZ = fromOwner.z;
        if (minDistance * minDistance > distanceX * distanceX + distanceZ * distanceZ) {
            y = fromOwner.y;
            fromOwner.y = 0.0f;
            setLength(&fromOwner, minDistance);
            fromOwner.y = y;
            out->setAdd(ownerPosition, fromOwner);
        }
    }
    return true;
}
