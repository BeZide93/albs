#include "Actor/Object/MassLawn.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Types.hpp"

void MassLawn::onUnitBreak(s32 index)
{
    MassGrassUnit* unit = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) unit = &unit[index];
    ActorModel* model = unit->mModel;
    if (model) {
        model->setMeshVisible(true, 0);
        model->setMeshVisible(false, 1);
    }
    dropContents(index);
}

MassLawn::~MassLawn()
{

}
