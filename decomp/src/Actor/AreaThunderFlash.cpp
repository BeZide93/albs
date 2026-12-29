#include "Actor/AreaThunder.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/S_0069450C.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

extern S_0069450C* data_0069450C;

void AreaThunder::enterOn()
{
    f32 x;
    setFlag(0, true);
    s32 materialKind = mMaterialKind;
    if (materialKind >= 0) mTargetBrightness = field<f32>(((s32*)&data_0069450C)[materialKind * 2], 0x0);
    sead::Random* sGlobalRandom2 = sGlobalRandom;
    mTimer = (s32)sGlobalRandom2->getU32(0x1E) + 0xF;
    f32 x5 = mStartScale.x;
    mPosition.x = sGlobalRandom2->getF32() * (x5 + x5) - x5;
    f32 z = mStartScale.z;
    mPosition.z = sGlobalRandom2->getF32() * (z + z) - z;
    mPosition.setAdd(mPosition, *sPlayerMgr->mPlayerPosition);
    mPosition.y = 15.0f;
}
