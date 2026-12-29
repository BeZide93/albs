#include "Actor/Object/AreaDropFairyTree.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropFairyTree::drop()
{
    sead::Vector3f position;
    s32 angle[2];
    field<s32>(angle, 0x0) = *sPlayerMgr->mPlayerAngle;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    position.z = mPosition.z;
    position.x = x;
    position.y = y;
    ObjFairy::spawn(&position, (s32*)angle, cObjFairyKind_Drop, -1);
}

AreaDropFairyTree::~AreaDropFairyTree()
{

}

sead::SafeString* AreaDropFairyTree::getEventPlayerName()
{
    return &sEmptyString;
}
