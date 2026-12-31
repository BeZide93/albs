#include "Actor/Object/MojDoorSwitch.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"

void MojDoorSwitch::calc()
{
    if (!mHasPartners) {
        findPartners(cActorId_MojDoorSwitch);
        addPartnersToEvent();
        makePartnersFollowers();
        mHasPartners = true;
    }
    mStateMachine.execute();
    updateAnims();
    mModel->updateMatrix();
}

MojDoorSwitch::~MojDoorSwitch()
{

}
