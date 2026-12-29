#include "Actor/Object/AreaDropRandom3Tree.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropRandom3Tree::drop()
{
    sead::Vector3f beePosition;
    sead::Vector3f fairyPosition;
    s32 angle;
    switch (sPadMgr->mRandom.getU32(0xD)) {
    case 0: case 7:
        dropItem(0);
        return;
    case 1: case 8:
        dropItem(1);
        return;
    case 2: case 9:
        dropItem(2);
        return;
    case 3: case 10:
        dropApple();
        return;
    case 4: case 11:
        dropBomb();
        return;
    case 5:
        angle = *sPlayerMgr->mPlayerAngle;
        fairyPosition = mPosition;
        ObjFairy::spawn(&fairyPosition, &angle, cObjFairyKind_Drop, -1);
        break;
    case 6: case 12:
        beePosition = mPosition;
        EnemyBee::spawn(&beePosition, 1, 0, 0);
        return;
    default:
        break;
    }
}

AreaDropRandom3Tree::~AreaDropRandom3Tree()
{

}

sead::SafeString* AreaDropRandom3Tree::getEventPlayerName()
{
    return &sEmptyString;
}
