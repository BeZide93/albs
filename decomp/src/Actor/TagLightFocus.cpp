#include "Actor/TagLightFocus.hpp"

#include "Actor/Object/ObjFirePillar.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool TagLightFocus::isInRange()
{
    return true;
}

void TagLightFocus::calc()
{
    s32 a3;                                                 // the declaration lacks this one
    s32 lightId;
    if (!mIsOn) return;
    LightMgr* sLightMgr2 = sLightMgr;
    lightId = a3;
    EffectLight* secondEffectLight = sLightMgr2->mSecondEffectLight;
    lightId = mId;
    secondEffectLight->start(cEffectLightKind_TreasureFocus, &lightId, &mLightPosition);
    lightId = mId;
    secondEffectLight->setPosition(cEffectLightKind_TreasureFocus, &lightId, &mLightPosition);
}

TagLightFocus::~TagLightFocus()
{

}
