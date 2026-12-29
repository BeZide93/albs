#include "Actor/Object/TagEnvEffect.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Types.hpp"

void TagEnvEffect::postCalc(s32 result)
{
    sead::Vector3f offset;
    f32 x;
    s32 variation;
    Actor::postCalc(result);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && sPlayerMgr2->isPlayerScaled()) {
        variation = 1;
    } else {
        variation = 0;
    }
    mEventPlayer.setVariation(variation);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -1.0f;
    transformPoint(&mPosition, sWorldRenderer->getInverseViewMatrix(), &offset);
}

TagEnvEffect::~TagEnvEffect()
{

}
