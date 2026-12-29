#include "Actor/ActorModel.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MapLoruleCastle::enterHold()
{
    s32 color[1];
    u32* constantColor = mModel->getConstantColor(mSkyMaterial, 0);
    field<s32>(color, 0x0) = *constantColor;
    field<u8>(color, 0x3) = 0;
    mModel->setConstantColor(mSkyMaterial, 0, (u32*)color);
}
