#include "Actor/Npc/NpcMaskPriest.hpp"

#include "Actor/Npc/NpcBase.hpp"

void NpcMaskPriest::init()
{
    if (!mIsDead) {
        updateModel();
        NpcBase::init();
    }
    mHeadHeight = -0.35f;
}

NpcMaskPriest::~NpcMaskPriest()
{

}
