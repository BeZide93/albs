#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

bool ShadowLinkAI::isPlayerInFront(f32 minDot)
{
    sead::Vector3f toPlayer;
    f32 x;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
    sead::Vector3f* facing = &mOwner->mFaceDirection;
    return toPlayer.x * facing->x + toPlayer.y * facing->y + toPlayer.z * facing->z > minDot ? 1 : 0;
}
