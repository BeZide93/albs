#include "Actor/AreaDropBeeTree.hpp"

#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropBeeTree::drop()
{
    sead::Vector3f position;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    position.z = mPosition.z;
    position.x = x;
    position.y = y;
    EnemyBee::spawn(&position, 1, 0, 0);
}

AreaDropBeeTree::~AreaDropBeeTree()
{

}

sead::SafeString* AreaDropBeeTree::getEventPlayerName()
{
    return &sEmptyString;
}
