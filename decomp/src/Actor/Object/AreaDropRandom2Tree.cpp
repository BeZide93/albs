#include "Actor/Object/AreaDropRandom2Tree.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/SafeString.hpp"

void AreaDropRandom2Tree::drop()
{
    sead::Vector3f position;
    switch (sPadMgr->mRandom.getU32(6)) {
    case 0:
        dropItem(0);
        return;
    case 1:
        dropItem(1);
        return;
    case 2:
        dropItem(2);
        return;
    case 3:
        dropApple();
        return;
    case 4:
        dropBomb();
        return;
    case 5:
        position = mPosition;
        EnemyBee::spawn(&position, 1, 0, 0);
        break;
    default:
        break;
    }
}

AreaDropRandom2Tree::~AreaDropRandom2Tree()
{

}

sead::SafeString* AreaDropRandom2Tree::getEventPlayerName()
{
    return &sEmptyString;
}
