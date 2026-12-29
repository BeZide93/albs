#include "Actor/Object/MojDoorSwitchGanon.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"

void MojDoorSwitchGanon::calc()
{
    if (!mHasPartners) {
        findPartners(cActorId_MojDoorSwitchGanon);
        addPartnersToEvent();
        makePartnersFollowers();
        mHasPartners = true;
    }
    mStateMachine.execute();
    updateAnims();
    mModel->updateMatrix();
}

MojDoorSwitchGanon::~MojDoorSwitchGanon()
{

}
