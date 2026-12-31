#include "Hud/ShadowLinkLifeGauge.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern s32 data_007266C4;

EnemyShadowLink* ShadowLinkBattle::getShadowLink()
{
    s32 shadowLinkId = mShadowLinkId;
    if (shadowLinkId != 0) {
        Actor* actor = sActorMgr->mTable.findById(shadowLinkId);
        if (actor) {
            Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyShadowLink::getRuntimeTypeInfoStatic());
            if (actor2) actor2 = actor;
            return (EnemyShadowLink*)actor2;
        }
    }
    return NULL;
}

s32 ShadowLinkBattle::getShadowLinkLife()
{
    s32 life = 0;
    EnemyShadowLink* shadowLink = getShadowLink();
    if (shadowLink) life = shadowLink->mLife;
    s32 clampedLife = life;
    if (life < 0) {
        clampedLife = 0;
    } else if (clampedLife > 0x50) {
        clampedLife = 0x50;
    }
    return clampedLife;
}

s32 ShadowLinkLifeGauge::getLifeMax()
{
    ShadowLinkEntry* opponent = sShadowLinkMgr->mOpponent;
    if (opponent) opponent = (ShadowLinkEntry*)opponent->mLife;
    return (s32)opponent;
}

s32 ShadowLinkLifeGauge::getLife()
{
    return sShadowLinkMgr->getOpponentLife();
}

s32 ShadowLinkMgr::getOpponentLife()
{
    s32 life;
    ShadowLinkEntry* opponent = mOpponent;
    if (!opponent) {
        life = 0;
    } else {
        ShadowLinkBattle* battle = mBattle;
        if (battle) return battle->getShadowLinkLife();
        life = opponent->mLife;
    }
    return life;
}
