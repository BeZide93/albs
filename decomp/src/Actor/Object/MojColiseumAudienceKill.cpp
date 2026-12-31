#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojColiseumAudience.hpp"
#include "Resource/H3dHeader.hpp"

void MojColiseumAudience::enterKill()
{
    mAnimator->mTracks->mSpeed = 2.5f;
}
