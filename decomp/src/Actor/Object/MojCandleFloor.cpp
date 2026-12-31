#include "Actor/Object/MojCandleFloor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojCandleBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

MojCandleFloor::MojCandleFloor(ActorParam* param)
    : MojCandleBase(param)
{
    s32 createArg[15];
    addCollisionBody(0.0f);
    ModelResource* modelResource = mProfile->findModelResource_00527934("CandleFloor");
    if ((u8)(u16)mArgs[0] == 0) mFloorModelName.format("CandleFloor_00");
    ModelData* modelData = modelResource->findModel(mFloorModelName);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = modelData;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mModelKind = 0;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojCandleFloor::~MojCandleFloor()
{

}
