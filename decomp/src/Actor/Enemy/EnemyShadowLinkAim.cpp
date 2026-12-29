#include "Actor/Enemy/EnemyShadowLinkAim.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

bool isShadowLinkIceStage()
{
    StageMgr* sStageMgr2 = sStageMgr;
    return sStageMgr2->mLocation.mCourse != cCourse_CrossBattle || sStageMgr2->mLocation.mStage != 3 ? 0 : 1;
}

bool EnemyShadowLink::isPlayerBehindAim()
{
    sead::Vector3f aim;
    sead::Vector3f toPlayer;
    f32 x;
    toPlayer = *sPlayerMgr->mPlayerPosition;
    toPlayer.setSub(toPlayer, mPosition);
    makeVector(&aim, mTargetAngle, 1.0f);
    aim.y = 0.0f;
    return toPlayer.x * aim.x + toPlayer.y * 0.0f + toPlayer.z * aim.z < 0.0f ? 1 : 0;
}
