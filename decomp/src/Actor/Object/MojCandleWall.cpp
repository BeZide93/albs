#include "Actor/Object/MojCandleWall.hpp"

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

MojCandleWall::MojCandleWall(ActorParam* param)
    : MojCandleBase(param)
{
    s32 modelCreateArg[15];
    addCollisionBody(0.2f);
    ModelResource* modelResource = mProfile->findModelResource_00527934("CandleWall");
    if ((u8)(u16)mArgs[0] == 0) mWallModelName.format("CandleWall_00");
    ModelData* modelData = modelResource->findModel(mWallModelName);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojCandleWall::~MojCandleWall()
{

}
