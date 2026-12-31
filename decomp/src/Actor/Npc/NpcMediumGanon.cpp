#include "Actor/Npc/NpcMediumGanon.hpp"

#include "Actor/ActorModel.hpp"

void NpcMediumGanon::initJoints()
{
    mHeadJoint = mModel->findJoint("head");
    mSpineJoint = mModel->findJoint("chest");
}

NpcMediumGanon::~NpcMediumGanon()
{

}
