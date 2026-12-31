#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Finds the model TR in the cutscene's resource and its joint Trans_Rotate, which this actor follows.
bool DemoActor::createTransModel(ModelResource* resource)
{
    s32 createArg[15];
    sead::FixedSafeString<3> modelName("TR");
    ModelData* modelData = resource->findModel(modelName);
    if (modelData) {
        new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
        new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)createArg)->mModelData = modelData;
        ((ModelCreateArg*)createArg)->mSource = NULL;
        ((ModelCreateArg*)createArg)->mSharesMaterials = true;
        ((ModelCreateArg*)createArg)->mModelKind = 0;
        ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)createArg)->mFlags = 0;
        ((ModelCreateArg*)createArg)->unk1D = 0;
        ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)createArg)->unk39 = 0xC4;
        ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)createArg)->unk2C = 0;
        ((ModelCreateArg*)createArg)->unk28 = 0;
        ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
        mTransModel = actorModel;
        if (actorModel) {
            s32 node = mTransModel->findJoint("Trans_Rotate");
            if (node - 0xFF00 != 0xFF) {
                mTransNode = node;
                return true;
            }
            mFollowsTransNode = false;
        }
        return false;
    }
    mFollowsTransNode = false;
    return true;
}
