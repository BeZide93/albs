#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

s32 ActorModel::getGroundMaterial()
{
    return mGroundColors->mColors[0].mColor;
}

s32 ActorModel::getGroundKind()
{
    return mGroundColors->mColors[1].mColor;
}
